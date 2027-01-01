#include "Common.h"
#include "Sound.h"
#include <map>

#ifdef _WIN32
#include <mmsystem.h>
#pragma comment(lib, "winmm.lib")
#endif

// ============================================================
//  الخلّاط: حتى 24 صوتاً معاً. كل صوت: ملف + موضع قراءة + شدة حالية/مستهدفة + نغمة + تكرار.
//  الشدة تقترب من المستهدفة بنعومة (حوالي 0.25 ث) فلا تُسمع نقرات عند التبديل.
//  المزيج أحادي 22050 هرتز ، يُرسل إلى waveOut في 6 مخازن متتابعة (يُعاد ملؤها كل إطار).
// ============================================================
namespace
{
	const int RATE = 22050;
	const int MAXV = 24;

	struct Wav { std::vector<short> s; int rate; };
	std::map<std::string, Wav*> g_wavs;

	struct Voice { Wav* w; double pos; float vol, target, pitch; bool loop, active, stopping; };
	Voice g_v[MAXV];
	bool g_muted = false;
	int g_ambientCh = -1;
	std::string g_ambientFile;

	unsigned short U16(const unsigned char* p) { return (unsigned short)(p[0] | (p[1] << 8)); }
	unsigned int   U32(const unsigned char* p) { return (unsigned int)(p[0] | (p[1] << 8) | (p[2] << 16) | ((unsigned int)p[3] << 24)); }

	// قراءة WAV (PCM 16 بت ، أحادي أو ستيريو) → عينات أحادية
	Wav* LoadWav(const char* name)
	{
		std::map<std::string, Wav*>::iterator it = g_wavs.find(name);
		if (it != g_wavs.end()) return it->second;
		Wav* res = NULL;
		std::string path = std::string("sounds/") + name;
		FILE* f = fopen(path.c_str(), "rb");
		if (f)
		{
			fseek(f, 0, SEEK_END); long n = ftell(f); fseek(f, 0, SEEK_SET);
			std::vector<unsigned char> d(n);
			if (n > 44 && fread(&d[0], 1, n, f) == (size_t)n && memcmp(&d[0], "RIFF", 4) == 0)
			{
				int ch = 1, rate = RATE, bits = 16; long pos = 12;
				while (pos + 8 <= n)
				{
					unsigned int sz = U32(&d[pos + 4]);
					if (memcmp(&d[pos], "fmt ", 4) == 0) { ch = U16(&d[pos + 10]); rate = (int)U32(&d[pos + 12]); bits = U16(&d[pos + 22]); }
					else if (memcmp(&d[pos], "data", 4) == 0 && bits == 16 && ch >= 1 && ch <= 2)
					{
						long cnt = (long)sz / 2 / ch; if (pos + 8 + cnt * 2 * ch > n) cnt = (n - pos - 8) / 2 / ch;
						res = new Wav; res->rate = rate; res->s.resize(cnt);
						for (long i = 0; i < cnt; i++)
						{
							int a = (short)U16(&d[pos + 8 + i * 2 * ch]);
							if (ch == 2) a = (a + (short)U16(&d[pos + 8 + i * 4 + 2])) / 2;
							res->s[i] = (short)a;
						}
						break;
					}
					pos += 8 + sz + (sz & 1);
				}
			}
			fclose(f);
		}
		g_wavs[name] = res;                                          // NULL = ملف مفقود (نتذكر ذلك فلا نعيد المحاولة)
		return res;
	}

	int FreeVoice()
	{
		for (int i = 0; i < MAXV; i++) if (!g_v[i].active) return i;
		int best = -1; float bv = 2.0f;                              // نستبدل أضعف مؤثر غير متكرر
		for (int i = 0; i < MAXV; i++) if (!g_v[i].loop && g_v[i].vol < bv) { bv = g_v[i].vol; best = i; }
		return best;
	}
}

// ---------- المزج: n عينة أحادية 16 بت ----------
void Sound::MixToBuffer(short* out, int n)
{
	const float slew = 1.0f / (0.25f * RATE);
	for (int k = 0; k < n; k++)
	{
		float acc = 0;
		for (int i = 0; i < MAXV; i++)
		{
			Voice& v = g_v[i];
			if (!v.active) continue;
			if (v.vol < v.target) { v.vol += slew; if (v.vol > v.target) v.vol = v.target; }
			else if (v.vol > v.target) { v.vol -= slew; if (v.vol < v.target) v.vol = v.target; }
			if (v.stopping && v.vol <= 0.0005f) { v.active = false; continue; }
			long size = (long)v.w->s.size();
			long i0 = (long)v.pos;
			if (i0 >= size) { if (v.loop) { v.pos -= size; i0 = (long)v.pos; } else { v.active = false; continue; } }
			long i1 = i0 + 1; if (i1 >= size) i1 = v.loop ? 0 : i0;
			float fr = (float)(v.pos - i0);
			acc += (v.w->s[i0] + (v.w->s[i1] - v.w->s[i0]) * fr) * (1.0f / 32768.0f) * v.vol;
			v.pos += v.pitch * v.w->rate / (double)RATE;
		}
		acc *= g_muted ? 0.0f : 0.8f;
		acc = acc / (1.0f + 0.35f * fabsf(acc));                     // قصّ ناعم يمنع التشويه عند ازدحام الأصوات
		int o = (int)(acc * 32767.0f * 1.15f);
		out[k] = (short)(o > 32767 ? 32767 : (o < -32768 ? -32768 : o));
	}
}

int Sound::SampleRate() { return RATE; }
void Sound::SetMuted(bool m) { g_muted = m; }
bool Sound::Muted() { return g_muted; }
void Sound::ToggleMute() { g_muted = !g_muted; }

void Sound::PlayEffect(const char* file, float volume, float pitch)
{
	Wav* w = LoadWav(file);
	if (!w || volume <= 0.001f) return;
	int i = FreeVoice(); if (i < 0) return;
	Voice& v = g_v[i];
	v.w = w; v.pos = 0; v.vol = v.target = volume; v.pitch = pitch; v.loop = false; v.active = true; v.stopping = false;
}

int Sound::StartLoop(const char* file, float volume)
{
	Wav* w = LoadWav(file);
	if (!w) return -1;
	int i = FreeVoice(); if (i < 0) return -1;
	Voice& v = g_v[i];
	v.w = w; v.pos = 0; v.vol = 0; v.target = volume; v.pitch = 1.0f; v.loop = true; v.active = true; v.stopping = false;
	return i;
}
void Sound::SetLoopVolume(int ch, float volume)
{
	if (ch < 0 || ch >= MAXV || !g_v[ch].active || !g_v[ch].loop) return;
	g_v[ch].target = volume < 0 ? 0 : volume;
}
void Sound::StopLoop(int ch)
{
	if (ch < 0 || ch >= MAXV || !g_v[ch].active || !g_v[ch].loop) return;
	g_v[ch].target = 0; g_v[ch].stopping = true;
}

void Sound::PlayAmbient(const char* file)                              // للتوافق: قناة خلفية واحدة تتبدل
{
	if (g_ambientFile == file) return;
	g_ambientFile = file;
	if (g_ambientCh >= 0) StopLoop(g_ambientCh);
	g_ambientCh = g_ambientFile.empty() ? -1 : StartLoop(file, 0.6f);
}
void Sound::SetAmbientVolume(int v) { SetLoopVolume(g_ambientCh, v / 1000.0f); }

#ifdef _WIN32
// ---------- جهاز الصوت: waveOut بمخازن متتابعة ----------
static const int NBUF = 6, BUFN = 1100;                                // 6 × 50 ملي ثانية
static HWAVEOUT g_hwo = NULL;
static WAVEHDR g_hdr[NBUF];
static short g_buf[NBUF][BUFN];

void Sound::Init()
{
	memset(g_v, 0, sizeof(g_v));
	WAVEFORMATEX wf; ZeroMemory(&wf, sizeof(wf));
	wf.wFormatTag = WAVE_FORMAT_PCM; wf.nChannels = 1; wf.nSamplesPerSec = RATE; wf.wBitsPerSample = 16;
	wf.nBlockAlign = 2; wf.nAvgBytesPerSec = RATE * 2;
	if (waveOutOpen(&g_hwo, WAVE_MAPPER, &wf, 0, 0, CALLBACK_NULL) != MMSYSERR_NOERROR) { g_hwo = NULL; return; }
	for (int i = 0; i < NBUF; i++)
	{
		ZeroMemory(&g_hdr[i], sizeof(WAVEHDR));
		g_hdr[i].lpData = (LPSTR)g_buf[i]; g_hdr[i].dwBufferLength = BUFN * 2;
		waveOutPrepareHeader(g_hwo, &g_hdr[i], sizeof(WAVEHDR));
		MixToBuffer(g_buf[i], BUFN);
		waveOutWrite(g_hwo, &g_hdr[i], sizeof(WAVEHDR));
	}
}
void Sound::Update(float)
{
	if (!g_hwo) return;
	for (int i = 0; i < NBUF; i++)
		if (g_hdr[i].dwFlags & WHDR_DONE) { MixToBuffer(g_buf[i], BUFN); waveOutWrite(g_hwo, &g_hdr[i], sizeof(WAVEHDR)); }
}
void Sound::Shutdown()
{
	if (g_hwo)
	{
		waveOutReset(g_hwo);
		for (int i = 0; i < NBUF; i++) waveOutUnprepareHeader(g_hwo, &g_hdr[i], sizeof(WAVEHDR));
		waveOutClose(g_hwo); g_hwo = NULL;
	}
	for (std::map<std::string, Wav*>::iterator it = g_wavs.begin(); it != g_wavs.end(); ++it) delete it->second;
	g_wavs.clear();
}
#else
void Sound::Init() { memset(g_v, 0, sizeof(g_v)); }
void Sound::Update(float) {}
void Sound::Shutdown() { for (std::map<std::string, Wav*>::iterator it = g_wavs.begin(); it != g_wavs.end(); ++it) delete it->second; g_wavs.clear(); }
#endif

void ZoneManager::Update(float x, float y, float z)
{
	int found = -1;
	for (size_t i = 0; i < zones.size(); i++)
		if (zones[i].box.Contains(x, y, z)) { found = (int)i; break; }
	if (found != current)
	{
		current = found;
		Sound::PlayAmbient(current >= 0 ? zones[current].ambient.c_str() : "");
	}
}

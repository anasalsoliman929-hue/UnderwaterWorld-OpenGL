// Sound.h : نظام صوت بسيط بخلّاط (Mixer) خاص بنا فوق waveOut (ويندوز) ـ يعمل بلا مكتبات إضافية.
//   كل الأصوات WAV (16 بت) في مجلد sounds ، تُحمَّل عند أول استعمال. صوت مفقود = صمت (لا يتعطل البرنامج).
//
//   Sound::PlayEffect("fx_door_open.wav", 0.8f, 1.0f);    // مؤثر قصير: الشدة 0..1 والنغمة (pitch) ، ويمكن تشغيل عدة مؤثرات معاً
//   int ch = Sound::StartLoop("amb_water.wav", 0.4f);     // صوت متكرر ، يرجع رقم القناة
//   Sound::SetLoopVolume(ch, 0.7f);                       // تغيير الشدة (تتغير بنعومة بلا نقرات): للاقتراب والابتعاد
//   Sound::StopLoop(ch);                                  // إيقاف (بتلاشٍ)
//   Sound::MixToBuffer(buf, n);                           // (للاختبار) يملأ n عينة بالمزيج الحالي
#pragma once
#include "Common.h"
#include "Collision.h"

class Sound
{
public:
	static void Init();
	static void Shutdown();
	static void Update(float dt);                       // يملأ المخازن الصوتية (يُستدعى كل إطار)

	static void PlayEffect(const char* file, float volume = 1.0f, float pitch = 1.0f);
	static int  StartLoop(const char* file, float volume = 0.0f);
	static void SetLoopVolume(int channel, float volume);
	static void StopLoop(int channel);

	static void SetMuted(bool m);
	static bool Muted();
	static void ToggleMute();
	static void MixToBuffer(short* out, int samples);   // للاختبار بلا جهاز صوت
	static int  SampleRate();

	// للتوافق مع الإصدارات السابقة
	static void PlayAmbient(const char* file);          // "" = إيقاف
	static void SetAmbientVolume(int v);                // 0 - 1000
};

struct Zone
{
	std::string name;
	AABB box;
	std::string ambient;       // ملف صوت هذه المنطقة ("" = صمت)
};

class ZoneManager
{
public:
	ZoneManager() : current(-1) {}
	void Add(const char* name, const AABB& box, const char* ambientFile) { Zone z; z.name = name; z.box = box; z.ambient = ambientFile; zones.push_back(z); }
	void Update(float x, float y, float z);             // استدعِها بموضع الكاميرا
	const char* CurrentName() const { return current >= 0 ? zones[current].name.c_str() : "-"; }
	int  Count() const { return (int)zones.size(); }
	bool GetCenter(int i, float& x, float& y, float& z) const { if (i < 0 || i >= Count()) return false; zones[i].box.Center(x, y, z); return true; }
private:
	std::vector<Zone> zones;
	int current;
};

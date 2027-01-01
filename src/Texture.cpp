#include "Common.h"
#include "Texture.h"

static std::map<std::string, GLuint>& Cache() { static std::map<std::string, GLuint> c; return c; }
static std::map<std::string, bool>&   AlphaCache() { static std::map<std::string, bool> c; return c; }

static std::string Ext(const char* f)
{
	std::string s(f);
	size_t p = s.rfind('.');
	std::string e = (p == std::string::npos) ? "" : s.substr(p + 1);
	for (size_t i = 0; i < e.size(); i++) if (e[i] >= 'A' && e[i] <= 'Z') e[i] = (char)(e[i] - 'A' + 'a');
	return e;
}

GLuint TextureManager::Upload(int w, int h, const unsigned char* rgba, bool repeat)
{
	GLuint id;
	glGenTextures(1, &id);
	glBindTexture(GL_TEXTURE_2D, id);
	gluBuild2DMipmaps(GL_TEXTURE_2D, 4, w, h, GL_RGBA, GL_UNSIGNED_BYTE, rgba);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_LINEAR);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
	glTexParameterf(GL_TEXTURE_2D, 0x84FE, 8.0f);              // Anisotropic filtering (إن كانت مدعومة): أرضيات حادة عند الزوايا المائلة
	GLint wrap = repeat ? GL_REPEAT : GL_CLAMP_TO_EDGE;
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, wrap);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, wrap);
	return id;
}

GLuint TextureManager::MakeChecker(int cells, float r1, float g1, float b1, float r2, float g2, float b2)
{
	const int N = 64;
	std::vector<unsigned char> px(N * N * 4);
	for (int y = 0; y < N; y++)
		for (int x = 0; x < N; x++)
		{
			bool a = (((x * cells / N) + (y * cells / N)) % 2) == 0;
			px[(y * N + x) * 4 + 0] = (unsigned char)((a ? r1 : r2) * 255);
			px[(y * N + x) * 4 + 1] = (unsigned char)((a ? g1 : g2) * 255);
			px[(y * N + x) * 4 + 2] = (unsigned char)((a ? b1 : b2) * 255);
			px[(y * N + x) * 4 + 3] = 255;
		}
	return Upload(N, N, &px[0], true);
}

bool TextureManager::LoadBMP(const char* file, int& w, int& h, std::vector<unsigned char>& rgba, bool& alpha)
{
	FILE* f = fopen(file, "rb");
	if (!f) return false;
	unsigned char hd[54];
	bool ok = false;
	if (fread(hd, 1, 54, f) == 54 && hd[0] == 'B' && hd[1] == 'M')
	{
		int off = *(int*)(hd + 10);
		w = *(int*)(hd + 18);
		h = *(int*)(hd + 22);
		int bpp = *(short*)(hd + 28), comp = *(int*)(hd + 30);
		bool flip = false;
		if (h < 0) { h = -h; flip = true; }                          // صورة مخزّنة من الأعلى للأسفل
		if ((bpp == 24 || bpp == 32) && comp == 0 && w > 0 && h > 0)
		{
			int bytes = bpp / 8, row = (w * bytes + 3) & ~3;
			std::vector<unsigned char> raw(row * h);
			fseek(f, off, SEEK_SET);
			if (fread(&raw[0], 1, raw.size(), f) == raw.size())
			{
				rgba.resize(w * h * 4);
				for (int y = 0; y < h; y++)
					for (int x = 0; x < w; x++)
					{
						const unsigned char* s = &raw[(flip ? (h - 1 - y) : y) * row + x * bytes];
						unsigned char* d = &rgba[(y * w + x) * 4];
						d[0] = s[2]; d[1] = s[1]; d[2] = s[0]; d[3] = (bytes == 4) ? s[3] : 255;
					}
				alpha = (bpp == 32);
				ok = true;
			}
		}
	}
	fclose(f);
	return ok;
}

bool TextureManager::LoadTGA(const char* file, int& w, int& h, std::vector<unsigned char>& rgba, bool& alpha)
{
	FILE* f = fopen(file, "rb");
	if (!f) return false;
	unsigned char hd[18];
	bool ok = false;
	if (fread(hd, 1, 18, f) == 18 && hd[2] == 2 && hd[1] == 0)      // صورة ملونة غير مضغوطة بدون جدول ألوان
	{
		w = hd[12] | (hd[13] << 8); h = hd[14] | (hd[15] << 8);
		int bpp = hd[16];
		bool top = (hd[17] & 0x20) != 0;
		if ((bpp == 24 || bpp == 32) && w > 0 && h > 0)
		{
			int bytes = bpp / 8;
			fseek(f, 18 + hd[0], SEEK_SET);
			std::vector<unsigned char> raw(w * h * bytes);
			if (fread(&raw[0], 1, raw.size(), f) == raw.size())
			{
				rgba.resize(w * h * 4);
				for (int y = 0; y < h; y++)
					for (int x = 0; x < w; x++)
					{
						const unsigned char* s = &raw[((top ? (h - 1 - y) : y) * w + x) * bytes];
						unsigned char* d = &rgba[(y * w + x) * 4];
						d[0] = s[2]; d[1] = s[1]; d[2] = s[0]; d[3] = (bytes == 4) ? s[3] : 255;
					}
				alpha = (bpp == 32);
				ok = true;
			}
		}
	}
	fclose(f);
	return ok;
}

GLuint TextureManager::Load(const char* file, bool repeat, bool* hasAlpha)
{
	std::string key = std::string(file) + (repeat ? "|r" : "|c");
	std::map<std::string, GLuint>::iterator it = Cache().find(key);
	if (it != Cache().end()) { if (hasAlpha) *hasAlpha = AlphaCache()[key]; return it->second; }

	int w = 0, h = 0;
	bool alpha = false, ok = false;
	std::vector<unsigned char> px;
	std::string e = Ext(file);
	if (e == "bmp") ok = LoadBMP(file, w, h, px, alpha);
	else if (e == "tga") ok = LoadTGA(file, w, h, px, alpha);

	GLuint id;
	if (ok) id = Upload(w, h, &px[0], repeat);
	else
	{
		char msg[300];
		sprintf(msg, "Texture not loaded: %s\n", file);
#ifdef _WIN32
		OutputDebugStringA(msg);
#else
		fputs(msg, stderr);
#endif
		id = MakeChecker();
	}
	Cache()[key] = id;
	AlphaCache()[key] = alpha;
	if (hasAlpha) *hasAlpha = alpha;
	return id;
}

void TextureManager::Clear()
{
	for (std::map<std::string, GLuint>::iterator it = Cache().begin(); it != Cache().end(); ++it)
		glDeleteTextures(1, &it->second);
	Cache().clear();
	AlphaCache().clear();
}

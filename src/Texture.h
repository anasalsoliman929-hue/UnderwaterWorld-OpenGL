// Texture.h : تحميل الصور (BMP 24 بت ، TGA 24/32 بت مع شفافية) مع تخزين مؤقت
//   GLuint t = TextureManager::Load("textures/sand.bmp");
//   TextureManager::Bind(t);  ... glEnable(GL_TEXTURE_2D) ...
// إن لم يوجد الملف ترجع صورة مربعات (وردي/أسود) كي ترى الخطأ بسهولة
#pragma once
#include "Common.h"

class TextureManager
{
public:
	static GLuint Load(const char* file, bool repeat = true, bool* hasAlpha = NULL);
	static void   Bind(GLuint id) { glBindTexture(GL_TEXTURE_2D, id); }
	static void   Clear();                          // حذف كل الصور
	// صورة تُولَّد بالكود (مربعات) : للاختبار أو للنقص
	static GLuint MakeChecker(int cells = 8, float r1 = 1, float g1 = 0, float b1 = 1, float r2 = 0, float g2 = 0, float b2 = 0);
private:
	static bool LoadBMP(const char* file, int& w, int& h, std::vector<unsigned char>& rgba, bool& alpha);
	static bool LoadTGA(const char* file, int& w, int& h, std::vector<unsigned char>& rgba, bool& alpha);
	static GLuint Upload(int w, int h, const unsigned char* rgba, bool repeat);
};

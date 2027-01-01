// Hud.h : واجهة المستخدم (نص التفاعل واسم المنطقة)
#pragma once
#include "Common.h"
#include "Texture.h"

// ============================================================
//  واجهة المستخدم (HUD): نص بخط مرسوم كنسيج (أطلس textures/font.tga) على الشاشة ثنائية الأبعاد
//    Project()  يحوّل نقطة عالمية إلى إحداثيات الشاشة (بعد وضع الكاميرا وقبل Begin)
//    Prompt()   لوحة "Press [F] to ..." (أو Z/X/C في البيوت)   ،   Banner()  اسم المنطقة عند دخولها
// ============================================================
class Hud
{
public:
	Hud() : w(1), h(1), font(0) {}
	void Init() { font = TextureManager::Load("textures/font.tga", false); }
	void Resize(int W, int H) { w = (float)W; h = (float)H; }
	float Width() const { return w; }
	float Height() const { return h; }

	bool Project(float x, float y, float z, float& sx, float& sy) const;

	void Begin() const;
	void End() const;

	float TextWidth(const char* s, float size) const { return (float)strlen(s) * size * 0.56f; }

	void Rect(float x0, float y0, float x1, float y1, float r, float g, float b, float a) const;
	// نص بخط الأطلس مع ظل أسود (x = بداية النص ، y = أسفل الأحرف)
	void Text(float x, float y, float size, const char* s, float r, float g, float b, float a) const;
	void TextCentered(float cx, float y, float size, const char* s, float r, float g, float b, float a) const;

	// "Press [key] to <action>" في لوحة داكنة، مركزها الأفقي cx وأسفلها y
	void Prompt(float cx, float y, char key, const char* action) const;

	// اسم المنطقة: يظهر ثم يتلاشى (timer يتناقص من 3.5)
	void Banner(const char* name, float timer) const;

private:
	float w, h;
	GLuint font;

	void Glyphs(float x, float y, float size, const char* s, float r, float g, float b, float a) const;
};

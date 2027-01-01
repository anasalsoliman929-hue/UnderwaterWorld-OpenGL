#include "Common.h"
#include "Core/Hud.h"
#include "Core/DrawUtils.h"

bool Hud::Project(float x, float y, float z, float& sx, float& sy) const
{
	double mv[16], pr[16], ox, oy, oz;
	GLint vp[4];
	glGetDoublev(GL_MODELVIEW_MATRIX, mv); glGetDoublev(GL_PROJECTION_MATRIX, pr); glGetIntegerv(GL_VIEWPORT, vp);
	if (gluProject(x, y, z, mv, pr, vp, &ox, &oy, &oz) != GL_TRUE || oz < 0.0 || oz > 1.0) return false;
	sx = (float)ox; sy = (float)oy;
	return true;
}

void Hud::Begin() const
{
	glPushAttrib(GL_ENABLE_BIT | GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT | GL_CURRENT_BIT | GL_TEXTURE_BIT);
	glDisable(GL_LIGHTING); glDisable(GL_FOG); glDisable(GL_DEPTH_TEST); glDisable(GL_CULL_FACE); glDisable(GL_TEXTURE_2D);
	glEnable(GL_BLEND); glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
	glMatrixMode(GL_PROJECTION); glPushMatrix(); glLoadIdentity(); glOrtho(0, w, 0, h, -1, 1);
	glMatrixMode(GL_MODELVIEW);  glPushMatrix(); glLoadIdentity();
}

void Hud::End() const
{
	glMatrixMode(GL_PROJECTION); glPopMatrix();
	glMatrixMode(GL_MODELVIEW);  glPopMatrix();
	glPopAttrib();
}

void Hud::Rect(float x0, float y0, float x1, float y1, float r, float g, float b, float a) const
{
	glDisable(GL_TEXTURE_2D);
	glColor4f(r, g, b, a);
	glBegin(GL_QUADS); glVertex2f(x0, y0); glVertex2f(x1, y0); glVertex2f(x1, y1); glVertex2f(x0, y1); glEnd();
}

void Hud::Text(float x, float y, float size, const char* s, float r, float g, float b, float a) const
{
	Glyphs(x + size * 0.07f, y - size * 0.07f, size, s, 0, 0, 0, a * 0.85f);
	Glyphs(x, y, size, s, r, g, b, a);
}

void Hud::TextCentered(float cx, float y, float size, const char* s, float r, float g, float b, float a) const
{
	Text(cx - TextWidth(s, size) * 0.5f, y, size, s, r, g, b, a);
}

void Hud::Prompt(float cx, float y, char keyName, const char* action) const
{
	const float size = 24.0f, key = size * 1.15f, gap = size * 0.35f, pad = size * 0.6f;
	char tail[96], name[2] = {keyName, 0}; sprintf(tail, "to %s", action);
	float w1 = TextWidth("Press", size), w2 = TextWidth(tail, size);
	float total = w1 + gap + key + gap + w2, x0 = cx - total * 0.5f;
	Rect(x0 - pad, y - pad * 0.55f, x0 + total + pad, y + key + pad * 0.55f, 0.04f, 0.08f, 0.14f, 0.72f);
	Rect(x0 - pad, y - pad * 0.55f, x0 + total + pad, y - pad * 0.55f + 3.0f, 1.0f, 0.82f, 0.25f, 0.9f);       // خط ذهبي سفلي
	Text(x0, y + (key - size) * 0.5f, size, "Press", 1, 1, 1, 1);
	float kx = x0 + w1 + gap;
	Rect(kx, y, kx + key, y + key, 1.0f, 0.82f, 0.25f, 1.0f);
	Glyphs(kx + (key - size) * 0.5f + size * 0.0f, y + (key - size) * 0.5f, size, name, 0.1f, 0.06f, 0.0f, 1.0f);
	Text(kx + key + gap, y + (key - size) * 0.5f, size, tail, 1, 1, 1, 1);
}

void Hud::Banner(const char* name, float timer) const
{
	float a = Clamp(MinF(timer / 0.8f, (3.5f - timer) / 0.35f), 0.0f, 1.0f);
	if (a <= 0.0f) return;
	const float size = 46.0f;
	float cx = w * 0.5f, y = h * 0.84f, tw = TextWidth(name, size);
	Rect(cx - tw * 0.5f - 40, y - 16, cx + tw * 0.5f + 40, y + size + 16, 0.04f, 0.08f, 0.14f, 0.45f * a);
	Rect(cx - tw * 0.5f - 40, y - 16, cx + tw * 0.5f + 40, y - 12, 1.0f, 0.82f, 0.25f, 0.9f * a);
	TextCentered(cx, y, size, name, 1.0f, 0.93f, 0.62f, a);
}

void Hud::Glyphs(float x, float y, float size, const char* s, float r, float g, float b, float a) const
{
	glEnable(GL_TEXTURE_2D); glBindTexture(GL_TEXTURE_2D, font);
	glColor4f(r, g, b, a);
	glBegin(GL_QUADS);
	for (; *s; s++)
	{
		int c = (unsigned char)*s; if (c < 32 || c > 127) c = '?';
		int i = c - 32, col = i % 16, row = i / 16;
		float u0 = col / 16.0f, u1 = (col + 1) / 16.0f, v1 = 1.0f - row / 8.0f, v0 = 1.0f - (row + 1) / 8.0f;
		float xl = x - size * 0.22f;                                   // الحرف في وسط خليته فنزيحها ليبدأ النص عند x
		glTexCoord2f(u0, v0); glVertex2f(xl, y);        glTexCoord2f(u1, v0); glVertex2f(xl + size, y);
		glTexCoord2f(u1, v1); glVertex2f(xl + size, y + size); glTexCoord2f(u0, v1); glVertex2f(xl, y + size);
		x += size * 0.56f;
	}
	glEnd();
}

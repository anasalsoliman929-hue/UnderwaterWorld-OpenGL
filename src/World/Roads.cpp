#include "Common.h"
#include "World/Roads.h"
#include "Core/DrawUtils.h"

const RoadRect& Roads::R(int i)
{
	static const RoadRect r[3] = { {-62, -4, 76, 4}, {-43, 4, -37, 20}, {47, -30, 53, -4} };    // الرئيسي ، فرع الميناء ، فرع الألعاب
	return r[i];
}

bool Roads::OnRoad(float x, float z) const
{
	for (int i = 0; i < 3; i++) { const RoadRect& r = R(i); if (x > r.x0 - 1.6f && x < r.x1 + 1.6f && z > r.z0 - 1.6f && z < r.z1 + 1.6f) return true; }
	return false;
}

void Roads::Init(World& w)
{
	list.Begin();
	Matte();
	// ---- الأسفلت ----
	UseTex(Tex("road.bmp")); glColor3f(1, 1, 1);
	glBegin(GL_QUADS); glNormal3f(0, 1, 0);
	for (int i = 0; i < 3; i++)
	{
		const RoadRect& r = R(i);
		glTexCoord2f(r.x0 / 4, r.z0 / 4); glVertex3f(r.x0, 0.04f, r.z0);
		glTexCoord2f(r.x0 / 4, r.z1 / 4); glVertex3f(r.x0, 0.04f, r.z1);
		glTexCoord2f(r.x1 / 4, r.z1 / 4); glVertex3f(r.x1, 0.04f, r.z1);
		glTexCoord2f(r.x1 / 4, r.z0 / 4); glVertex3f(r.x1, 0.04f, r.z0);
	}
	glEnd();
	// ---- الأرصفة (مرتفعة 12 سم) ----
	UseTex(Tex("pavement.bmp"));
	const float sw[10][4] = { {-62, -5.5f, 47, -4}, {53, -5.5f, 76, -4}, {-62, 4, -43, 5.5f}, {-37, 4, 76, 5.5f},
	                          {-44.5f, 5.5f, -43, 20}, {-37, 5.5f, -35.5f, 20}, {45.5f, -30, 47, -5.5f}, {53, -30, 54.5f, -5.5f}, {-62, -5.5f, -62, -5.5f}, {0, 0, 0, 0} };
	for (int i = 0; i < 8; i++) TBox(sw[i][0], 0, sw[i][1], sw[i][2], 0.12f, sw[i][3], 2.0f, 1, 1, 1);
	NoTex();
	// ---- خط أصفر متقطع في الوسط ----
	glDisable(GL_LIGHTING); glColor3f(0.95f, 0.78f, 0.15f);
	glBegin(GL_QUADS);
	for (float x = -60.0f; x < 74.0f; x += 6.0f)
	{
		if (fabsf(x - (-40.0f)) < 4.5f || fabsf(x - 50.0f) < 4.5f || fabsf(x) < 4.5f) continue;     // لا خط عند التقاطعات والمسرب
		glVertex3f(x, 0.05f, -0.1f); glVertex3f(x, 0.05f, 0.1f); glVertex3f(x + 3.0f, 0.05f, 0.1f); glVertex3f(x + 3.0f, 0.05f, -0.1f);
	}
	for (float z = 6.0f; z < 19.0f; z += 4.0f) { glVertex3f(-40.1f, 0.05f, z); glVertex3f(-40.1f, 0.05f, z + 2.0f); glVertex3f(-39.9f, 0.05f, z + 2.0f); glVertex3f(-39.9f, 0.05f, z); }
	for (float z = -28.0f; z < -7.0f; z += 4.0f) { glVertex3f(49.9f, 0.05f, z); glVertex3f(49.9f, 0.05f, z + 2.0f); glVertex3f(50.1f, 0.05f, z + 2.0f); glVertex3f(50.1f, 0.05f, z); }
	glColor3f(0.92f, 0.92f, 0.92f);                                              // مسرب مشاة عند نقطة البداية
	for (int k = -4; k <= 4; k++) { float x = 0.8f * k; glVertex3f(x - 0.2f, 0.05f, -3.5f); glVertex3f(x - 0.2f, 0.05f, 3.5f); glVertex3f(x + 0.2f, 0.05f, 3.5f); glVertex3f(x + 0.2f, 0.05f, -3.5f); }
	glEnd();
	glEnable(GL_LIGHTING);
	Matte();

	// ---- أعمدة إنارة على جانبي الطريق (متوهجة) ----
	const float ln[8] = {-56, -40, -19, -1, 10, 28, 40, 66}, ls[8] = {-56, -30, -14, 6, 22, 38, 60, 70};
	for (int side = 0; side < 2; side++)
		for (int k = 0; k < 8; k++)
		{
			float x = side == 0 ? ln[k] : ls[k], z = side == 0 ? -4.75f : 4.75f, d = side == 0 ? 1.0f : -1.0f;
			if (side == 1 && fabsf(x + 40.0f) < 5.0f) continue;
			if (side == 0 && fabsf(x - 50.0f) < 5.0f) continue;
			Cyl(x, 0.12f, z, 0.2f, 0.3f, 0.2f, 0.22f, 0.25f);
			Cyl(x, 0.4f, z, 0.08f, 4.0f, 0.18f, 0.2f, 0.23f);
			Box(x, 4.4f, z + 0.5f * d, 0.1f, 0.1f, 1.1f, 0.18f, 0.2f, 0.23f);
			{ Material m(1.0f, 0.95f, 0.7f, 1, 0.2f, 20.0f); m.SetEmission(0.95f, 0.85f, 0.5f); m.Apply(); }
			glPushMatrix(); glTranslatef(x, 4.3f, z + 1.0f * d); gluSphere(Quad(), 0.28f, 10, 8); glPopMatrix();
			Matte();
			w.AddBox(x - 0.2f, 0, z - 0.2f, x + 0.2f, 4.5f, z + 0.2f);
		}
	// ---- مقاعد أمام البيوت ----
	const float bx[3] = {-19.0f, 4.0f, 34.0f};
	for (int k = 0; k < 3; k++)
	{
		float x = bx[k], z = -4.85f;
		Box(x, 0.5f, z, 1.9f, 0.1f, 0.55f, 0.55f, 0.36f, 0.18f);            // المقعد
		Box(x, 0.95f, z - 0.27f, 1.9f, 0.5f, 0.08f, 0.55f, 0.36f, 0.18f);   // الظهر
		Box(x - 0.8f, 0.25f, z, 0.1f, 0.5f, 0.5f, 0.2f, 0.2f, 0.22f); Box(x + 0.8f, 0.25f, z, 0.1f, 0.5f, 0.5f, 0.2f, 0.2f, 0.22f);
		w.AddBox(x - 1.0f, 0, z - 0.3f, x + 1.0f, 1.2f, z + 0.3f);
	}
	// ---- صناديق بريد أمام الأناناس وصخرة باتريك ----
	const float mx[2] = {-24.2f, -15.5f};
	for (int k = 0; k < 2; k++)
	{
		Cyl(mx[k], 0.12f, -5.3f, 0.05f, 1.0f, 0.3f, 0.2f, 0.1f);
		Box(mx[k], 1.3f, -5.3f, 0.5f, 0.4f, 0.75f, k ? 0.2f : 0.85f, k ? 0.45f : 0.2f, k ? 0.85f : 0.2f);
		Box(mx[k], 1.52f, -5.3f, 0.52f, 0.05f, 0.77f, 0.15f, 0.15f, 0.17f);
	}
	// ---- لافتة الشارع (وجهان) ----
	Cyl(6.4f, 0.12f, -5.3f, 0.09f, 3.4f, 0.22f, 0.22f, 0.25f); Cyl(9.6f, 0.12f, -5.3f, 0.09f, 3.4f, 0.22f, 0.22f, 0.25f);
	UseTex(TexClamp("sign_street.tga")); glEnable(GL_ALPHA_TEST); glAlphaFunc(GL_GREATER, 0.5f); glColor3f(1, 1, 1);
	glBegin(GL_QUADS);
		glNormal3f(0, 0, 1);  glTexCoord2f(0, 0); glVertex3f(6.3f, 2.3f, -5.2f); glTexCoord2f(1, 0); glVertex3f(9.7f, 2.3f, -5.2f); glTexCoord2f(1, 1); glVertex3f(9.7f, 3.5f, -5.2f); glTexCoord2f(0, 1); glVertex3f(6.3f, 3.5f, -5.2f);
		glNormal3f(0, 0, -1); glTexCoord2f(1, 0); glVertex3f(9.7f, 2.3f, -5.4f); glTexCoord2f(0, 0); glVertex3f(6.3f, 2.3f, -5.4f); glTexCoord2f(0, 1); glVertex3f(6.3f, 3.5f, -5.4f); glTexCoord2f(1, 1); glVertex3f(9.7f, 3.5f, -5.4f);
	glEnd();
	glDisable(GL_ALPHA_TEST); NoTex();
	w.AddBox(6.2f, 0, -5.5f, 6.6f, 3.6f, -5.1f); w.AddBox(9.4f, 0, -5.5f, 9.8f, 3.6f, -5.1f);
	list.End();
}

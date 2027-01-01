#include "Common.h"
#include "Sections/Harbor/HarborKioskUnit.h"
#include "Core/DrawUtils.h"

static const float KR = 3.4f, KT = 0.2f, KH = 3.6f, DOOR_W = 0.90f, DOOR_H = 2.5f;      // نصف القطر ، السماكة ، الارتفاع ، نصف عرض الباب وارتفاعه
enum { STAVES = 24 };                                                // اللوحان 0 و 23 أمام الباب

HarborKioskUnit::HarborKioskUnit() : door(DOOR_W, DOOR_H, KR - 0.02f) {}

void HarborKioskUnit::Staves(bool inside)
{
	const float ys[4] = {0, DOOR_H, 3.0f, KH}, sgn = inside ? -1.0f : 1.0f;
	glBegin(GL_QUADS);
	for (int j = 0; j < 3; j++)
		for (int i = 0; i < STAVES; i++)
		{
			if (j == 0 && (i == 0 || i == STAVES - 1)) continue;
			float a0 = 2 * PI * i / STAVES, a1 = 2 * PI * (i + 1) / STAVES, c = (inside ? 0.85f : 0.78f) + 0.22f * Rand01(i * 7 + 2);
			float R0 = (inside ? KR - KT : KR) + 0.22f * sinf(PI * ys[j] / KH), R1 = (inside ? KR - KT : KR) + 0.22f * sinf(PI * ys[j + 1] / KH);     // بطن البرميل
			glColor3f(c, 0.82f * c, 0.62f * c);
			glNormal3f(sgn * sinf((a0 + a1) / 2), 0, sgn * cosf((a0 + a1) / 2));
			glTexCoord2f(i * 0.45f, ys[j] / 2);        glVertex3f(R0 * sinf(a0), ys[j], R0 * cosf(a0));
			glTexCoord2f(i * 0.45f + 0.45f, ys[j] / 2); glVertex3f(R0 * sinf(a1), ys[j], R0 * cosf(a1));
			glTexCoord2f(i * 0.45f + 0.45f, ys[j + 1] / 2); glVertex3f(R1 * sinf(a1), ys[j + 1], R1 * cosf(a1));
			glTexCoord2f(i * 0.45f, ys[j + 1] / 2);    glVertex3f(R1 * sinf(a0), ys[j + 1], R1 * cosf(a0));
		}
	glEnd();
}

void HarborKioskUnit::BuildBarrel()
{
	barrel.Begin();
	Matte();
	UseTex(Tex("wood_wall.bmp"));
	Staves(false); Staves(true);
	UseTex(Tex("wood_floor.bmp")); TexGenOn(0.35f, 0, 0, 0, 0.35f, 0);
	FlatDisc(0, 0.06f, 0, KR - 0.05f, 0.95f, 0.85f, 0.75f);
	TexGenOff(); NoTex();
	glColor3f(0.62f, 0.45f, 0.30f); glPushMatrix(); glTranslatef(0, KH, 0); glRotatef(90, 1, 0, 0); gluDisk(Quad(), 0, KR, 24, 4); glPopMatrix();      // السقف
	const float hy[3] = {0.35f, 2.78f, 3.35f};
	for (int h = 0; h < 3; h++)                                       // أطواق حديدية (الأول لا يعبر الباب)
	{
		float R = KR + 0.22f * sinf(PI * hy[h] / KH) + 0.02f;
		for (int i = h ? 0 : 1; i < (h ? STAVES : STAVES - 1); i++)
		{
			float a0 = 2 * PI * i / STAVES, a1 = 2 * PI * (i + 1) / STAVES;
			Tube(R * sinf(a0), hy[h], R * cosf(a0), R * sinf(a1), hy[h], R * cosf(a1), 0.07f, 0.07f, 0.32f, 0.34f, 0.38f);
		}
	}
	for (int s = -1; s <= 1; s += 2)
	{
		Box((DOOR_W + 0.09f) * s, DOOR_H / 2, KR - 0.08f, 0.22f, DOOR_H, 0.50f, 0.30f, 0.18f, 0.10f);       // إطار الباب
		glPushMatrix(); glRotatef(42.0f * s, 0, 1, 0); Porthole(0, 1.9f, KR + 0.23f, 0.45f); glPopMatrix(); // نافذتان
	}
	Box(0, DOOR_H + 0.10f, KR + 0.02f, 2 * DOOR_W + 0.42f, 0.20f, 0.55f, 0.30f, 0.18f, 0.10f);
	glBegin(GL_QUADS);                                                // مظلة مخططة حول البرميل
	for (int i = 0; i < STAVES; i++)
	{
		float a0 = 2 * PI * i / STAVES, a1 = 2 * PI * (i + 1) / STAVES, r0 = 4.7f, r1 = 0.3f, y0 = 3.55f, y1 = 5.3f;
		if (i % 2) glColor3f(0.97f, 0.95f, 0.88f); else glColor3f(0.12f, 0.48f, 0.66f);
		glNormal3f(0.37f * sinf((a0 + a1) / 2), 0.93f, 0.37f * cosf((a0 + a1) / 2));
		glVertex3f(r0 * sinf(a0), y0, r0 * cosf(a0)); glVertex3f(r0 * sinf(a1), y0, r0 * cosf(a1)); glVertex3f(r1 * sinf(a1), y1, r1 * cosf(a1)); glVertex3f(r1 * sinf(a0), y1, r1 * cosf(a0));
		glVertex3f(r0 * sinf(a0), y0 - 0.28f, r0 * cosf(a0)); glVertex3f(r0 * sinf(a1), y0 - 0.28f, r0 * cosf(a1)); glVertex3f(r0 * sinf(a1), y0, r0 * cosf(a1)); glVertex3f(r0 * sinf(a0), y0, r0 * cosf(a0));
	}
	glEnd();
	Cyl(0, 5.2f, 0, 0.05f, 1.5f, 0.30f, 0.20f, 0.12f);                // سارية وعلم
	glColor3f(0.95f, 0.75f, 0.15f); glBegin(GL_TRIANGLES); glNormal3f(0, 0, 1); glVertex3f(0.04f, 6.7f, 0); glVertex3f(0.04f, 6.1f, 0); glVertex3f(1.0f, 6.4f, 0); glEnd();
	barrel.End();
}

void HarborKioskUnit::BuildFurniture()
{
	furniture.Begin();
	Matte();
	UseTex(Tex("wood_floor.bmp"));                                    // مكتب القبطان
	TBox(-1.2f, 0.06f, -2.0f, 1.2f, 0.95f, -1.3f, 1.2f, 0.75f, 0.56f, 0.42f);
	TBox(-1.3f, 0.95f, -2.1f, 1.3f, 1.03f, -1.2f, 1.2f, 1.0f, 0.85f, 0.70f);
	NoTex();
	Box(-0.6f, 1.05f, -1.6f, 0.50f, 0.02f, 0.40f, 0.96f, 0.95f, 0.88f);        // أوراق وبوصلة وناظور
	FlatDisc(0.25f, 1.045f, -1.6f, 0.22f, 0.70f, 0.55f, 0.20f); FlatDisc(0.25f, 1.055f, -1.6f, 0.17f, 0.96f, 0.95f, 0.90f);
	Box(0.25f, 1.07f, -1.6f, 0.03f, 0.01f, 0.28f, 0.80f, 0.15f, 0.12f);
	Tube(0.70f, 1.09f, -1.75f, 1.05f, 1.09f, -1.45f, 0.055f, 0.040f, 0.72f, 0.55f, 0.22f);
	glPushMatrix(); glTranslatef(0, 2.25f, -3.02f); Picture(TexClamp("harbor_map.bmp"), 2.2f, 1.4f); glPopMatrix();      // خريطة الميناء
	for (int s = 0; s < 2; s++)                                       // رفان وجرار ملونة
	{
		Box(-2.75f, 1.2f + 0.65f * s, -0.4f, 0.42f, 0.06f, 1.7f, 0.45f, 0.28f, 0.14f);
		for (int k = 0; k < 4; k++) { float z = -1.0f + 0.4f * k; Cyl(-2.72f, 1.23f + 0.65f * s, z, 0.11f, 0.26f, 0.35f + 0.14f * k, 0.72f - 0.12f * k, 0.35f + 0.3f * s); Cyl(-2.72f, 1.49f + 0.65f * s, z, 0.12f, 0.04f, 0.90f, 0.85f, 0.75f); }
	}
	Cyl(2.35f, 0.06f, -0.6f, 0.42f, 0.95f, 0.50f, 0.32f, 0.16f); Cyl(2.35f, 0.25f, -0.6f, 0.435f, 0.06f, 0.20f, 0.18f, 0.16f); Cyl(2.35f, 0.75f, -0.6f, 0.435f, 0.06f, 0.20f, 0.18f, 0.16f);     // برميل
	glPushMatrix(); glTranslatef(2.95f, 2.0f, 0.4f); glRotatef(-98, 0, 1, 0); Torus(0.42f, 0.12f, 16, 8, 0.90f, 0.20f, 0.15f, 0.96f, 0.95f, 0.92f); glPopMatrix();        // طوق نجاة
	Cyl(0, 3.1f, 0, 0.02f, 0.5f, 0.25f, 0.2f, 0.15f); GlowBall(0, 3.0f, 0, 0.20f, 1.0f);       // المصباح
	Matte();
	furniture.End();
}

void HarborKioskUnit::Build()
{
	BuildBarrel();
	BuildFurniture();
	door.Build("wood_wall.bmp", 0.45f, 0.75f, 0.90f);
	PlaceLight(light, 0, 2.8f, 0);
	light.SetColor(1.0f, 0.82f, 0.52f);
	light.attConst = 1.0f; light.attLinear = 0.10f; light.attQuad = 0.03f;
	light.enabled = true;
}

void HarborKioskUnit::RegisterColliders(World& world)
{
	RingWall(world, KR - KT, KR + 0.1f, 32, 0, KH);
	Wall(world, -1.1f, DOOR_H, KR - 0.4f, 1.1f, KH, KR + 0.2f);       // فوق الباب
	Wall(world, -2.9f, KH, -2.9f, 2.9f, KH + 1.0f, 2.9f);             // السقف (للكاميرا)
	Wall(world, -1.3f, 0, -2.4f, 1.3f, 1.3f, -1.2f);                  // المكتب
	Wall(world, 1.95f, 0, -1.0f, 2.8f, 1.1f, -0.2f);                  // البرميل
	Wall(world, -3.0f, 0, -1.25f, -2.55f, 2.2f, 0.45f);               // الرفوف
	door.Register(*this, world);
}

void HarborKioskUnit::DrawTransparent() const
{
	SoftDisc(0, 0.05f, 0, 3.2f, 5.0f, 0.45f);
	glDisable(GL_LIGHTING); glColor4f(0.55f, 0.88f, 1.0f, 0.30f);     // زجاج النافذتين
	for (int s = -1; s <= 1; s += 2) { glPushMatrix(); glRotatef(42.0f * s, 0, 1, 0); glTranslatef(0, 1.9f, KR + 0.27f); FillDisc(0.45f, 20); glPopMatrix(); }
	glEnable(GL_LIGHTING);
}

void HarborKioskUnit::DrawOpaque() const { barrel.Call(); furniture.Call(); door.Draw(); Matte(); }

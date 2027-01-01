#include "Common.h"
#include "Sections/EastHomes/SandyTreedomeUnit.h"
#include "Core/DrawUtils.h"

static const float SD_R = 9.0f;                                      // نصف قطر القبة
static const float SD_LOCK_HW = 1.4f, SD_LOCK_H = 3.0f;              // الممر: نصف العرض والارتفاع
static const float SD_LOCK_Z0 = 8.0f, SD_LOCK_Z1 = 12.2f;
enum { SD_SL = 40, SD_ST = 12 };                                     // شبكة القبة: القطعتان -1 و 0 أمام الباب

// ============================================================
//  الشجرة والأثاث
// ============================================================
void SandyFurniture::Tree()
{
	UseTex(Tex("bark.bmp")); TexGenOn(0.35f, 0, 0.35f, 0, 0.35f, 0);
	Tube(0, 0, -2.8f, 0, 1.2f, -2.8f, 1.45f, 0.95f, 0.85f, 0.75f, 0.68f);                  // الجذع
	Tube(0, 1.2f, -2.8f, 0, 4.8f, -2.8f, 0.95f, 0.62f, 0.85f, 0.75f, 0.68f);
	Tube(0, 4.0f, -2.8f, 2.2f, 5.4f, -2.4f, 0.38f, 0.18f, 0.85f, 0.75f, 0.68f);            // الأغصان
	Tube(0, 3.8f, -2.8f, -2.3f, 5.2f, -2.6f, 0.38f, 0.18f, 0.85f, 0.75f, 0.68f);
	Tube(0, 4.4f, -2.8f, 0.2f, 5.6f, -4.4f, 0.35f, 0.18f, 0.85f, 0.75f, 0.68f);
	TexGenOff(); NoTex();
	static const float leaf[8][4] = { {0, 6.2f, -2.7f, 1.75f}, {2.4f, 5.7f, -2.3f, 1.35f}, {-2.5f, 5.5f, -2.5f, 1.40f}, {0.3f, 5.8f, -4.4f, 1.35f},
	                                  {1.3f, 6.6f, -1.6f, 1.15f}, {-1.3f, 6.5f, -1.7f, 1.20f}, {-1.5f, 6.1f, -4.0f, 1.15f}, {1.7f, 6.2f, -3.8f, 1.15f} };
	for (int i = 0; i < 8; i++) Ellipsoid(leaf[i][0], leaf[i][1], leaf[i][2], leaf[i][3], leaf[i][3] * 0.78f, leaf[i][3], 0.20f + 0.05f * (i % 3), 0.55f + 0.06f * (i % 2), 0.18f);
	for (int i = 0; i < 6; i++) Ball(-2.4f + 0.95f * i, 4.75f + 0.25f * (i % 2), -1.55f, 0.11f, 0.66f, 0.42f, 0.16f);      // ثمار البلوط
	// باب بيت الشجرة ونافذته على الجذع
	glPushMatrix(); glTranslatef(0, 0.05f, -1.27f); glRotatef(-17, 1, 0, 0);                  // مائل مع ميل الجذع
		glColor3f(0.30f, 0.18f, 0.09f); ArchFan(0.62f, 1.25f, 0);
		glBegin(GL_QUAD_STRIP);                                                            // سماكة الإطار حتى الجذع
		for (int i = -1; i <= 13; i++)
		{
			float a = PI * Clamp((float)i, 0, 12) / 12, px = 0.62f * cosf(a), py = (i < 0 || i > 12) ? 0 : 1.25f + 0.62f * sinf(a);
			glNormal3f(cosf(a), sinf(a), 0); glVertex3f(px, py, 0); glVertex3f(px, py, -0.45f);
		}
		glEnd();
		glColor3f(0.62f, 0.40f, 0.20f); ArchFan(0.50f, 1.22f, 0.04f);
		Ball(0.32f, 0.85f, 0.08f, 0.06f, 0.92f, 0.76f, 0.22f);
	glPopMatrix();
	Porthole(0, 2.95f, -1.98f, 0.30f);
}

void SandyFurniture::PicnicTable()                                    // طاولة نزهة بمقعدين
{
	glPushMatrix();
	glTranslatef(4.6f, 0, -0.6f);
	UseTex(Tex("wood_floor.bmp"));
	TBox(-1.3f, 0.85f, -0.55f, 1.3f, 0.94f, 0.55f, 1.2f, 0.95f, 0.75f, 0.60f);
	for (int s = -1; s <= 1; s += 2) TBox(-1.3f, 0.45f, 1.0f * s - 0.18f, 1.3f, 0.53f, 1.0f * s + 0.18f, 1.2f, 0.95f, 0.75f, 0.60f);
	NoTex();
	for (int s = -1; s <= 1; s += 2)
	{
		Tube(0.95f * s, 0, 0.75f, 0.95f * s, 0.88f, -0.25f, 0.06f, 0.06f, 0.55f, 0.36f, 0.20f);
		Tube(0.95f * s, 0, -0.75f, 0.95f * s, 0.88f, 0.25f, 0.06f, 0.06f, 0.55f, 0.36f, 0.20f);
		Box(0.95f * s, 0.42f, 0, 0.08f, 0.08f, 2.2f, 0.55f, 0.36f, 0.20f);
	}
	Cyl(-0.4f, 0.94f, 0, 0.24f, 0.10f, 0.90f, 0.90f, 0.95f);                               // وعاء بلوط وكوبان
	for (int k = 0; k < 5; k++) Ball(-0.4f + 0.10f * cosf(k * 1.3f), 1.09f, 0.10f * sinf(k * 1.3f), 0.07f, 0.66f, 0.42f, 0.16f);
	Cyl(0.4f, 0.94f, 0.25f, 0.08f, 0.20f, 0.95f, 0.55f, 0.25f); Cyl(0.6f, 0.94f, -0.2f, 0.08f, 0.20f, 0.95f, 0.55f, 0.25f);
	glPopMatrix();
}

void SandyFurniture::Gym()                                            // عجلة الركض والأثقال
{
	glPushMatrix(); glTranslatef(-5.6f, 1.75f, -1.8f); glRotatef(65, 0, 1, 0);
		for (int s = -1; s <= 1; s += 2) { glPushMatrix(); glTranslatef(0, 0, 0.45f * s); Torus(1.5f, 0.07f, 28, 6, 0.85f, 0.25f, 0.2f, 0.85f, 0.25f, 0.2f); glPopMatrix(); }
		for (int k = 0; k < 20; k++) { float a = 2 * PI * k / 20; Tube(1.5f * cosf(a), 1.5f * sinf(a), -0.45f, 1.5f * cosf(a), 1.5f * sinf(a), 0.45f, 0.035f, 0.035f, 0.75f, 0.75f, 0.8f); }
		for (int k = 0; k < 3; k++) { glPushMatrix(); glRotatef(k * 60.0f, 0, 0, 1); Box(0, 0, -0.45f, 3.0f, 0.06f, 0.05f, 0.75f, 0.75f, 0.8f); glPopMatrix(); }
		for (int s = -1; s <= 1; s += 2) { Tube(0, 0, -0.55f, 0.9f * s, -1.75f, -0.55f, 0.06f, 0.06f, 0.4f, 0.4f, 0.45f); }
	glPopMatrix();
	for (int k = 0; k < 2; k++)                                                            // قضيبان بأثقال على حامل
	{
		float y = 0.55f + 0.55f * k, x = -5.4f, z = 3.0f;
		Tube(x, y, z - 0.95f, x, y, z + 0.95f, 0.035f, 0.035f, 0.8f, 0.8f, 0.84f);
		for (int s = -1; s <= 1; s += 2) for (int d = 0; d < 2; d++)
		{
			glPushMatrix(); glTranslatef(x, y, z + (0.72f + 0.12f * d) * s);
			Torus(0.16f - 0.03f * d, 0.09f, 16, 6, 0.15f, 0.15f, 0.18f, 0.15f, 0.15f, 0.18f); glPopMatrix();
		}
	}
	for (int s = -1; s <= 1; s += 2) Box(-5.4f, 0.6f, 3.0f + 0.45f * s, 0.12f, 1.2f, 0.12f, 0.4f, 0.4f, 0.45f);
}

void SandyFurniture::Garden()                                         // حوض الطيور والأزهار والشجيرات
{
	Cyl(4.4f, 0, 4.0f, 0.42f, 0.12f, 0.72f, 0.72f, 0.74f);
	Tube(4.4f, 0.1f, 4.0f, 4.4f, 0.9f, 4.0f, 0.16f, 0.12f, 0.72f, 0.72f, 0.74f);
	Tube(4.4f, 0.9f, 4.0f, 4.4f, 1.1f, 4.0f, 0.12f, 0.70f, 0.72f, 0.72f, 0.74f);
	FlatDisc(4.4f, 1.07f, 4.0f, 0.62f, 0.35f, 0.70f, 0.95f);
	const float pal[4][3] = { {1.0f, 0.45f, 0.60f}, {1.0f, 0.85f, 0.25f}, {0.75f, 0.50f, 0.95f}, {1, 1, 1} };
	for (int k = 0; k < 26; k++)
	{
		float a = 2 * PI * (k + 0.5f) / 26 + 0.1f * Rand01(k), r = 7.3f + 0.7f * Rand01(k * 3 + 1), x = r * sinf(a), z = r * cosf(a), h = 0.35f + 0.25f * Rand01(k * 5);
		if (z > 0 && fabsf(x) < 2.2f) continue;                                            // الممر خالٍ
		if (k % 4 == 0) { Ellipsoid(x, 0.3f, z, 0.55f, 0.42f, 0.55f, 0.18f, 0.50f, 0.18f); continue; }
		const float* c = pal[k % 4];
		Tube(x, 0, z, x, h, z, 0.025f, 0.02f, 0.20f, 0.55f, 0.18f);
		for (int p = 0; p < 5; p++) Ball(x + 0.09f * cosf(p * 1.257f), h, z + 0.09f * sinf(p * 1.257f), 0.06f, c[0], c[1], c[2]);
		Ball(x, h + 0.03f, z, 0.05f, 0.95f, 0.70f, 0.15f);
	}
}

void SandyFurniture::Build()
{
	list.Begin();
	Matte();
	UseTex(Tex("grass.bmp")); TexGenOn(0.3f, 0, 0, 0, 0.3f, 0);
	FlatDisc(0, 0.06f, 0, SD_R - 0.15f, 1.0f, 1.0f, 1.0f);            // أرض العشب
	TexGenOff(); NoTex();
	Tree();
	PicnicTable();
	Gym();
	Garden();
	list.End();
}

void SandyFurniture::RegisterColliders(const HomeUnitBase& home, World& world) const
{
	home.RoundWall(world, 0, -2.8f, 1.35f, 0, 4.0f);                  // الجذع
	home.Wall(world, 3.3f, 0, -1.8f, 5.9f, 1.2f, 0.6f);               // طاولة النزهة
	home.Wall(world, -6.7f, 0, -3.3f, -4.5f, 3.2f, -0.3f);            // عجلة الركض
	home.Wall(world, -5.7f, 0, 2.0f, -5.1f, 1.4f, 4.0f);              // الأثقال
	home.Wall(world, 3.8f, 0, 3.4f, 5.0f, 1.2f, 4.6f);                // حوض الطيور
}

// ============================================================
//  القبة
// ============================================================
static bool DomeDoor(int i, int j) { return (i == 0 || i == SD_SL - 1) && j < 3; }        // خلايا الزجاج خلف الممر

void SandyTreedomeUnit::BuildFrame()
{
	const float r = 0.62f, g = 0.66f, b = 0.70f;
	frame.Begin();
	Matte();
	// الحلقة الخرسانية (مقطوعة عند الباب)
	const float ro = SD_R + 0.3f, ri = SD_R - 0.2f, h = 0.6f;
	UseTex(Tex("pavement.bmp"));
	glColor3f(0.92f, 0.92f, 0.95f);
	glBegin(GL_QUADS);
	for (int i = 1; i < SD_SL - 1; i++)
	{
		float a0 = 2 * PI * i / SD_SL, a1 = 2 * PI * (i + 1) / SD_SL, am = (a0 + a1) / 2;
		float s0 = sinf(a0), c0 = cosf(a0), s1 = sinf(a1), c1 = cosf(a1), t0 = a0 * SD_R / 2, t1 = a1 * SD_R / 2;
		glNormal3f(sinf(am), 0, cosf(am));
		glTexCoord2f(t0, 0); glVertex3f(ro * s0, 0, ro * c0); glTexCoord2f(t1, 0); glVertex3f(ro * s1, 0, ro * c1); glTexCoord2f(t1, 0.3f); glVertex3f(ro * s1, h, ro * c1); glTexCoord2f(t0, 0.3f); glVertex3f(ro * s0, h, ro * c0);
		glNormal3f(-sinf(am), 0, -cosf(am));
		glTexCoord2f(t0, 0); glVertex3f(ri * s0, 0, ri * c0); glTexCoord2f(t1, 0); glVertex3f(ri * s1, 0, ri * c1); glTexCoord2f(t1, 0.3f); glVertex3f(ri * s1, h, ri * c1); glTexCoord2f(t0, 0.3f); glVertex3f(ri * s0, h, ri * c0);
		glNormal3f(0, 1, 0);
		glTexCoord2f(t0, 0); glVertex3f(ro * s0, h, ro * c0); glTexCoord2f(t1, 0); glVertex3f(ro * s1, h, ro * c1); glTexCoord2f(t1, 0.25f); glVertex3f(ri * s1, h, ri * c1); glTexCoord2f(t0, 0.25f); glVertex3f(ri * s0, h, ri * c0);
	}
	glEnd();
	NoTex();
	// الأضلاع: 10 خطوط طول (لا ضلع أمام الباب) + حلقتا عرض
	for (int k = 0; k < 10; k++)
	{
		float a = 2 * PI * (k + 0.5f) / 10;
		for (int j = 0; j < SD_ST; j++)
		{
			float p0 = PI * 0.5f * j / SD_ST, p1 = PI * 0.5f * (j + 1) / SD_ST;
			Tube(SD_R * cosf(p0) * sinf(a), SD_R * sinf(p0), SD_R * cosf(p0) * cosf(a), SD_R * cosf(p1) * sinf(a), SD_R * sinf(p1), SD_R * cosf(p1) * cosf(a), 0.07f, 0.07f, r, g, b);
		}
	}
	for (int k = 0; k < 2; k++)
	{
		float p = k == 0 ? 0.55f : 1.02f;
		glPushMatrix(); glTranslatef(0, SD_R * sinf(p), 0); glRotatef(90, 1, 0, 0); Torus(SD_R * cosf(p), 0.07f, 40, 6, r, g, b, r, g, b); glPopMatrix();
	}
	Ball(0, SD_R, 0, 0.3f, r, g, b);
	// ممر الدخول: جداران وسقف وأرضية معدنية وإطاران بخطوط تحذير وعجلة صمام
	const float w = SD_LOCK_HW, H = SD_LOCK_H, z0 = SD_LOCK_Z0, z1 = SD_LOCK_Z1;
	UseTex(Tex("metal.bmp"));
	TBox(-w - 0.3f, 0, z0, -w, H, z1, 1.5f, 0.80f, 0.84f, 0.90f);
	TBox(w, 0, z0, w + 0.3f, H, z1, 1.5f, 0.80f, 0.84f, 0.90f);
	TBox(-w - 0.3f, H, z0, w + 0.3f, H + 0.35f, z1, 1.5f, 0.80f, 0.84f, 0.90f);
	TFloor(-w, z0, w, z1 + 0.6f, 0.07f, true, 1.5f, 0.70f, 0.72f, 0.76f);
	NoTex();
	for (int e = 0; e < 2; e++)
		for (int k = 0; k < 8; k++)
		{
			float z = e == 0 ? z0 - 0.06f : z1 + 0.06f, y = H * k / 8 + H / 16, c = (k % 2) ? 1.0f : 0.12f;
			for (int s = -1; s <= 1; s += 2) Box((w + 0.16f) * s, y, z, 0.36f, H / 8, 0.12f, 0.95f * c, 0.78f * c, 0.15f * c);
		}
	for (int k = 0; k < 8; k++) { float c = (k % 2) ? 0.12f : 1.0f, x = -w - 0.3f + (2 * w + 0.6f) * (k + 0.5f) / 8; Box(x, H + 0.18f, z1 + 0.06f, (2 * w + 0.6f) / 8, 0.36f, 0.12f, 0.95f * c, 0.78f * c, 0.15f * c); }
	glPushMatrix(); glTranslatef(w + 0.42f, 1.6f, 10.2f); glRotatef(90, 0, 1, 0); Torus(0.42f, 0.05f, 20, 6, 0.85f, 0.15f, 0.12f, 0.85f, 0.15f, 0.12f); Box(0, 0, 0, 0.8f, 0.06f, 0.05f, 0.85f, 0.15f, 0.12f); Box(0, 0, 0, 0.06f, 0.8f, 0.05f, 0.85f, 0.15f, 0.12f); glPopMatrix();
	GlowBall(0, H - 0.12f, 10.1f, 0.14f, 1.0f);
	frame.End();
}

void SandyTreedomeUnit::BuildGlass()
{
	glass.Begin();
	glBegin(GL_QUADS);
	for (int j = 0; j < SD_ST; j++)
	{
		float p0 = PI * 0.5f * j / SD_ST, p1 = PI * 0.5f * (j + 1) / SD_ST;
		for (int i = 0; i < SD_SL; i++)
		{
			if (DomeDoor(i, j)) continue;
			float a0 = 2 * PI * i / SD_SL, a1 = 2 * PI * (i + 1) / SD_SL;
			glVertex3f(SD_R * cosf(p0) * sinf(a0), SD_R * sinf(p0), SD_R * cosf(p0) * cosf(a0)); glVertex3f(SD_R * cosf(p0) * sinf(a1), SD_R * sinf(p0), SD_R * cosf(p0) * cosf(a1));
			glVertex3f(SD_R * cosf(p1) * sinf(a1), SD_R * sinf(p1), SD_R * cosf(p1) * cosf(a1)); glVertex3f(SD_R * cosf(p1) * sinf(a0), SD_R * sinf(p1), SD_R * cosf(p1) * cosf(a0));
		}
	}
	glEnd();
	glass.End();
}

SandyTreedomeUnit::SandyTreedomeUnit() : door(SD_LOCK_HW - 0.03f, SD_LOCK_H, SD_LOCK_Z1 - 0.10f) {}

void SandyTreedomeUnit::Build()
{
	door.Build("metal.bmp", 0.85f, 0.88f, 0.92f, true);
	door.SetSounds("fx_door_slide.wav", "fx_door_close.wav");
	BuildFrame();
	BuildGlass();
	furniture.Build();
	sandy.Place(-2.6f, 0.06f, 2.2f, 195.0f);
	sandy.Bake();

	PlaceLight(lamp.light, 0, 6.0f, 2.5f);                                   // ضوء دافئ داخل القبة
	lamp.light.SetColor(0.75f, 0.70f, 0.50f);
	lamp.light.attConst = 1.0f; lamp.light.attLinear = 0.05f; lamp.light.attQuad = 0.008f;
	lamp.Build(LampItem::PENDANT, 1.35f);  lamp.Place(2.1f, 3.95f, -2.42f, 0);             // فانوس معلق بغصن الشجرة
	curtain.Build(1.9f, 2.1f, 0.95f, 0.78f, 0.25f, false, true);  curtain.Place(0, 2.2f, -0.95f, 0);      // ستارة باب بيت الشجرة
	radio.Build(0.62f, 0.62f, 0.70f);  radio.Place(6.4f, 0.06f, 1.9f, -105.0f);
}

void SandyTreedomeUnit::Update(float dt)
{
	UpdateItems(dt);
	door.Update(dt);
	sandy.Update(dt, visitorX, visitorZ);
}

void SandyTreedomeUnit::RegisterColliders(World& world)
{
	RingWall(world, SD_R - 0.3f, SD_R + 0.2f, SD_SL, 0, 8.0f);
	Wall(world, -SD_LOCK_HW - 0.3f, 0, SD_LOCK_Z0, -SD_LOCK_HW, SD_LOCK_H, SD_LOCK_Z1);       // جدارا الممر وسقفه
	Wall(world, SD_LOCK_HW, 0, SD_LOCK_Z0, SD_LOCK_HW + 0.3f, SD_LOCK_H, SD_LOCK_Z1);
	Wall(world, -SD_LOCK_HW - 0.3f, SD_LOCK_H, SD_LOCK_Z0, SD_LOCK_HW + 0.3f, SD_LOCK_H + 0.35f, SD_LOCK_Z1);
	door.Register(*this, world);
	furniture.RegisterColliders(*this, world);
	RegisterItems(world);
	sandy.RegisterCollider(*this, world);
}

void SandyTreedomeUnit::DrawOpaque() const
{
	frame.Call();
	door.Draw();
	furniture.Draw();
	DrawItems();
	sandy.Draw();
}

void SandyTreedomeUnit::DrawTransparent() const
{
	SoftDisc(0, 0.09f, -2.8f, 1.4f, 3.2f, 0.45f);                     // ظل الشجرة
	sandy.DrawTransparent();
	glDisable(GL_LIGHTING);
	glColor4f(0.65f, 0.90f, 1.0f, 0.13f);
	glass.Call();
	glEnable(GL_LIGHTING);
}

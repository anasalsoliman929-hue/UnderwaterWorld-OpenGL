#include "Common.h"
#include "Sections/EastHomes/PuffBuoyUnit.h"
#include "Core/DrawUtils.h"

static const float PB_R = 4.5f, PB_H = 4.6f, PB_T = 0.4f;            // نصف قطر العوّامة وارتفاعها وسماكة الجدار
static const float PB_CEIL = 4.2f, PB_DW = 1.1f, PB_DH = 2.9f;       // السقف ، نصف عرض الباب وارتفاعه
enum { PB_SL = 24 };                                                 // القطعتان 0 و 23 أمام الباب (±15 درجة)

// ============================================================
//  الصف
// ============================================================
static void Cone(float x, float z, float k)                          // قمع برتقالي بشريط أبيض (k = الحجم)
{
	Box(x, 0.03f * k, z, 0.34f * k, 0.05f * k, 0.34f * k, 0.95f, 0.42f, 0.10f);
	Tube(x, 0.05f * k, z, x, 0.55f * k, z, 0.14f * k, 0.03f * k, 0.95f, 0.42f, 0.10f);
	Tube(x, 0.22f * k, z, x, 0.34f * k, z, 0.107f * k, 0.080f * k, 0.97f, 0.97f, 0.97f);
}

void PuffBuoyFurniture::TeacherDesk()                                // مكتب عليه تفاحة وكتب ومجسم قارب
{
	UseTex(Tex("wood_floor.bmp"));
	TBox(-2.7f, 0, -2.0f, -0.9f, 0.95f, -1.3f, 1.2f, 0.78f, 0.58f, 0.45f);
	TBox(-2.8f, 0.95f, -2.1f, -0.8f, 1.03f, -1.2f, 1.2f, 1.0f, 0.82f, 0.65f);
	NoTex();
	Ball(-1.1f, 1.12f, -1.5f, 0.09f, 0.85f, 0.14f, 0.12f);
	Cyl(-1.1f, 1.19f, -1.5f, 0.012f, 0.06f, 0.30f, 0.20f, 0.10f);
	for (int k = 0; k < 3; k++) Box(-2.45f + 0.02f * k, 1.07f + 0.08f * k, -1.65f, 0.42f, 0.07f, 0.30f, k == 0 ? 0.75f : 0.2f, k == 1 ? 0.6f : 0.25f, k == 2 ? 0.75f : 0.25f);
	Ellipsoid(-1.75f, 1.17f, -1.65f, 0.30f, 0.10f, 0.13f, 0.85f, 0.20f, 0.18f);
	Box(-1.75f, 1.26f, -1.65f, 0.34f, 0.04f, 0.18f, 0.95f, 0.95f, 0.95f);
	Tube(-1.75f, 1.26f, -1.65f, -1.75f, 1.55f, -1.65f, 0.012f, 0.012f, 0.3f, 0.2f, 0.1f);
}

void PuffBuoyFurniture::StudentDesk(float x, float z)                // مقعد بطاولة صغيرة مواجه للسبورة
{
	Box(x, 0.80f, z - 0.35f, 0.95f, 0.07f, 0.55f, 0.90f, 0.72f, 0.45f);
	Box(x, 0.45f, z + 0.35f, 0.60f, 0.07f, 0.50f, 0.25f, 0.48f, 0.75f);
	Box(x, 0.85f, z + 0.58f, 0.60f, 0.45f, 0.06f, 0.25f, 0.48f, 0.75f);
	for (int s = -1; s <= 1; s += 2)
	{
		Tube(x + 0.40f * s, 0, z - 0.35f, x + 0.40f * s, 0.78f, z - 0.35f, 0.03f, 0.03f, 0.55f, 0.58f, 0.62f);
		Tube(x + 0.25f * s, 0, z + 0.55f, x + 0.25f * s, 0.85f, z + 0.58f, 0.03f, 0.03f, 0.55f, 0.58f, 0.62f);
		Tube(x + 0.25f * s, 0, z + 0.15f, x + 0.25f * s, 0.45f, z + 0.15f, 0.03f, 0.03f, 0.55f, 0.58f, 0.62f);
	}
	Box(x - 0.12f, 0.845f, z - 0.35f, 0.32f, 0.02f, 0.24f, 0.98f, 0.98f, 0.94f);               // دفتر وقلم
	Tube(x + 0.18f, 0.85f, z - 0.45f, x + 0.24f, 0.85f, z - 0.22f, 0.012f, 0.012f, 0.95f, 0.75f, 0.15f);
}

void PuffBuoyFurniture::Shelf()                                      // رفان: كتب وكؤوس قيادة
{
	UseTex(Tex("wood_floor.bmp"));
	TBox(-3.55f, 0, -0.6f, -3.15f, 2.3f, 1.0f, 1.2f, 0.68f, 0.50f, 0.40f);
	NoTex();
	for (int j = 0; j < 3; j++)
	{
		float y = 0.30f + 0.70f * j;
		Box(-3.10f, y, 0.2f, 0.28f, 0.05f, 1.55f, 0.50f, 0.34f, 0.22f);
		for (int k = 0; k < 7; k++)
		{
			float z = -0.45f + 0.21f * k, h = 0.34f + 0.12f * Rand01(j * 17 + k * 3);
			if (j == 2) { if (k % 2 == 0) { Cyl(-3.08f, y + 0.03f, z, 0.06f, 0.10f, 0.9f, 0.72f, 0.2f); Tube(-3.08f, y + 0.13f, z, -3.08f, y + 0.30f, z, 0.03f, 0.10f, 0.95f, 0.78f, 0.25f); } continue; }
			Box(-3.08f, y + 0.03f + h / 2, z, 0.20f, h, 0.13f, 0.25f + 0.6f * Rand01(j * 7 + k), 0.25f + 0.4f * Rand01(j * 5 + k * 3), 0.30f + 0.5f * Rand01(j + k * 11));
		}
	}
}

void PuffBuoyFurniture::RoadSigns()                                  // إشارة مرور ولافتة توقف وأقماع
{
	const float x = 3.1f, z = -1.5f;
	Cyl(x, 0, z, 0.25f, 0.08f, 0.25f, 0.27f, 0.3f);
	Cyl(x, 0.08f, z, 0.05f, 1.5f, 0.25f, 0.27f, 0.3f);
	glPushMatrix(); glTranslatef(x, 2.0f, z); glRotatef(-40, 0, 1, 0);
	Box(0, 0, 0, 0.38f, 0.95f, 0.26f, 0.92f, 0.75f, 0.15f);
	for (int k = 0; k < 3; k++)
	{
		Material m(1, 1, 1, 1, 0.1f, 10.0f); m.SetEmission(k == 0 ? 0.5f : (k == 1 ? 0.4f : 0.05f), k == 0 ? 0.05f : (k == 1 ? 0.3f : 0.45f), 0.05f); m.Apply();
		Ball(0, 0.28f - 0.28f * k, 0.13f, 0.10f, k == 2 ? 0.15f : 0.95f, k == 0 ? 0.15f : 0.8f, 0.15f);
	}
	Matte();
	glPopMatrix();
	Cyl(3.3f, 0, 0.1f, 0.20f, 0.06f, 0.25f, 0.27f, 0.3f);                                      // لافتة مثمنة حمراء
	Cyl(3.3f, 0.06f, 0.1f, 0.035f, 1.35f, 0.75f, 0.76f, 0.78f);
	glPushMatrix(); glTranslatef(3.3f, 1.65f, 0.1f); glRotatef(-70, 0, 1, 0);
	glColor3f(0.96f, 0.96f, 0.96f); FillDisc(0.36f, 8); glTranslatef(0, 0, 0.01f); glColor3f(0.82f, 0.12f, 0.12f); FillDisc(0.32f, 8);
	Box(0, 0, 0.01f, 0.40f, 0.08f, 0.01f, 0.97f, 0.97f, 0.97f);
	glRotatef(180, 0, 1, 0); glTranslatef(0, 0, 0.03f); glColor3f(0.6f, 0.6f, 0.62f); FillDisc(0.36f, 8);
	glPopMatrix();
	for (int k = 0; k < 3; k++) Cone(2.75f + 0.25f * (k % 2), 1.35f + 0.42f * k, 1.0f);
}

void PuffBuoyFurniture::Build()
{
	list.Begin();
	Matte();
	Box(0, 2.15f, -3.72f, 3.3f, 1.75f, 0.10f, 0.42f, 0.26f, 0.13f);                            // السبورة وإطارها ورف الطباشير
	UseTex(TexClamp("chalkboard.bmp")); glColor3f(1, 1, 1);
	glBegin(GL_QUADS); glNormal3f(0, 0, 1);
	glTexCoord2f(0, 0); glVertex3f(-1.55f, 1.37f, -3.66f); glTexCoord2f(1, 0); glVertex3f(1.55f, 1.37f, -3.66f);
	glTexCoord2f(1, 1); glVertex3f(1.55f, 2.93f, -3.66f);  glTexCoord2f(0, 1); glVertex3f(-1.55f, 2.93f, -3.66f);
	glEnd(); NoTex();
	Box(0, 1.26f, -3.62f, 3.1f, 0.05f, 0.16f, 0.50f, 0.32f, 0.17f);
	Box(-0.6f, 1.31f, -3.60f, 0.16f, 0.04f, 0.04f, 1, 1, 1); Box(0.5f, 1.32f, -3.60f, 0.24f, 0.07f, 0.09f, 0.30f, 0.32f, 0.45f);
	TeacherDesk();
	StudentDesk(-1.2f, 1.1f); StudentDesk(1.35f, 1.1f);
	Shelf();
	RoadSigns();
	list.End();
}

void PuffBuoyFurniture::RegisterColliders(const HomeUnitBase& home, World& world) const
{
	home.Wall(world, -2.8f, 0, -2.1f, -0.8f, 1.6f, -1.2f);                                     // مكتب المعلمة
	home.Wall(world, -1.65f, 0, 0.5f, -0.75f, 1.1f, 1.7f);                                     // مقعدا الطلاب
	home.Wall(world, 0.90f, 0, 0.5f, 1.80f, 1.1f, 1.7f);
	home.Wall(world, -3.6f, 0, -0.6f, -2.95f, 2.4f, 1.0f);                                     // الرف
	home.Wall(world, 2.85f, 0, -1.75f, 3.5f, 2.5f, 0.35f);                                     // الإشارات
}

void DrivingCourse::Build()                                          // محلياً: x من -6 إلى -23 (يسار الباب) و z من 3 إلى -15
{
	list.Begin();
	Matte();
	for (int k = 0; k < 12; k++) { float c = (k % 2) ? 0.95f : 0.10f; Box(-6.4f - 0.4f * k, 0.05f, 0.2f, 0.4f, 0.03f, 0.4f, c, c, c); c = 1.05f - c; Box(-6.4f - 0.4f * k, 0.05f, -0.2f, 0.4f, 0.03f, 0.4f, c, c, c); }     // خط البداية
	for (int s = 0; s < 2; s++)                                       // علمان عند الخط
	{
		float x = s ? -11.4f : -5.8f;
		Cyl(x, 0, 0, 0.05f, 2.8f, 0.85f, 0.86f, 0.88f);
		for (int k = 0; k < 12; k++) { float c = ((k % 4 + k / 4) % 2) ? 0.95f : 0.10f; Box(x - 0.15f - 0.25f * (k % 4), 2.65f - 0.25f * (k / 4), 0, 0.25f, 0.25f, 0.03f, c, c, c); }
	}
	for (int k = 0; k < 6; k++) Cone(-8.5f + ((k % 2) ? 1.3f : -1.3f), -2.6f - 2.3f * k, 1.6f);                      // متعرّج الذهاب
	for (int k = 0; k < 6; k++) Cone(-18.0f + ((k % 2) ? 1.3f : -1.3f), -2.6f - 2.3f * k, 1.6f);                     // والعودة
	for (int k = 0; k < 9; k++) { float a = PI * k / 8; Cone(-13.25f + 8.0f * cosf(a), -14.5f - 2.0f * sinf(a), 1.6f); }
	list.End();
}

void DrivingCourse::RegisterColliders(const HomeUnitBase& home, World& world) const
{
	home.Wall(world, -5.9f, 0, -0.1f, -5.7f, 2.8f, 0.1f); home.Wall(world, -11.5f, 0, -0.1f, -11.3f, 2.8f, 0.1f);     // عمودا العلمين
}

// ============================================================
//  العوّامة
// ============================================================
PuffBuoyUnit::PuffBuoyUnit() : door(PB_DW, PB_DH, PB_R - 0.02f), time(0) {}

void PuffBuoyUnit::Drum(float R, float yTop, bool inside)
{
	const float ys[4] = {0, PB_DH, 3.5f, yTop};
	const float sgn = inside ? -1.0f : 1.0f;
	glBegin(GL_QUADS);
	for (int j = 0; j < 3; j++)
		for (int i = 0; i < PB_SL; i++)
		{
			if (j == 0 && (i == 0 || i == PB_SL - 1)) continue;       // فتحة الباب
			if (!inside) { bool white = (i / 3) % 2 == 1; if (white) glColor3f(0.96f, 0.95f, 0.92f); else glColor3f(0.86f, 0.20f, 0.16f); }     // خطوط عمودية
			float a0 = 2 * PI * i / PB_SL, a1 = 2 * PI * (i + 1) / PB_SL;
			glNormal3f(sgn * sinf(a0), 0, sgn * cosf(a0)); glTexCoord2f(a0 * R / 2, ys[j] / 2);     glVertex3f(R * sinf(a0), ys[j], R * cosf(a0));
			glNormal3f(sgn * sinf(a1), 0, sgn * cosf(a1)); glTexCoord2f(a1 * R / 2, ys[j] / 2);     glVertex3f(R * sinf(a1), ys[j], R * cosf(a1));
			glTexCoord2f(a1 * R / 2, ys[j + 1] / 2); glVertex3f(R * sinf(a1), ys[j + 1], R * cosf(a1));
			glNormal3f(sgn * sinf(a0), 0, sgn * cosf(a0)); glTexCoord2f(a0 * R / 2, ys[j + 1] / 2); glVertex3f(R * sinf(a0), ys[j + 1], R * cosf(a0));
		}
	glEnd();
}

void PuffBuoyUnit::BuildTower()                                      // برج مخروطي بخطوط ومنصة وفانوس
{
	const float y0 = PB_H, y1 = 8.2f, r0 = 3.9f, r1 = 1.25f;
	for (int k = 0; k < 4; k++)                                       // حلقات حمراء وبيضاء
	{
		float t0 = k / 4.0f, t1 = (k + 1) / 4.0f, c = (k % 2) ? 1.0f : 0.0f;
		Tube(0, y0 + (y1 - y0) * t0, 0, 0, y0 + (y1 - y0) * t1, 0, r0 + (r1 - r0) * t0, r0 + (r1 - r0) * t1, 0.86f + 0.10f * c, 0.20f + 0.75f * c, 0.16f + 0.76f * c);
	}
	Cyl(0, y1, 0, 1.55f, 0.16f, 0.28f, 0.30f, 0.35f);
	for (int k = 0; k < 8; k++)                                       // درابزين المنصة
	{
		float a = 2 * PI * k / 8, x = 1.42f * cosf(a), z = 1.42f * sinf(a);
		Tube(x, y1 + 0.16f, z, x, y1 + 0.75f, z, 0.035f, 0.035f, 0.80f, 0.82f, 0.85f);
	}
	glPushMatrix(); glTranslatef(0, y1 + 0.75f, 0); glRotatef(90, 1, 0, 0); Torus(1.42f, 0.045f, 24, 6, 0.80f, 0.82f, 0.85f, 0.80f, 0.82f, 0.85f); glPopMatrix();
	for (int k = 0; k < 4; k++) { float a = PI * (0.25f + 0.5f * k); Tube(0.6f * cosf(a), y1 + 0.1f, 0.6f * sinf(a), 0.6f * cosf(a), y1 + 1.6f, 0.6f * sinf(a), 0.05f, 0.05f, 0.28f, 0.30f, 0.35f); }
	Tube(0, y1 + 1.6f, 0, 0, y1 + 2.3f, 0, 0.85f, 0.05f, 0.86f, 0.20f, 0.16f);                 // قبعة الفانوس وكرة
	glColor3f(0.6f, 0.14f, 0.12f); glPushMatrix(); glTranslatef(0, y1 + 1.6f, 0); glRotatef(90, 1, 0, 0); gluDisk(Quad(), 0, 0.85f, 16, 1); glPopMatrix();
	Ball(0, y1 + 2.35f, 0, 0.13f, 0.95f, 0.80f, 0.25f);
}

void PuffBuoyUnit::BuildBuoy()
{
	buoy.Begin();
	{ Material m(1, 1, 1, 1, 0.30f, 25.0f); m.Apply(); }
	Drum(PB_R, PB_H, false);
	BuildTower();
	glColor3f(0.30f, 0.32f, 0.36f);                                   // سطح الأسطوانة
	glPushMatrix(); glTranslatef(0, PB_H - 0.02f, 0); glRotatef(-90, 1, 0, 0); gluDisk(Quad(), 0, PB_R, 32, 4); glPopMatrix();
	glPushMatrix(); glTranslatef(0, PB_H, 0); glRotatef(90, 1, 0, 0); Torus(PB_R + 0.05f, 0.34f, 32, 10, 0.96f, 0.95f, 0.92f, 0.95f, 0.50f, 0.12f); glPopMatrix();   // طوق الطفو
	for (int k = 1; k < PB_SL - 1; k++)                               // قاعدة داكنة (ما عدا أمام الباب)
	{
		float a0 = 2 * PI * k / PB_SL, a1 = 2 * PI * (k + 1) / PB_SL, R = PB_R + 0.08f;
		Tube(R * sinf(a0), 0.16f, R * cosf(a0), R * sinf(a1), 0.16f, R * cosf(a1), 0.18f, 0.18f, 0.22f, 0.24f, 0.30f);
	}
	for (int s = -1; s <= 1; s += 2)                                  // نافذتان وطوقا نجاة على الواجهة
	{
		glPushMatrix(); glRotatef(38.0f * s, 0, 1, 0); Porthole(0, 2.2f, PB_R + 0.03f, 0.55f); glPopMatrix();
		glPushMatrix(); glRotatef(68.0f * s, 0, 1, 0); glTranslatef(0, 2.2f, PB_R + 0.12f); Torus(0.55f, 0.15f, 16, 8, 0.96f, 0.95f, 0.92f, 0.90f, 0.25f, 0.18f); glPopMatrix();
	}
	for (int s = -1; s <= 1; s += 2) Box((PB_DW + 0.10f) * s, PB_DH / 2, 4.30f, 0.34f, PB_DH, 0.80f, 0.94f, 0.94f, 0.92f);     // إطار الباب
	Box(0, PB_DH + 0.13f, 4.35f, 2 * PB_DW + 0.54f, 0.28f, 0.85f, 0.94f, 0.94f, 0.92f);
	Box(0, 3.90f, 4.92f, 5.0f, 1.15f, 0.14f, 0.16f, 0.24f, 0.45f);                             // لافتة المدرسة
	for (int s = -1; s <= 1; s += 2) Tube(1.9f * s, 3.9f, 3.9f, 1.9f * s, 3.9f, 4.9f, 0.08f, 0.08f, 0.28f, 0.30f, 0.35f);
	SignQuad(TexClamp("sign_puff.tga"), -2.4f, 3.38f, 2.4f, 4.42f, 5.00f);
	UseTex(Tex("wood_floor.bmp"));
	TBox(-1.5f, 0, 4.3f, 1.5f, 0.05f, 6.5f, 1.5f, 0.9f, 0.8f, 0.7f);                           // رصيف صغير أمام الباب
	NoTex();
	buoy.End();
}

void PuffBuoyUnit::BuildRoom()
{
	room.Begin();
	Matte();
	UseTex(Tex("wallpaper.bmp")); glColor3f(0.95f, 0.97f, 1.0f);
	Drum(PB_R - PB_T, PB_CEIL, true);
	UseTex(Tex("wood_floor.bmp")); TexGenOn(0.35f, 0, 0, 0, 0.35f, 0);
	FlatDisc(0, 0.06f, 0, PB_R - 0.05f, 0.95f, 0.85f, 0.75f);
	TexGenOff(); NoTex();
	glColor3f(0.88f, 0.92f, 0.95f);
	glPushMatrix(); glTranslatef(0, PB_CEIL, 0); glRotatef(90, 1, 0, 0); gluDisk(Quad(), 0, PB_R - PB_T, 32, 8); glPopMatrix();
	room.End();
}

void PuffBuoyUnit::Build()
{
	BuildBuoy();
	BuildRoom();
	furniture.Build();
	course.Build();
	door.Build("metal.bmp", 0.35f, 0.62f, 1.0f);
	mrsPuff.Place(0.35f, 0.06f, -2.0f, 180.0f);                       // أمام السبورة تنظر نحو الطلاب والباب
	mrsPuff.Bake();

	PlaceLight(lamp.light, 0, 3.3f, 0);
	lamp.light.SetColor(1.0f, 0.95f, 0.82f);
	lamp.light.attConst = 1.0f; lamp.light.attLinear = 0.09f; lamp.light.attQuad = 0.025f;
	lamp.Build(LampItem::PENDANT, 0.70f);  lamp.Place(0, PB_CEIL - 0.70f, 0, 0);
	curtain.Build(1.7f, 1.8f, 0.25f, 0.50f, 0.88f, true, false);  curtain.Place(-3.75f * sinf(38 * DEG2RAD), 3.2f, 3.75f * cosf(38 * DEG2RAD), 142.0f);      // مقابل نافذة الواجهة
	radio.Build(0.85f, 0.30f, 0.25f);  radio.Place(2.15f, 0.06f, -2.85f, -35.0f);
}

void PuffBuoyUnit::Update(float dt)
{
	UpdateItems(dt);
	time += dt;
	door.Update(dt);
	mrsPuff.Update(dt, visitorX, visitorZ);
}

void PuffBuoyUnit::RegisterColliders(World& world)
{
	RingWall(world, PB_R - PB_T, PB_R, 32, 0, PB_H);
	Wall(world, -1.3f, PB_DH, 3.9f, 1.3f, PB_H, 4.8f);                // فوق الباب
	Wall(world, -3.8f, PB_CEIL, -3.8f, 3.8f, PB_H + 1.0f, 3.8f);      // السقف والبرج (للكاميرا)
	Wall(world, -1.8f, PB_H + 1.0f, -1.8f, 1.8f, 10.6f, 1.8f);
	door.Register(*this, world);
	furniture.RegisterColliders(*this, world);
	RegisterItems(world);
	course.RegisterColliders(*this, world);
	mrsPuff.RegisterCollider(*this, world, 0.65f);
}

void PuffBuoyUnit::DrawOpaque() const
{
	buoy.Call(); room.Call();
	door.Draw();
	furniture.Draw();
	DrawItems();
	course.Draw();
	mrsPuff.Draw();
	GlowBall(0, 9.1f, 0, 0.42f, 0.55f + 0.45f * sinf(time * 2.0f));   // فانوس العوّامة ينبض
}

void PuffBuoyUnit::DrawTransparent() const
{
	SoftDisc(0, 0.055f, 0, PB_R * 0.95f, PB_R + 2.2f, 0.45f);
	mrsPuff.DrawTransparent();
	glDisable(GL_LIGHTING);
	glColor4f(0.55f, 0.85f, 1.0f, 0.35f);                             // زجاج النافذتين
	for (int s = -1; s <= 1; s += 2) { glPushMatrix(); glRotatef(38.0f * s, 0, 1, 0); glTranslatef(0, 2.2f, PB_R + 0.10f); FillDisc(0.53f, 24); glPopMatrix(); }
	glEnable(GL_LIGHTING);
}

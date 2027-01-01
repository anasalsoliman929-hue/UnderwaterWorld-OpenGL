#include "Common.h"
#include "Sections/Restaurants/ChumBucketUnit.h"
#include "Core/DrawUtils.h"

static const float CB_R0 = 4.6f, CB_R1 = 5.7f, CB_H = 7.2f;          // نصف القطر أسفل وأعلى ، والارتفاع
static const float CB_T = 0.3f, CB_CEIL = 4.8f;                      // سماكة الجدار ، سقف المختبر
static const float CB_DW = 1.15f, CB_DH = 3.0f;                      // نصف عرض الباب وارتفاعه
enum { CB_SL = 24 };                                                 // القطعتان 0 و 23 أمام الباب (±15 درجة)

// ============================================================
//  المختبر
// ============================================================
void ChumBucketFurniture::Build()
{
	list.Begin();
	Matte();
	UseTex(Tex("metal.bmp"));
	TBox(0.7f, 0, -2.0f, 3.3f, 1.05f, -1.1f, 1.0f, 0.55f, 0.60f, 0.66f);                    // الكاونتر (يقف عليه شمشون)
	TBox(0.6f, 1.05f, -2.1f, 3.4f, 1.13f, -1.0f, 1.0f, 0.85f, 0.88f, 0.92f);
	TaperBox(-0.2f, 0, -3.55f, 1.5f, 0.50f, -0.2f, 1.0f, -3.65f, 1.5f, 0.40f, 1.0f, 0.42f, 0.46f, 0.55f);     // لوحة التحكم
	TBox(-1.7f, 1.0f, -4.02f, 1.3f, 2.3f, -3.85f, 1.0f, 0.36f, 0.40f, 0.48f);
	NoTex();
	for (int k = 0; k < 14; k++)                                                           // أزرار ومصابيح ملوّنة
	{
		float c = Rand01(k * 3 + 2), x = -1.45f + 0.19f * k;
		Material m(1, 1, 1, 1, 0.1f, 10.0f); m.SetEmission(0.45f * (c > 0.6f), 0.40f * (c <= 0.6f), 0.15f); m.Apply();
		Ball(x, 1.04f, -3.45f - 0.18f * (k % 2), 0.06f, c > 0.6f ? 0.95f : 0.2f, c > 0.6f ? 0.25f : 0.9f, 0.2f);
	}
	Matte();
	glDisable(GL_LIGHTING);                                                                // شاشتا مراقبة
	for (int s = 0; s < 2; s++)
	{
		UseTex(TexClamp("karen.bmp")); glColor3f(0.8f, 0.9f, 0.8f);
		float x0 = -1.5f + 1.45f * s;
		glBegin(GL_QUADS);
		glTexCoord2f(0, 0); glVertex3f(x0, 1.2f, -3.83f); glTexCoord2f(1, 0); glVertex3f(x0 + 1.2f, 1.2f, -3.83f);
		glTexCoord2f(1, 1); glVertex3f(x0 + 1.2f, 2.1f, -3.83f); glTexCoord2f(0, 1); glVertex3f(x0, 2.1f, -3.83f);
		glEnd();
	}
	NoTex(); glEnable(GL_LIGHTING);
	for (int i = 0; i < 2; i++)                                                            // خزانا الاختبار: قاعدة وغطاء وسائل متوهج
	{
		float z = TankZ(i);
		Cyl(-3.2f, 0, z, 0.55f, 0.35f, 0.35f, 0.38f, 0.44f);
		Cyl(-3.2f, 2.3f, z, 0.55f, 0.25f, 0.35f, 0.38f, 0.44f);
		Material m(1, 1, 1, 1, 0.1f, 10.0f); m.SetEmission(i ? 0.45f : 0.10f, i ? 0.12f : 0.45f, 0.15f); m.Apply();
		Cyl(-3.2f, 0.35f, z, 0.38f, 1.5f, i ? 0.9f : 0.3f, i ? 0.35f : 0.9f, i ? 0.45f : 0.35f);
		Matte();
		Tube(-3.2f, 2.5f, z, -3.0f, 4.7f, z - 0.4f, 0.09f, 0.09f, 0.55f, 0.40f, 0.25f);
	}
	Cyl(2.7f, 0, 1.3f, 0.10f, 0.80f, 0.40f, 0.42f, 0.46f);                                  // طاولة زبائن وطبق طعوم
	Cyl(2.7f, 0.80f, 1.3f, 0.75f, 0.07f, 0.62f, 0.66f, 0.72f);
	Cyl(2.7f, 0.87f, 1.3f, 0.28f, 0.05f, 0.92f, 0.92f, 0.95f);
	Ellipsoid(2.7f, 0.96f, 1.3f, 0.22f, 0.12f, 0.20f, 0.72f, 0.38f, 0.42f);
	for (int s = -1; s <= 1; s += 2) { Cyl(2.7f, 0, 1.3f + 1.05f * s, 0.24f, 0.50f, 0.40f, 0.42f, 0.46f); Cyl(2.7f, 0.50f, 1.3f + 1.05f * s, 0.28f, 0.08f, 0.30f, 0.42f, 0.55f); }
	Cyl(2.9f, 1.13f, -1.5f, 0.26f, 0.35f, 0.60f, 0.62f, 0.66f);                             // دلو صغير على الكاونتر
	Ellipsoid(2.9f, 1.48f, -1.5f, 0.24f, 0.10f, 0.24f, 0.72f, 0.38f, 0.42f);
	list.End();
}

void ChumBucketFurniture::DrawGlass() const
{
	glDisable(GL_LIGHTING);
	glColor4f(0.65f, 0.95f, 0.85f, 0.25f);
	for (int i = 0; i < 2; i++) { glPushMatrix(); glTranslatef(-3.2f, 0.35f, TankZ(i)); glRotatef(-90, 1, 0, 0); gluCylinder(Quad(), 0.50f, 0.50f, 1.95f, 20, 1); glPopMatrix(); }
	glEnable(GL_LIGHTING);
}

void ChumBucketFurniture::RegisterColliders(const HomeUnitBase& home, World& world) const
{
	home.Wall(world, 0.6f, 0, -2.1f, 3.4f, 2.0f, -1.0f);              // الكاونتر
	home.Wall(world, -1.8f, 0, -4.1f, 1.4f, 2.4f, -3.0f);             // لوحة التحكم
	home.Wall(world, -3.8f, 0, -0.4f, -2.65f, 2.6f, 2.3f);            // الخزانان
	home.Wall(world, 1.95f, 0, 0.55f, 3.45f, 1.5f, 2.05f);            // الطاولة
}

// ============================================================
//  الدلو
// ============================================================
float ChumBucketUnit::RadiusAt(float y) { return CB_R0 + (CB_R1 - CB_R0) * y / CB_H; }

void ChumBucketUnit::BucketWall(float inset, float yTop, float ts, float r, float g, float b)
{
	const float ys[5] = {0, CB_DH, CB_DH + (yTop - CB_DH) * 0.4f, CB_DH + (yTop - CB_DH) * 0.7f, yTop};
	const float sgn = inset > 0 ? -1.0f : 1.0f, slope = (CB_R1 - CB_R0) / CB_H;
	glColor3f(r, g, b);
	glBegin(GL_QUADS);
	for (int j = 0; j < 4; j++)
		for (int i = 0; i < CB_SL; i++)
		{
			if (j == 0 && (i == 0 || i == CB_SL - 1)) continue;           // فتحة الباب
			float a[2] = {2 * PI * i / CB_SL, 2 * PI * (i + 1) / CB_SL};
			const int ka[4] = {0, 1, 1, 0}, ky[4] = {0, 0, 1, 1};
			for (int v = 0; v < 4; v++)
			{
				float t = a[ka[v]], y = ys[j + ky[v]], R = RadiusAt(y) - inset;
				glNormal3f(sgn * sinf(t), -sgn * slope, sgn * cosf(t));
				glTexCoord2f(t * CB_R0 / ts, y / ts);
				glVertex3f(R * sinf(t), y, R * cosf(t));
			}
		}
	glEnd();
}

void ChumBucketUnit::BuildBucket()
{
	bucket.Begin();
	{ Material m(1, 1, 1, 1, 0.45f, 35.0f); m.Apply(); }
	UseTex(Tex("metal.bmp"));
	BucketWall(0, CB_H, 2.0f, 0.62f, 0.68f, 0.78f);
	NoTex();
	for (int k = 0; k < 3; k++)                                                            // أطواق الدلو والحافة العلوية
	{
		float y = k == 0 ? 3.55f : (k == 1 ? 5.15f : CB_H), w = k == 2 ? 0.20f : 0.09f;
		glPushMatrix(); glTranslatef(0, y, 0); glRotatef(90, 1, 0, 0); Torus(RadiusAt(y) + 0.03f, w, 36, 8, 0.42f, 0.47f, 0.56f, 0.42f, 0.47f, 0.56f); glPopMatrix();
	}
	glColor3f(0.62f, 0.33f, 0.36f);                                                        // سطح الطعوم داخل الدلو
	glPushMatrix(); glTranslatef(0, CB_H - 0.35f, 0); glRotatef(-90, 1, 0, 0); gluDisk(Quad(), 0, RadiusAt(CB_H - 0.35f), 36, 6); glPopMatrix();
	for (int k = 0; k < 14; k++) { float a = 6.28f * Rand01(k * 5 + 1), d = 4.6f * sqrtf(Rand01(k * 5 + 2)); Ellipsoid(d * cosf(a), CB_H - 0.32f, d * sinf(a), 0.8f, 0.30f, 0.7f, 0.70f, 0.38f, 0.40f); }
	// المقبض: نصف حلقة مائلة للخلف بمقبض خشبي
	glPushMatrix();
		glTranslatef(0, CB_H - 0.25f, 0); glRotatef(-48, 1, 0, 0);
		const int N = 20; const float R = CB_R1 + 0.12f;
		for (int k = 0; k < N; k++) { float a0 = PI * k / N, a1 = PI * (k + 1) / N; bool grip = k >= 8 && k < 12; float w = grip ? 0.24f : 0.11f; Tube(R * cosf(a0), R * sinf(a0), 0, R * cosf(a1), R * sinf(a1), 0, w, w, grip ? 0.80f : 0.35f, grip ? 0.18f : 0.38f, grip ? 0.15f : 0.45f); }
	glPopMatrix();
	for (int s = -1; s <= 1; s += 2) Ball((CB_R1 + 0.1f) * s, CB_H - 0.25f, 0, 0.32f, 0.35f, 0.38f, 0.45f);
	// اللافتة
	Box(0, 5.10f, 5.62f, 5.2f, 1.75f, 0.16f, 0.25f, 0.27f, 0.32f);
	for (int s = -1; s <= 1; s += 2) Tube(2.2f * s, 5.1f, 4.6f, 2.2f * s, 5.1f, 5.6f, 0.10f, 0.10f, 0.35f, 0.38f, 0.45f);
	SignQuad(TexClamp("sign_chum.tga"), -2.5f, 4.30f, 2.5f, 5.90f, 5.72f);
	// إطار الباب (يغطي سماكة الجدار) والعتبة
	for (int s = -1; s <= 1; s += 2) Box((CB_DW + 0.12f) * s, CB_DH / 2, 4.55f, 0.28f, CB_DH, 0.95f, 0.35f, 0.38f, 0.45f);
	Box(0, CB_DH + 0.12f, 4.72f, 2 * CB_DW + 0.52f, 0.28f, 1.15f, 0.35f, 0.38f, 0.45f);
	UseTex(Tex("metal.bmp"));
	TBox(-1.6f, 0, 4.4f, 1.6f, 0.05f, 6.6f, 1.5f, 0.6f, 0.62f, 0.66f);
	NoTex();
	bucket.End();
}

void ChumBucketUnit::BuildRoom()
{
	room.Begin();
	Matte();
	UseTex(Tex("metal.bmp"));
	BucketWall(CB_T, CB_CEIL, 1.6f, 0.45f, 0.55f, 0.60f);              // البطانة
	TexGenOn(0.6f, 0, 0, 0, 0.6f, 0);
	FlatDisc(0, 0.06f, 0, RadiusAt(0) - 0.05f, 0.50f, 0.54f, 0.60f);
	glColor3f(0.75f, 0.82f, 0.88f);
	glPushMatrix(); glTranslatef(0, CB_CEIL, 0); glRotatef(90, 1, 0, 0); gluDisk(Quad(), 0, RadiusAt(CB_CEIL) - CB_T, 32, 8); glPopMatrix();
	TexGenOff(); NoTex();
	Cyl(0, 4.25f, 0, 0.04f, 0.55f, 0.2f, 0.2f, 0.22f);
	GlowBall(0, 4.15f, 0, 0.24f, 1.0f);
	room.End();
}

ChumBucketUnit::ChumBucketUnit() : door(CB_DW, CB_DH - 0.02f, 4.95f) {}

void ChumBucketUnit::Build()
{
	door.Build("metal.bmp", 0.60f, 0.66f, 0.74f, true);
	door.SetSounds("fx_door_slide.wav", "fx_door_close.wav");
	BuildBucket();
	BuildRoom();
	furniture.Build();
	plankton.Place(1.6f, 1.13f, -1.45f, 180.0f);                       // على الكاونتر
	plankton.Bake();
	karen.Place(-1.3f, 0.06f, -1.7f, 170.0f);
	karen.Bake();

	PlaceLight(lamp, 0, 3.8f, 0);
	lamp.SetColor(0.75f, 0.95f, 0.85f);
	lamp.attConst = 1.0f; lamp.attLinear = 0.08f; lamp.attQuad = 0.02f;
	lamp.enabled = true;
}

void ChumBucketUnit::Update(float dt)
{
	door.Update(dt);
	plankton.Update(dt, visitorX, visitorZ);
	karen.Update(dt, visitorX, visitorZ);
}

void ChumBucketUnit::RegisterColliders(World& world)
{
	RingWall(world, CB_R0 - CB_T, CB_R1, 40, 0, CB_H);
	for (int s = -1; s <= 1; s += 2) Wall(world, 1.45f * s - 0.30f, 0, 4.0f, 1.45f * s + 0.30f, CB_H, 5.0f);    // جانبا الباب
	Wall(world, -CB_DW, CB_DH, 4.0f, CB_DW, CB_H, 5.2f);               // فوق الباب
	Wall(world, -4.2f, CB_CEIL, -4.2f, 4.2f, CB_H, 4.2f);              // السقف (للكاميرا)
	door.Register(*this, world);
	furniture.RegisterColliders(*this, world);
	karen.RegisterCollider(*this, world);
}

void ChumBucketUnit::DrawOpaque() const
{
	bucket.Call(); room.Call();
	door.Draw();
	furniture.Draw();
	plankton.Draw();
	karen.Draw();
}

void ChumBucketUnit::DrawTransparent() const
{
	SoftDisc(0, 0.055f, 0, CB_R0 * 0.95f, CB_R0 + 2.4f, 0.45f);
	karen.DrawTransparent();
	furniture.DrawGlass();
}

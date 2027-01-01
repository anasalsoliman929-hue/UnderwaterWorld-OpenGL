#include "Common.h"
#include "Sections/Harbor/WaterCraftUnit.h"
#include "World/Lake.h"
#include "Core/DrawUtils.h"

WaterCraftUnit::WaterCraftUnit(float halfWidth, float front, float back, float top)
	: DrivableUnit(halfWidth, front, back, 2.4f, top), time(0), prop(0), homeX(0), homeZ(0), homeYaw(0), wake(0) {}

void WaterCraftUnit::Build()
{
	homeX = x; homeZ = z; homeYaw = yawDeg;
	time = 1.7f * x;                                                  // كل مركبة تتمايل بإيقاعها
	BuildHull();
	StartEngine("loop_sub.wav");
}

void WaterCraftUnit::Settle(float dt) { MoveTo(x, Lake::LEVEL + 0.05f * sinf(time * 1.5f), z, yawDeg); }

void WaterCraftUnit::Update(float dt)
{
	time += dt;
	prop = fmodf(prop + (driven ? 120.0f + 260.0f * fabsf(speed) : 0.0f) * dt, 360.0f);
	wake += (Clamp(fabsf(speed) / 5.0f, 0.0f, 1.0f) - wake) * Clamp(2.0f * dt, 0.0f, 1.0f);
	if (!driven) Settle(dt);
}

void WaterCraftUnit::Leave(float&, float&, float&)
{
	MoveTo(homeX, y, homeZ, homeYaw);
	Stop();
}

void WaterCraftUnit::DrawOpaque() const
{
	glPushMatrix();
	if (!driven) glRotatef(1.8f * sinf(time * 1.1f), 0, 0, 1);        // تمايل خفيف وهي راسية
	hull.Call(); Matte();
	DrawMoving();
	Matte();
	glPopMatrix();
}

void WaterCraftUnit::DrawTransparent() const
{
	DrawGlass();
	if (wake < 0.03f) return;
	glDisable(GL_LIGHTING);                                           // أثر الماء: شريطان من الزبد يتسعان خلفها
	for (int s = -1; s <= 1; s += 2)
	{
		glBegin(GL_QUAD_STRIP);
		for (int i = 0; i <= 10; i++)
		{
			float u = i / 10.0f, px = (0.7f + 2.0f * u) * s, pz = 0.5f + 7.0f * u, w = 0.12f + 0.35f * u + 0.05f * sinf(time * 9.0f - i * 1.7f);
			glColor4f(0.95f, 1.0f, 1.0f, 0.55f * wake * (1.0f - u));
			glVertex3f(px - w, 0.10f, pz); glVertex3f(px + w, 0.10f, pz);
		}
		glEnd();
	}
	glEnable(GL_LIGHTING);
}

void WaterCraftUnit::Propeller(float y, float z, float r) const
{
	glPushMatrix(); glTranslatef(0, y, z); glRotatef(prop, 0, 0, 1);
	for (int k = 0; k < 3; k++) { glRotatef(120, 0, 0, 1); Box(0, r * 0.5f, 0, r * 0.35f, r, 0.05f, 0.80f, 0.62f, 0.28f); }
	Ball(0, 0, 0.03f, r * 0.22f, 0.70f, 0.55f, 0.25f);
	glPopMatrix();
}

// ============================================================
//  الغواصة الصفراء: مقصورة مكشوفة في البرج
// ============================================================
void SubmarineUnit::BuildHull()
{
	const float r = 0.98f, g = 0.80f, b = 0.12f;
	seatY = 1.28f; seatZ = 0.12f;
	hull.Begin();
	{ Material m(1, 1, 1, 1, 0.6f, 45.0f); m.Apply(); }
	Ellipsoid(0, 0.35f, 0, 1.10f, 0.95f, 3.0f, r, g, b);              // البدن
	for (int k = 0; k < 2; k++)                                       // حزامان أحمران على محيط البدن
	{
		float z = k ? 1.35f : -1.35f, q = sqrtf(1.0f - z * z / 9.0f);
		glPushMatrix(); glTranslatef(0, 0.35f, z); glScalef(1.10f * q, 0.95f * q, 1); Torus(1.0f, 0.05f, 32, 6, 0.85f, 0.20f, 0.14f, 0.85f, 0.20f, 0.14f); glPopMatrix();
	}
	glPushMatrix(); glTranslatef(0, 0, 0.05f); glScalef(1, 1, 1.35f);  // البرج: جدار مفتوح من الأعلى وحافة سميكة
	Tube(0, 1.05f, 0, 0, 1.68f, 0, 0.66f, 0.58f, r, g, b);
	Tube(0, 1.05f, 0, 0, 1.68f, 0, 0.60f, 0.53f, 0.25f, 0.27f, 0.32f);
	glPushMatrix(); glTranslatef(0, 1.68f, 0); glRotatef(90, 1, 0, 0); Torus(0.57f, 0.05f, 28, 8, 0.90f, 0.92f, 0.95f, 0.90f, 0.92f, 0.95f); glPopMatrix();
	glPopMatrix();
	Tube(0, 1.0f, 1.05f, 0, 2.55f, 1.05f, 0.055f, 0.055f, 0.45f, 0.47f, 0.52f);      // المنظار
	Tube(0, 2.55f, 1.10f, 0, 2.55f, 0.72f, 0.075f, 0.075f, 0.45f, 0.47f, 0.52f);
	Ellipsoid(0, 2.55f, 0.72f, 0.065f, 0.065f, 0.02f, 0.35f, 0.75f, 0.95f);
	for (int s = -1; s <= 1; s += 2)
	{
		for (int k = 0; k < 3; k++)                                   // نوافذ جانبية
		{
			float z = -1.1f + 1.1f * k, q = sqrtf(1.0f - z * z / 9.0f);
			glPushMatrix(); glTranslatef(1.10f * q * 0.95f * s, 0.62f, z); glRotatef(90.0f * s, 0, 1, 0); glRotatef(-18, 1, 0, 0);
			Porthole(0, 0, 0, 0.20f);
			{ Material m(1, 1, 1, 1, 0.8f, 60.0f); m.SetEmission(0.15f, 0.32f, 0.42f); m.Apply(); }
			glTranslatef(0, 0, 0.02f); glColor3f(0.5f, 0.85f, 1.0f); FillDisc(0.18f, 18);
			glPopMatrix();
			{ Material m(1, 1, 1, 1, 0.6f, 45.0f); m.Apply(); }
		}
		TaperBox(0.75f * s, 0.30f, 2.45f, 0.65f, 0.28f, 0.75f * s, 0.38f, 2.50f, 0.60f, 0.20f, 1.0f, 0.85f, 0.20f, 0.14f);      // الزعنفتان
		{ Material m(1, 1, 1, 1, 0.3f, 20.0f); m.SetEmission(0.6f, 0.55f, 0.35f); m.Apply(); }
		Ellipsoid(0.42f * s, 0.55f, -2.62f, 0.15f, 0.15f, 0.10f, 1.0f, 0.95f, 0.7f);  // مصباحان في المقدمة
		{ Material m(1, 1, 1, 1, 0.6f, 45.0f); m.Apply(); }
	}
	TaperBox(0, 0.75f, 2.45f, 0.05f, 0.40f, 0, 1.75f, 2.65f, 0.04f, 0.22f, 1.0f, 0.85f, 0.20f, 0.14f);      // الذيل
	Tube(0, 0.35f, 2.8f, 0, 0.35f, 3.05f, 0.14f, 0.08f, 0.45f, 0.47f, 0.52f);
	Box(0, 1.10f, 0.42f, 0.70f, 0.24f, 0.30f, 0.30f, 0.18f, 0.12f);    // المقعد
	Tube(0, 1.30f, -0.62f, 0, seatY + 0.36f, seatZ - 0.55f, 0.03f, 0.03f, 0.3f, 0.3f, 0.33f);
	hull.End();
}
void SubmarineUnit::DrawMoving() const { SteeringWheel(-20); Propeller(0.35f, 3.08f, 0.50f); }
void SubmarineUnit::DrawGlass() const                                 // زجاج أمامي منحنٍ
{
	glDisable(GL_LIGHTING);
	glColor4f(0.65f, 0.92f, 1.0f, 0.22f);
	glBegin(GL_QUAD_STRIP);
	for (int i = 0; i <= 10; i++) { float a = PI * (0.15f + 0.70f * i / 10.0f), px = 0.57f * cosf(a), pz = 0.05f - 0.77f * sinf(a); glVertex3f(px, 1.70f, pz); glVertex3f(px * 0.92f, 2.02f, pz * 0.90f); }
	glEnd();
	glEnable(GL_LIGHTING);
}

// ============================================================
//  قارب القاطرة: بدن أحمر وغرفة قيادة ومدخنة وإطارات مطاطية
// ============================================================
void TugboatUnit::BuildHull()
{
	const float r = 0.80f, g = 0.15f, b = 0.11f;
	seatY = 1.12f; seatZ = 0.10f;
	hull.Begin();
	{ Material m(1, 1, 1, 1, 0.35f, 25.0f); m.Apply(); }
	TaperBox(0, -0.45f, 0.25f, 0.70f, 1.80f, 0, 0.62f, 0.25f, 1.08f, 2.10f, 2.0f, r, g, b);                 // البدن
	const float bw[4][3] = {{0.70f, -0.45f, -1.55f}, {1.08f, 0.62f, -1.85f}, {0, -0.35f, -2.35f}, {0, 0.95f, -2.95f}};      // المقدمة: مثلثات نحو نقطة
	glColor3f(r, g, b);
	glBegin(GL_TRIANGLES);
	for (int s = -1; s <= 1; s += 2)
	{
		glNormal3f(0.8f * s, -0.25f, -0.55f);
		glVertex3f(bw[0][0] * s, bw[0][1], bw[0][2]); glVertex3f(bw[1][0] * s, bw[1][1], bw[1][2]); glVertex3fv(bw[3]);
		glVertex3f(bw[0][0] * s, bw[0][1], bw[0][2]); glVertex3fv(bw[3]); glVertex3fv(bw[2]);
	}
	glNormal3f(0, 1, 0.1f); glColor3f(0.94f, 0.93f, 0.88f);           // سطح المقدمة
	glVertex3f(-1.08f, 0.62f, -1.85f); glVertex3f(1.08f, 0.62f, -1.85f); glVertex3fv(bw[3]);
	glEnd();
	UseTex(Tex("wood_floor.bmp")); TBox(-1.05f, 0.58f, -1.85f, 1.05f, 0.64f, 2.32f, 1.5f, 0.95f, 0.85f, 0.75f); NoTex();      // سطح خشبي
	for (int s = -1; s <= 1; s += 2)
	{
		Tube(1.10f * s, 0.92f, -1.85f, 1.10f * s, 0.92f, 2.35f, 0.05f, 0.05f, 0.95f, 0.95f, 0.95f);          // الدرابزين
		Tube(1.10f * s, 0.92f, -1.85f, 0, 1.12f, -2.95f, 0.05f, 0.05f, 0.95f, 0.95f, 0.95f);
		for (int k = 0; k < 5; k++) Tube(1.09f * s, 0.60f, -1.8f + 1.03f * k, 1.10f * s, 0.92f, -1.8f + 1.03f * k, 0.03f, 0.03f, 0.95f, 0.95f, 0.95f);
		for (int k = 0; k < 3; k++) { glPushMatrix(); glTranslatef(1.06f * s, 0.25f, -1.2f + 1.3f * k); glRotatef(90, 0, 1, 0); Torus(0.24f, 0.09f, 16, 8, 0.10f, 0.10f, 0.11f, 0.13f, 0.13f, 0.14f); glPopMatrix(); }      // إطارات تحمي الجانب
	}
	const float cw = 0.78f, z0 = -0.80f, z1 = 0.75f, top = 2.42f;      // غرفة القيادة: نصف جدار وأربعة أعمدة وسقف
	BoxMM(-cw, 0.62f, z0, cw, 1.36f, z0 + 0.07f, 0.95f, 0.95f, 0.93f);
	for (int s = -1; s <= 1; s += 2)
	{
		BoxMM(s < 0 ? -cw : cw - 0.07f, 0.62f, z0, s < 0 ? -cw + 0.07f : cw, 1.30f, z1, 0.95f, 0.95f, 0.93f);
		for (int e = 0; e < 2; e++) Box((cw - 0.035f) * s, (1.3f + top) / 2, e ? z1 - 0.035f : z0 + 0.035f, 0.07f, top - 1.3f, 0.07f, 0.95f, 0.95f, 0.93f);
		glPushMatrix(); glTranslatef((cw + 0.03f) * s, 1.0f, 0.1f); glRotatef(90, 0, 1, 0); Torus(0.22f, 0.07f, 16, 8, 1, 1, 1, 0.9f, 0.15f, 0.1f); glPopMatrix();      // طوقا نجاة
	}
	BoxMM(-cw - 0.14f, top, z0 - 0.22f, cw + 0.14f, top + 0.10f, z1 + 0.14f, r, g, b);
	Box(0, 0.88f, 0.42f, 0.70f, 0.46f, 0.36f, 0.35f, 0.22f, 0.14f);    // المقعد
	Tube(0, 0.95f, -0.72f, 0, seatY + 0.36f, seatZ - 0.55f, 0.03f, 0.03f, 0.3f, 0.3f, 0.33f);
	Tube(0, 0.62f, 1.40f, 0, 2.05f, 1.40f, 0.27f, 0.23f, 0.12f, 0.12f, 0.14f);        // المدخنة
	Tube(0, 1.60f, 1.40f, 0, 1.82f, 1.40f, 0.262f, 0.252f, 0.95f, 0.78f, 0.15f);
	Cyl(0, 0.64f, 2.05f, 0.16f, 0.30f, 0.25f, 0.25f, 0.28f);           // مربط الحبل وحبل ملفوف
	glPushMatrix(); glTranslatef(0.55f, 0.70f, 2.0f); glRotatef(90, 1, 0, 0); Torus(0.18f, 0.05f, 16, 6, 0.80f, 0.68f, 0.45f, 0.72f, 0.60f, 0.38f); glPopMatrix();
	{ Material m(1, 1, 1, 1, 0.3f, 20.0f); m.SetEmission(0.6f, 0.55f, 0.35f); m.Apply(); }
	Ellipsoid(0, top + 0.22f, z0 - 0.05f, 0.14f, 0.14f, 0.12f, 1.0f, 0.95f, 0.7f);    // كشاف
	hull.End();
}
void TugboatUnit::DrawMoving() const
{
	SteeringWheel(-20);
	Propeller(-0.20f, 2.48f, 0.34f);
	if (!driven) return;
	for (int k = 0; k < 5; k++)                                        // فقاعات من المدخنة
	{
		float u = fmodf(time * 0.6f + k * 0.2f, 1.0f);
		Ball(0.12f * sinf(time * 2.0f + k * 2.0f), 2.1f + 1.4f * u, 1.40f + 0.5f * u, 0.08f + 0.12f * u, 0.85f, 0.95f, 1.0f);
	}
}
void TugboatUnit::DrawGlass() const
{
	glDisable(GL_LIGHTING);
	glColor4f(0.60f, 0.90f, 1.0f, 0.20f);
	glBegin(GL_QUADS); glVertex3f(-0.72f, 1.36f, -0.77f); glVertex3f(0.72f, 1.36f, -0.77f); glVertex3f(0.72f, 2.42f, -0.77f); glVertex3f(-0.72f, 2.42f, -0.77f); glEnd();
	glEnable(GL_LIGHTING);
}

// ============================================================
//  الطوف: جذوع مربوطة بحبال ، صندوق للجلوس ، وشراع خلفه
// ============================================================
void RaftUnit::BuildHull()
{
	seatY = 0.98f; seatZ = 0.10f;
	hull.Begin();
	Matte();
	UseTex(Tex("bark.bmp")); TexGenOn(0.6f, 0, 0, 0, 0, 0.35f);
	for (int k = 0; k < 6; k++)                                       // الجذوع بأطوال مختلفة
	{
		float px = -0.85f + 0.34f * k, l = 1.72f + 0.12f * Rand01(k * 5 + 1);
		Tube(px, 0.14f, -l, px, 0.14f, l, 0.175f, 0.165f, 1.0f, 0.82f, 0.62f);
	}
	TexGenOff(); NoTex();
	for (int k = 0; k < 6; k++) for (int e = -1; e <= 1; e += 2)      // مقاطع الجذوع
	{
		float px = -0.85f + 0.34f * k, l = 1.72f + 0.12f * Rand01(k * 5 + 1);
		glPushMatrix(); glTranslatef(px, 0.14f, l * e); if (e < 0) glRotatef(180, 0, 1, 0); glColor3f(0.88f, 0.70f, 0.46f); FillDisc(0.17f, 14); glPopMatrix();
	}
	for (int e = -1; e <= 1; e += 2)                                  // عارضتان وحبال
	{
		Tube(-1.02f, 0.36f, 1.15f * e, 1.02f, 0.36f, 1.15f * e, 0.07f, 0.07f, 0.55f, 0.38f, 0.22f);
		for (int k = 0; k < 6; k++) { glPushMatrix(); glTranslatef(-0.85f + 0.34f * k, 0.25f, 1.15f * e); glRotatef(90, 0, 1, 0); Torus(0.17f, 0.022f, 12, 5, 0.86f, 0.76f, 0.52f, 0.78f, 0.67f, 0.43f); glPopMatrix(); }
	}
	UseTex(Tex("wood_wall.bmp")); TBox(-0.36f, 0.30f, 0.0f, 0.36f, 0.84f, 0.62f, 1.0f, 1.0f, 0.82f, 0.62f); NoTex();      // صندوق الجلوس
	Tube(0, 0.30f, -0.50f, 0, seatY + 0.36f, seatZ - 0.56f, 0.04f, 0.03f, 0.50f, 0.34f, 0.20f);                            // عمود المقود
	Tube(0, 0.25f, 0.95f, 0, 3.6f, 0.95f, 0.07f, 0.045f, 0.52f, 0.36f, 0.20f);                                             // الصاري والعارضة
	Tube(-0.95f, 1.35f, 0.95f, 0.95f, 1.35f, 0.95f, 0.035f, 0.035f, 0.52f, 0.36f, 0.20f);
	Tube(-0.75f, 3.2f, 0.95f, 0.75f, 3.2f, 0.95f, 0.035f, 0.035f, 0.52f, 0.36f, 0.20f);
	Cyl(-0.70f, 0.30f, 1.35f, 0.22f, 0.48f, 0.50f, 0.32f, 0.16f);     // برميل وفانوس
	Cyl(-0.70f, 0.42f, 1.35f, 0.23f, 0.05f, 0.20f, 0.18f, 0.16f);
	Tube(0.80f, 0.30f, -1.40f, 0.80f, 1.0f, -1.40f, 0.03f, 0.03f, 0.50f, 0.34f, 0.20f);
	GlowBall(0.80f, 1.08f, -1.40f, 0.11f, 0.9f);
	Box(0, 0.42f, 1.72f, 0.26f, 0.40f, 0.22f, 0.25f, 0.28f, 0.34f);   // محرك صغير
	hull.End();
}
void RaftUnit::DrawMoving() const
{
	SteeringWheel(-15);
	Propeller(-0.12f, 1.92f, 0.22f);
	float belly = 0.22f + 0.05f * sinf(time * 1.6f) + 0.02f * fabsf(speed);      // الشراع ينتفخ
	Matte();
	for (int k = 0; k < 4; k++)                                       // شرائط ملونة
	{
		glBegin(GL_QUAD_STRIP);
		if (k % 2) glColor3f(0.88f, 0.30f, 0.22f); else glColor3f(0.97f, 0.94f, 0.84f);
		for (int i = 0; i <= 8; i++)
		{
			float v = i / 8.0f, half = 0.90f - 0.18f * v, py = 1.38f + 1.79f * v, bulge = belly * sinf(PI * v);
			for (int e = 0; e < 2; e++) { float u = (k + e) / 4.0f * 2.0f - 1.0f; glNormal3f(-u * 0.4f, 0.3f * cosf(PI * v), -1); glVertex3f(u * half, py, 0.93f - bulge * (1.0f - 0.6f * u * u)); }
		}
		glEnd();
	}
	glBegin(GL_TRIANGLES); glNormal3f(1, 0, 0); glColor3f(0.98f, 0.80f, 0.15f);
	glVertex3f(0, 3.62f, 0.95f); glVertex3f(0, 3.30f, 0.95f); glVertex3f(0.12f * sinf(time * 5.0f), 3.45f, 1.55f); glEnd();
}

#include "Common.h"
#include "Characters/Resident.h"
#include "Core/DrawUtils.h"

void Resident::Init(World& world, float ground)
{
	y = ground;
	body.Begin(); Matte(); DrawBody(); Matte(); body.End();
	float rad = Radius();
	world.AddBox(x - rad, y, z - rad, x + rad, y + 2.0f, z + rad);
}

void Resident::Update(float dt, float vx, float vz)
{
	time += dt;
	float dx = vx - x, dz = vz - z, want = homeYaw;
	if (dx * dx + dz * dz < 5.0f * 5.0f) want = atan2f(-dx, -dz) * RAD2DEG;      // الوجه نحو -z ، فهذه زاوية النظر إلى الزائر
	float d = fmodf(want - yawDeg + 180.0f + 7200.0f, 360.0f) - 180.0f;
	yawDeg += Clamp(d, -140.0f * dt, 140.0f * dt);
}

void Resident::Render() const
{
	glPushMatrix();
	glTranslatef(x, y + Hover(), z); glRotatef(yawDeg, 0, 1, 0);
	body.Call();
	DrawMoving();
	glPopMatrix();
	Matte();
}
void Resident::RenderShadow() const { SoftDisc(x, y + 0.05f, z, 0.2f, Radius() + 0.45f, 0.42f); }

void Resident::EyeBall(float cx, float cy, float cz, float rad)
{
	Ball(cx, cy, cz, rad, 0.98f, 0.98f, 0.95f);
	Ellipsoid(cx, cy, cz - rad * 0.78f, rad * 0.50f, rad * 0.55f, rad * 0.35f, 0.10f, 0.10f, 0.14f);
	Ball(cx + rad * 0.15f, cy + rad * 0.22f, cz - rad * 1.08f, rad * 0.13f, 1, 1, 1);
}

// ============================================================
//  السمكة
// ============================================================
void FishResident::DrawBody() const
{
	Ellipsoid(0, 0.75f, 0.05f, 0.36f, 0.58f, 0.46f, r, g, b);                                   // الجسم والبطن الفاتح
	Ellipsoid(0, 0.62f, -0.10f, 0.28f, 0.42f, 0.36f, MinF(r + 0.25f, 1), MinF(g + 0.25f, 1), MinF(b + 0.2f, 1));
	Ellipsoid(0, 0.50f, 0.04f, 0.375f, 0.30f, 0.475f, 0.18f, 0.30f, 0.52f);                      // سترة زرقاء وأزرار
	for (int k = 0; k < 3; k++) Ball(0, 0.64f - 0.13f * k, -0.43f + 0.02f * k * k, 0.03f, 0.95f, 0.80f, 0.25f);
	for (int s = -1; s <= 1; s += 2)
	{
		EyeBall(0.17f * s, 1.02f, -0.29f, 0.12f);
		for (int k = 0; k < 3; k++) Ellipsoid(0.335f * s, 0.90f - 0.06f * k, 0.02f + 0.07f * k, 0.03f, 0.05f, 0.02f, r * 0.7f, g * 0.7f, b * 0.7f);     // الخياشيم
	}
	glPushMatrix(); glTranslatef(0, 0.83f, -0.42f); Torus(0.075f, 0.030f, 16, 8, 0.90f, 0.42f, 0.38f, 0.90f, 0.42f, 0.38f); glPopMatrix();     // الفم
	Cyl(0, 1.24f, 0.05f, 0.40f, 0.03f, 0.92f, 0.80f, 0.48f);                                    // قبعة القش
	Tube(0, 1.26f, 0.05f, 0, 1.44f, 0.05f, 0.24f, 0.20f, 0.92f, 0.80f, 0.48f);
	Tube(0, 1.27f, 0.05f, 0, 1.32f, 0.05f, 0.246f, 0.236f, 0.85f, 0.25f, 0.20f);
	Ellipsoid(0, 1.44f, 0.05f, 0.20f, 0.04f, 0.20f, 0.92f, 0.80f, 0.48f);
}
void FishResident::DrawMoving() const
{
	float wag = 24.0f * sinf(time * 4.0f), flap = 18.0f * sinf(time * 3.0f);
	glPushMatrix(); glTranslatef(0, 0.68f, 0.45f); glRotatef(wag, 0, 1, 0);                      // الذيل
	for (int s = -1; s <= 1; s += 2) { glPushMatrix(); glRotatef(38.0f * s, 1, 0, 0); Ellipsoid(0, 0, 0.26f, 0.035f, 0.13f, 0.30f, r * 0.85f, g * 0.85f, b * 0.85f); glPopMatrix(); }
	glPopMatrix();
	for (int s = -1; s <= 1; s += 2)                                                              // الزعنفتان الجانبيتان
	{
		glPushMatrix(); glTranslatef(0.34f * s, 0.62f, -0.02f); glRotatef((38.0f + flap) * s, 0, 0, 1);
		Ellipsoid(0, -0.18f, 0, 0.045f, 0.22f, 0.11f, r * 0.85f, g * 0.85f, b * 0.85f);
		glPopMatrix();
	}
}

// ============================================================
//  حصان البحر
// ============================================================
void SeahorseResident::DrawBody() const
{
	const float lr = MinF(r + 0.28f, 1), lg = MinF(g + 0.28f, 1), lb = MinF(b + 0.28f, 1);
	static const float py[7] = {1.28f, 1.12f, 0.94f, 0.76f, 0.60f, 0.46f, 0.34f}, pz[7] = {0.05f, 0.06f, 0.02f, 0.02f, 0.06f, 0.12f, 0.17f}, pr[7] = {0.14f, 0.19f, 0.23f, 0.22f, 0.17f, 0.13f, 0.10f};
	for (int k = 0; k < 7; k++)                                                                   // جذع بحلقات
	{
		Ellipsoid(0, py[k], pz[k], pr[k], 0.115f, pr[k] * 1.05f, r, g, b);
		Ellipsoid(0, py[k], pz[k] - pr[k] * 0.45f, pr[k] * 0.72f, 0.085f, pr[k] * 0.72f, lr, lg, lb);
	}
	for (int k = 0; k < 16; k++)                                                                  // الذيل: لفّة حلزونية للأمام
	{
		float a = -0.5f + k * 0.42f, rad = 0.20f - 0.010f * k;
		Ellipsoid(0, 0.18f - rad * sinf(a) * 0.9f, 0.02f + rad * cosf(a), 0.085f - 0.004f * k, 0.075f - 0.003f * k, 0.085f - 0.004f * k, r * (0.95f - 0.02f * k), g * (0.95f - 0.02f * k), b * (0.95f - 0.02f * k));
	}
	Ellipsoid(0, 1.48f, -0.04f, 0.17f, 0.18f, 0.22f, r, g, b);                                   // الرأس والخطم
	Tube(0, 1.45f, -0.20f, 0, 1.38f, -0.50f, 0.080f, 0.050f, r, g, b);
	Ellipsoid(0, 1.375f, -0.51f, 0.070f, 0.070f, 0.035f, lr, lg, lb);
	for (int s = -1; s <= 1; s += 2) EyeBall(0.13f * s, 1.54f, -0.15f, 0.075f);
	for (int k = 0; k < 5; k++) { float a = -0.7f + 0.35f * k; Tube(0, 1.60f, 0.02f, 0.02f * (k - 2), 1.62f + 0.22f * cosf(a), 0.02f + 0.24f * sinf(a), 0.045f, 0.008f, lr, lg, lb); }     // تاج شوكي
	for (int k = 0; k < 6; k++) Tube(0, 1.38f - 0.15f * k, 0.19f + 0.03f * (k % 3), 0, 1.42f - 0.15f * k, 0.32f + 0.02f * (k % 3), 0.035f, 0.006f, lr, lg, lb);                       // أشواك الظهر
	glPushMatrix(); glTranslatef(0, 1.26f, 0.04f); glRotatef(90, 1, 0, 0); Torus(0.155f, 0.050f, 20, 8, 0.90f, 0.25f, 0.25f, 0.97f, 0.95f, 0.90f); glPopMatrix();      // وشاح مخطط
	Box(0.09f, 1.08f, -0.23f, 0.09f, 0.32f, 0.035f, 0.90f, 0.25f, 0.25f);
	Box(0.09f, 0.95f, -0.23f, 0.092f, 0.06f, 0.037f, 0.97f, 0.95f, 0.90f);
}
void SeahorseResident::DrawMoving() const                                                         // زعنفة الظهر ترفرف بسرعة ، وزعنفتا الرقبة
{
	const float lr = MinF(r + 0.28f, 1), lg = MinF(g + 0.28f, 1), lb = MinF(b + 0.28f, 1);
	glColor3f(lr, lg, lb);
	glBegin(GL_QUAD_STRIP);
	for (int i = 0; i <= 8; i++)
	{
		float u = i / 8.0f, wv = 0.07f * sinf(time * 14.0f + u * 6.0f), py = 0.98f - 0.36f * u;
		glNormal3f(1, 0, 0);
		glVertex3f(0, py, 0.20f); glVertex3f(wv, py + 0.03f, 0.24f + 0.22f * sinf(PI * (0.1f + 0.8f * u)));
	}
	glEnd();
	for (int s = -1; s <= 1; s += 2)
	{
		glPushMatrix(); glTranslatef(0.15f * s, 1.32f, 0.02f); glRotatef((30.0f + 22.0f * sinf(time * 9.0f)) * s, 0, 1, 0);
		Ellipsoid(0.09f * s, 0, 0.02f, 0.10f, 0.07f, 0.018f, lr, lg, lb);
		glPopMatrix();
	}
}

// ============================================================
//  الحلزون
// ============================================================
void SnailResident::DrawBody() const
{
	const float sr = 0.95f, sg = 0.86f, sb = 0.62f;                                               // الجسم الطري
	Ellipsoid(0, 0.12f, 0.10f, 0.34f, 0.13f, 0.88f, sr, sg, sb);                                 // القدم والذيل
	Tube(0, 0.12f, 0.80f, 0, 0.06f, 1.20f, 0.13f, 0.02f, sr, sg, sb);
	Tube(0, 0.15f, -0.45f, 0, 0.62f, -0.70f, 0.22f, 0.17f, sr, sg, sb);                          // العنق والرأس
	Ellipsoid(0, 0.74f, -0.74f, 0.24f, 0.20f, 0.24f, sr, sg, sb);
	Ellipsoid(0, 0.67f, -0.955f, 0.10f, 0.025f, 0.03f, 0.70f, 0.30f, 0.28f);                      // ابتسامة وخدّان
	for (int s = -1; s <= 1; s += 2) Ellipsoid(0.15f * s, 0.70f, -0.92f, 0.05f, 0.035f, 0.025f, 0.98f, 0.62f, 0.55f);
	for (int k = 0; k < 34; k++)                                                                  // الصدفة: كرات تكبر على لولب
	{
		float u = k / 33.0f, a = 5.2f * PI * u, rad = 0.50f * u, sz = 0.07f + 0.20f * u, c = (k % 6 < 3) ? 1.0f : 0.72f;
		for (int s = -1; s <= 1; s += 2) Ellipsoid(0.06f * s * (1.6f - u), 0.72f + rad * sinf(a + 0.6f), 0.22f + rad * cosf(a + 0.6f), sz * 0.95f, sz, sz, r * c, g * c, b * c);
	}
	Ellipsoid(0, 0.72f, 0.22f, 0.26f, 0.60f, 0.60f, r * 0.85f, g * 0.85f, b * 0.85f);
	Ball(0.30f, 0.74f, 0.22f, 0.08f, 0.98f, 0.90f, 0.55f); Ball(-0.30f, 0.74f, 0.22f, 0.08f, 0.98f, 0.90f, 0.55f);
	Tube(0, 0.52f, -0.62f, 0, 0.57f, -0.64f, 0.215f, 0.205f, 0.25f, 0.55f, 0.80f);                // ربطة عنق فراشة
	for (int s = -1; s <= 1; s += 2) Ellipsoid(0.08f * s, 0.52f, -0.87f, 0.08f, 0.055f, 0.03f, 0.25f, 0.55f, 0.80f);
}
void SnailResident::DrawMoving() const                                                            // ساقا العينين تتمايلان ، ونظارة بينهما
{
	const float sr = 0.95f, sg = 0.86f, sb = 0.62f;
	float ex[2], ey[2], ez[2];
	for (int s = 0; s < 2; s++)
	{
		float sd = s ? 1.0f : -1.0f;
		ex[s] = 0.16f * sd + 0.03f * sinf(time * 1.4f + s); ey[s] = 1.26f + 0.03f * sinf(time * 2.1f + s * 1.5f); ez[s] = -0.84f + 0.03f * cosf(time * 1.1f);
		Tube(0.10f * sd, 0.86f, -0.74f, ex[s], ey[s], ez[s] + 0.03f, 0.045f, 0.032f, sr, sg, sb);
		EyeBall(ex[s], ey[s], ez[s], 0.095f);
		glPushMatrix(); glTranslatef(ex[s], ey[s], ez[s] - 0.075f); Torus(0.105f, 0.016f, 18, 6, 0.15f, 0.15f, 0.18f, 0.15f, 0.15f, 0.18f); glPopMatrix();
	}
	Tube(ex[0] + 0.10f, ey[0], ez[0] - 0.08f, ex[1] - 0.10f, ey[1], ez[1] - 0.08f, 0.014f, 0.014f, 0.15f, 0.15f, 0.18f);
}

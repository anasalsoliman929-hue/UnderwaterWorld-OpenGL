#include "Common.h"
#include "Sections/Restaurants/BoatCarUnit.h"
#include "Core/DrawUtils.h"

void BoatCarUnit::Tri(const float* a, const float* b, const float* c)        // مثلث بـ Normal محسوب
{
	float ux = b[0] - a[0], uy = b[1] - a[1], uz = b[2] - a[2], vx = c[0] - a[0], vy = c[1] - a[1], vz = c[2] - a[2];
	glNormal3f(uy * vz - uz * vy, uz * vx - ux * vz, ux * vy - uy * vx);
	glVertex3fv(a); glVertex3fv(b); glVertex3fv(c);
}

void BoatCarUnit::BuildHull(float r, float g, float b)
{
	const float w = 0.96f;                                            // الأبيض
	hull.Begin();
	{ Material m(1, 1, 1, 1, 0.5f, 40.0f); m.Apply(); }
	TaperBox(0, 0.30f, 0.05f, 0.60f, 1.45f, 0, 0.50f, 0.05f, 0.70f, 1.52f, 2.0f, r * 0.7f, g * 0.7f, b * 0.7f);       // القاع
	for (int s = -1; s <= 1; s += 2)
	{
		TaperBox(0.70f * s, 0.45f, 0.05f, 0.05f, 1.52f, 0.92f * s, 0.98f, 0.05f, 0.05f, 1.55f, 2.0f, r, g, b);         // الجانبان
		Tube(0.93f * s, 1.0f, -1.50f, 0.93f * s, 1.0f, 1.62f, 0.05f, 0.05f, w, w, w);                                  // حافة بيضاء
	}
	TaperBox(0, 0.45f, 1.50f, 0.70f, 0.06f, 0, 0.98f, 1.58f, 0.95f, 0.06f, 2.0f, r, g, b);                           // المؤخرة
	Tube(-0.93f, 1.0f, 1.60f, 0.93f, 1.0f, 1.60f, 0.05f, 0.05f, w, w, w);
	const float tl[3] = {-0.96f, 0.98f, -1.48f}, tr[3] = {0.96f, 0.98f, -1.48f}, bl[3] = {-0.72f, 0.40f, -1.44f}, br[3] = {0.72f, 0.40f, -1.44f};
	const float tt[3] = {0, 1.10f, -2.50f}, bt[3] = {0, 0.52f, -2.10f};
	glColor3f(r, g, b);                                               // المقدمة المدببة
	glBegin(GL_TRIANGLES);
	Tri(tl, bl, tt); Tri(bl, bt, tt); Tri(br, tr, tt); Tri(br, tt, bt); Tri(bl, br, bt);
	glColor3f(w, w, w); Tri(tl, tt, tr);
	glEnd();
	for (int s = -1; s <= 1; s += 2) Tube(0.96f * s, 1.0f, -1.48f, 0, 1.12f, -2.52f, 0.05f, 0.05f, w, w, w);
	Ball(0, 1.12f, -2.52f, 0.07f, 0.92f, 0.76f, 0.22f);
	BoxMM(-0.94f, 0.90f, -1.50f, 0.94f, 0.985f, -0.72f, w, w, w);     // السطحان الأمامي والخلفي
	BoxMM(-0.94f, 0.90f, 0.86f, 0.94f, 0.985f, 1.58f, w, w, w);
	BoxMM(-0.88f, 0.85f, -0.86f, 0.88f, 1.12f, -0.70f, 0.32f, 0.20f, 0.12f);      // لوحة العدادات
	for (int k = -1; k <= 1; k += 2) { glPushMatrix(); glTranslatef(0.42f * k, 1.02f, -0.695f); glColor3f(0.95f, 0.95f, 0.9f); FillDisc(0.07f, 16); glPopMatrix(); Box(0.42f * k + 0.02f, 1.03f, -0.69f, 0.012f, 0.06f, 0.01f, 0.85f, 0.1f, 0.1f); }
	BoxMM(-0.80f, 0.48f, 0.18f, 0.80f, 0.70f, 0.70f, 0.62f, 0.16f, 0.14f);        // المقعد وظهره
	BoxMM(-0.80f, 0.68f, 0.66f, 0.80f, 1.22f, 0.80f, 0.70f, 0.20f, 0.17f);
	for (int s = -1; s <= 1; s += 2)
	{
		Tube(0.86f * s, 0.98f, -0.84f, 0.80f * s, 1.42f, -0.76f, 0.025f, 0.025f, 0.75f, 0.77f, 0.80f);                 // إطار الزجاج
		Material m(1, 1, 1, 1, 0.3f, 20.0f); m.SetEmission(0.6f, 0.55f, 0.35f); m.Apply();
		Ellipsoid(0.50f * s, 0.84f, -1.98f, 0.11f, 0.11f, 0.07f, 1.0f, 0.95f, 0.7f);                                    // المصابيح الأمامية
		Matte();
		Ellipsoid(0.75f * s, 0.80f, 1.62f, 0.08f, 0.06f, 0.04f, 0.9f, 0.1f, 0.1f);                                      // الخلفية
	}
	Tube(-0.80f, 1.42f, -0.76f, 0.80f, 1.42f, -0.76f, 0.025f, 0.025f, 0.75f, 0.77f, 0.80f);
	Box(0, 0.92f, 1.78f, 0.34f, 0.46f, 0.30f, 0.25f, 0.27f, 0.32f);    // محرك خارجي
	Tube(0, 0.75f, 1.80f, 0, 0.42f, 1.80f, 0.06f, 0.05f, 0.45f, 0.47f, 0.52f);
	Ellipsoid(0, 0.42f, 1.82f, 0.08f, 0.08f, 0.18f, 0.45f, 0.47f, 0.52f);
	for (int e = 0; e < 2; e++) Tube(-0.92f, 0.34f, -1.02f + 2.10f * e, 0.92f, 0.34f, -1.02f + 2.10f * e, 0.05f, 0.05f, 0.35f, 0.36f, 0.4f);      // المحوران
	hull.End();

	wheel.Begin();                                                    // عجلة في المستوى YZ حول نقطة الأصل
	Matte();
	glPushMatrix(); glRotatef(90, 0, 1, 0);
	Torus(0.24f, 0.10f, 20, 8, 0.10f, 0.10f, 0.11f, 0.13f, 0.13f, 0.14f);
	glPopMatrix();
	Tube(-0.05f, 0, 0, 0.05f, 0, 0, 0.17f, 0.17f, 0.88f, 0.88f, 0.90f);
	for (int s = -1; s <= 1; s += 2)
	{
		glPushMatrix(); glTranslatef(0.05f * s, 0, 0); glRotatef(90.0f * s, 0, 1, 0);
		glColor3f(0.88f, 0.88f, 0.90f); FillDisc(0.17f, 16);
		for (int k = 0; k < 5; k++) { float a = 2 * PI * k / 5; Ball(0.10f * cosf(a), 0.10f * sinf(a), 0.01f, 0.025f, 0.25f, 0.25f, 0.28f); }
		glPopMatrix();
	}
	wheel.End();
}

void BoatCarUnit::DrawHull() const
{
	hull.Call();
	for (int e = 0; e < 2; e++)
		for (int s = -1; s <= 1; s += 2)
		{
			glPushMatrix();
			glTranslatef(0.92f * s, 0.34f, -1.02f + 2.10f * e);
			if (e == 0) glRotatef(-steer, 0, 1, 0);                   // الأماميتان تنعطفان
			glRotatef(wheelAng, 1, 0, 0);
			wheel.Call();
			glPopMatrix();
		}
	Matte();
	SteeringWheel(-25);
	Tube(0, 1.02f, -0.72f, 0, seatY + 0.36f, seatZ - 0.56f, 0.025f, 0.025f, 0.3f, 0.3f, 0.32f);
	glPushMatrix(); glTranslatef(0, 0.42f, 2.02f); glRotatef(propAng, 0, 0, 1);     // المروحة
	for (int k = 0; k < 3; k++) { glRotatef(120, 0, 0, 1); Box(0, 0.13f, 0, 0.09f, 0.20f, 0.02f, 0.85f, 0.70f, 0.30f); }
	glPopMatrix();
}

void BoatCarUnit::DrawGlass() const
{
	SoftRect(-0.70f, -1.7f, 0.70f, 1.5f, 0.07f, 0.55f, 0.45f);
	glDisable(GL_LIGHTING);
	glColor4f(0.65f, 0.90f, 1.0f, 0.18f);
	glBegin(GL_QUADS);
	glVertex3f(-0.86f, 0.98f, -0.84f); glVertex3f(0.86f, 0.98f, -0.84f); glVertex3f(0.80f, 1.42f, -0.76f); glVertex3f(-0.80f, 1.42f, -0.76f);
	glEnd();
	glEnable(GL_LIGHTING);
}

void BoatCarUnit::Roll(float dt)
{
	wheelAng = fmodf(wheelAng - speed * dt / 0.34f * RAD2DEG, 360.0f);              // للأمام = نحو -z
	propAng = fmodf(propAng + speed * 160.0f * dt, 360.0f);
}

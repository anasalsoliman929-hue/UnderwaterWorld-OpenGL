#include "Common.h"
#include "Sections/AmusementPark/Rides.h"
#include "Core/DrawUtils.h"

void Carousel::Draw() const
{
	glPushMatrix();
	glRotatef(carAng, 0, 1, 0);
	Matte();
	Cyl(0, 0.0f, 0, 4.4f, 0.5f, 0.92f, 0.92f, 0.95f);
	FlatDisc(0, 0.51f, 0, 4.0f, 0.95f, 0.45f, 0.65f); FlatDisc(0, 0.52f, 0, 3.0f, 1.0f, 0.88f, 0.4f); FlatDisc(0, 0.53f, 0, 1.2f, 0.4f, 0.75f, 0.95f);
	Cyl(0, 0.5f, 0, 0.35f, 3.6f, 0.95f, 0.85f, 0.3f);
	const float hr[4][3] = { {0.95f, 0.45f, 0.30f}, {0.40f, 0.75f, 0.95f}, {0.95f, 0.80f, 0.25f}, {0.75f, 0.45f, 0.90f} };
	for (int k = 0; k < 8; k++)
	{
		glPushMatrix();
		glRotatef(k * 45.0f, 0, 1, 0); glTranslatef(3.0f, 0, 0);
		Cyl(0, 0.5f, 0, 0.05f, 3.3f, 0.85f, 0.85f, 0.88f);
		glTranslatef(0, 1.0f + 0.6f * sinf(time * 2.0f + k * 0.8f), 0);               // يصعد ويهبط
		const float* c = hr[k % 4];
		glPushMatrix(); glScalef(0.30f, 0.55f, 0.30f); glColor3fv(c); gluSphere(Quad(), 1.0f, 12, 8); glPopMatrix();      // الجسم
		Ball(0, 0.65f, 0.22f, 0.24f, c[0], c[1], c[2]);                                                                 // الرأس
		glPushMatrix(); glTranslatef(0, 0.62f, 0.4f); gluCylinder(Quad(), 0.09f, 0.07f, 0.4f, 8, 1); glPopMatrix();      // الخطم
		for (int m = 0; m < 3; m++) Ball(0, 0.55f - 0.22f * m, -0.28f, 0.1f, 1.0f, 0.95f, 0.5f);                          // العرف
		for (int m = 0; m < 4; m++) Ball(0, -0.45f - 0.1f * m, -0.12f * m, 0.14f - 0.02f * m, c[0] * 0.9f, c[1] * 0.9f, c[2] * 0.9f);   // الذيل الملتف
		glPopMatrix();
	}
	// المظلة: مخروط مخطط أحمر وأبيض + مصابيح على الحافة
	glBegin(GL_TRIANGLES);
	for (int k = 0; k < 16; k++)
	{
		float a0 = 2 * PI * k / 16, a1 = 2 * PI * (k + 1) / 16;
		if (k % 2) glColor3f(0.95f, 0.95f, 0.95f); else glColor3f(0.9f, 0.15f, 0.2f);
		glNormal3f(0, 1, 0);
		glVertex3f(0, 6.2f, 0); glVertex3f(5.0f * cosf(a1), 4.0f, 5.0f * sinf(a1)); glVertex3f(5.0f * cosf(a0), 4.0f, 5.0f * sinf(a0));
	}
	glEnd();
	Material m(1.0f, 0.95f, 0.6f, 1, 0.2f, 20.0f); m.SetEmission(0.9f, 0.8f, 0.35f); m.Apply();
	for (int k = 0; k < 16; k++) { float a = 2 * PI * k / 16; glPushMatrix(); glTranslatef(5.0f * cosf(a), 3.9f, 5.0f * sinf(a)); gluSphere(Quad(), 0.14f, 8, 6); glPopMatrix(); }
	Matte();
	Cyl(0, 6.2f, 0, 0.04f, 0.9f, 0.7f, 0.7f, 0.7f);
	glPopMatrix();
}

void FerrisWheel::Build()
{
	legs.Begin();
	Matte();
	for (int z = -1; z <= 1; z += 2)
		for (int s = -1; s <= 1; s += 2)
		{
			glPushMatrix(); glTranslatef(2.5f * s, 6.0f, 1.1f * z); glRotatef(-s * 22.6f, 0, 0, 1);
			Box(0, 0, 0, 0.35f, 13.0f, 0.35f, 0.85f, 0.85f, 0.9f);
			glPopMatrix();
		}
	for (int z = -1; z <= 1; z += 2) Box(0, 0.3f, 1.1f * z, 10.6f, 0.3f, 0.5f, 0.4f, 0.4f, 0.45f);
	Cyl(0, 11.7f, 0, 0.3f, 0.6f, 0.5f, 0.5f, 0.55f);             // المحور
	legs.End();
}

void FerrisWheel::Draw() const
{
	legs.Call();
	const float R = 7.5f, CY = 12.0f;                       // أدنى مقصورة فوق رأس الشخصية
	glPushMatrix();
	glTranslatef(0, CY, 0);
	Matte();
	glPushMatrix(); glRotatef(wheelAng, 0, 0, 1);
	for (int z = -1; z <= 1; z += 2)
	{
		glPushMatrix(); glTranslatef(0, 0, 0.9f * z); Torus(R, 0.14f, 36, 6, 0.9f, 0.2f, 0.3f, 0.9f, 0.2f, 0.3f); glPopMatrix();
	}
	for (int k = 0; k < 12; k++)
	{
		glPushMatrix(); glRotatef(k * 30.0f, 0, 0, 1);
		for (int z = -1; z <= 1; z += 2) Box(R / 2, 0, 0.9f * z, R, 0.1f, 0.1f, 0.95f, 0.95f, 0.95f);
		glPopMatrix();
	}
	glPopMatrix();
	const float gc[4][3] = { {0.95f, 0.35f, 0.45f}, {0.35f, 0.7f, 0.95f}, {0.95f, 0.85f, 0.3f}, {0.5f, 0.85f, 0.5f} };
	for (int k = 0; k < 12; k++)                                                          // مقصورات: تتبع الدوران لكنها لا تدور
	{
		float a = (wheelAng + k * 30.0f) * DEG2RAD, gx = R * cosf(a), gy = R * sinf(a);
		Cyl(gx, gy - 1.0f, 0, 0.04f, 1.0f, 0.8f, 0.8f, 0.8f);
		const float* c = gc[k % 4];
		Box(gx, gy - 1.5f, 0, 1.5f, 1.0f, 1.7f, c[0], c[1], c[2]);
		Box(gx, gy - 0.95f, 0, 1.7f, 0.12f, 1.9f, 0.95f, 0.95f, 0.95f);
		Box(gx, gy - 1.5f, 0.86f, 1.2f, 0.5f, 0.03f, 0.6f, 0.85f, 1.0f);
	}
	Ball(0, 0, 0, 0.5f, 0.95f, 0.85f, 0.3f);
	glPopMatrix();
}

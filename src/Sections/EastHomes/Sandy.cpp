#include "Common.h"
#include "Sections/EastHomes/Sandy.h"
#include "Core/DrawUtils.h"

void Sandy::OneArm(int s)
{
	const float w = 0.93f;
	Tube(0.34f * s, 1.38f, 0, 0.68f * s, 1.10f, -0.05f, 0.13f, 0.11f, w, w, w);      // الذراع والقفاز
	Tube(0.68f * s, 1.10f, -0.05f, 0.80f * s, 1.42f, -0.18f, 0.11f, 0.09f, w, w, w);
	Ball(0.68f * s, 1.10f, -0.05f, 0.11f, w, w, w);
	Ball(0.80f * s, 1.48f, -0.20f, 0.13f, 0.62f, 0.62f, 0.68f);
}

void Sandy::DrawBody() const
{
	const float w = 0.93f;                                            // بياض البدلة
	const float r = 0.72f, g = 0.46f, b = 0.24f;                      // الفرو
	for (int s = -1; s <= 1; s += 2)
	{
		Tube(0.20f * s, 0.85f, 0, 0.24f * s, 0.20f, 0, 0.17f, 0.14f, w, w, w);           // الساق والحذاء
		Ellipsoid(0.24f * s, 0.12f, -0.07f, 0.17f, 0.12f, 0.27f, 0.62f, 0.62f, 0.68f);
	}
	Ellipsoid(0, 1.12f, 0, 0.40f, 0.48f, 0.30f, w, w, w);                                // الجذع
	Ellipsoid(0, 0.86f, 0, 0.37f, 0.10f, 0.29f, 0.95f, 0.80f, 0.20f);                    // حزام أصفر
	Ellipsoid(0, 1.24f, -0.28f, 0.10f, 0.11f, 0.04f, 0.80f, 0.50f, 0.18f);               // شعار البلوطة
	Ellipsoid(0, 1.33f, -0.28f, 0.11f, 0.05f, 0.05f, 0.45f, 0.27f, 0.12f);
	Box(-0.20f, 0.98f, -0.28f, 0.10f, 0.08f, 0.04f, 0.85f, 0.15f, 0.12f); Box(0.20f, 0.98f, -0.28f, 0.10f, 0.08f, 0.04f, 0.2f, 0.5f, 0.85f);   // أزرار التحكم
	glPushMatrix(); glTranslatef(0, 1.58f, 0); glRotatef(90, 1, 0, 0); Torus(0.33f, 0.06f, 20, 8, 0.62f, 0.62f, 0.68f, 0.62f, 0.62f, 0.68f); glPopMatrix();   // طوق الخوذة
	Ellipsoid(0, 2.02f, 0, 0.30f, 0.30f, 0.27f, r, g, b);                                // الرأس
	Ellipsoid(0, 1.92f, -0.20f, 0.20f, 0.15f, 0.15f, 0.95f, 0.84f, 0.66f);               // الوجنتان
	Ellipsoid(0, 1.98f, -0.35f, 0.045f, 0.035f, 0.03f, 0.2f, 0.08f, 0.06f);              // الأنف
	Box(0, 1.83f, -0.335f, 0.08f, 0.07f, 0.02f, 1, 1, 1);                                // السنّان
	for (int s = -1; s <= 1; s += 2)
	{
		Eye(0.11f * s, 2.10f, -0.22f, 0.08f, 0.10f, 0.12f, 0.1f, 0.1f);
		Tube(0.17f * s, 2.22f, 0.02f, 0.21f * s, 2.42f, 0.02f, 0.09f, 0.03f, r, g, b);    // الأذن
	}
	Tube(0, 0.90f, 0.25f, 0, 0.98f, 0.62f, 0.15f, 0.22f, w, w, w);                       // الذيل الكثيف
	Ellipsoid(0, 1.22f, 0.72f, 0.24f, 0.42f, 0.24f, r, g, b);
	Ellipsoid(0, 1.68f, 0.86f, 0.20f, 0.28f, 0.22f, r * 0.85f, g * 0.85f, b * 0.85f);
	for (int k = 0; k < 5; k++) { float a = 2 * PI * k / 5; Ellipsoid(0.36f + 0.07f * cosf(a), 2.42f + 0.07f * sinf(a), -0.16f, 0.05f, 0.05f, 0.03f, 1.0f, 0.55f, 0.75f); }   // زهرة على الخوذة
	Ball(0.36f, 2.42f, -0.19f, 0.04f, 0.98f, 0.85f, 0.25f);
	OneArm(-1);
}

void Sandy::DrawGlass() const
{
	glDisable(GL_LIGHTING);
	glColor4f(0.70f, 0.92f, 1.0f, 0.22f);
	glPushMatrix(); glTranslatef(0, 2.05f, 0); gluSphere(Quad(), 0.52f, 20, 14); glPopMatrix();
	glColor4f(1, 1, 1, 0.55f);                                        // لمعة على الزجاج
	glPushMatrix(); glTranslatef(-0.24f, 2.30f, -0.40f); glScalef(0.08f, 0.13f, 0.03f); gluSphere(Quad(), 1.0f, 10, 8); glPopMatrix();
	glEnable(GL_LIGHTING);
}

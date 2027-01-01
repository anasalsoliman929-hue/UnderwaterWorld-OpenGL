#include "Common.h"
#include "Sections/WestHomes/Patrick.h"
#include "Core/DrawUtils.h"

void Patrick::OneArm(int s)
{
	const float r = 1.0f, g = 0.60f, b = 0.62f;
	Tube(0.45f * s, 1.38f, 0, 1.02f * s, 0.98f, -0.08f, 0.25f, 0.11f, r, g, b);      // الذراع
	Ball(1.02f * s, 0.98f, -0.08f, 0.115f, r, g, b);
}

void Patrick::DrawBody() const
{
	const float r = 1.0f, g = 0.60f, b = 0.62f;                      // الوردي
	for (int s = -1; s <= 1; s += 2)
	{
		Tube(0.28f * s, 0.75f, 0, 0.42f * s, 0.12f, 0, 0.32f, 0.19f, r, g, b);           // الساق
		Ellipsoid(0.42f * s, 0.12f, -0.03f, 0.20f, 0.12f, 0.24f, r, g, b);
	}
	Ellipsoid(0, 1.15f, 0, 0.62f, 0.62f, 0.50f, r, g, b);                               // البطن
	Tube(0, 1.35f, 0, 0, 2.38f, 0, 0.55f, 0.10f, r, g, b);                              // الرأس المخروطي
	Ball(0, 2.38f, 0, 0.10f, r, g, b);
	Ellipsoid(0, 0.80f, 0, 0.66f, 0.36f, 0.54f, 0.60f, 0.84f, 0.25f);                   // السروال الأخضر
	for (int k = 0; k < 7; k++)                                                          // أزهار بنفسجية على السروال
	{
		float a = PI * (-0.42f + 0.14f * k), h = 0.80f + 0.12f * ((k % 2) ? 1 : -1), c = 0.94f;
		Ellipsoid(0.66f * c * sinf(a), h, -0.54f * c * cosf(a), 0.09f, 0.09f, 0.06f, 0.55f, 0.35f, 0.75f);
	}
	for (int s = -1; s <= 1; s += 2)
	{
		Eye(0.14f * s, 1.92f, -0.27f, 0.13f, 0.18f, 0.1f, 0.1f, 0.1f);
		glPushMatrix(); glTranslatef(0.15f * s, 2.15f, -0.26f); glRotatef(14.0f * s, 0, 0, 1);  // حاجب
		Box(0, 0, 0, 0.22f, 0.06f, 0.05f, 0.12f, 0.08f, 0.08f); glPopMatrix();
	}
	Ellipsoid(0, 1.58f, -0.47f, 0.20f, 0.07f, 0.05f, 0.45f, 0.08f, 0.12f);              // الفم
	Ball(0.12f, 1.14f, -0.50f, 0.02f, 0.75f, 0.35f, 0.4f);
	OneArm(-1);
}

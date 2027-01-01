#include "Common.h"
#include "Sections/Restaurants/MrKrabs.h"
#include "Core/DrawUtils.h"

static const float KR = 0.88f, KG = 0.18f, KB = 0.12f;               // أحمر السلطعون

void MrKrabs::Claw(float side)
{
	Ellipsoid(0, 0.05f, 0, 0.24f, 0.22f, 0.15f, KR, KG, KB);
	Tube(-0.13f, 0.14f, 0, -0.10f, 0.52f, 0, 0.13f, 0.02f, KR, KG, KB);                 // الإصبعان
	Tube(0.13f, 0.14f, 0, 0.10f, 0.52f, 0, 0.13f, 0.02f, KR, KG, KB);
	Ball(0.12f * side, 0.0f, -0.13f, 0.04f, 0.65f, 0.1f, 0.08f);
}

void MrKrabs::OneArm(int s)
{
	Tube(0.55f * s, 1.25f, 0, 0.98f * s, 1.05f, -0.12f, 0.13f, 0.09f, 0.62f, 0.80f, 0.95f);   // كمّ القميص
	Tube(0.98f * s, 1.05f, -0.12f, 1.10f * s, 1.42f, -0.18f, 0.09f, 0.09f, KR, KG, KB);
	glPushMatrix(); glTranslatef(1.10f * s, 1.55f, -0.18f); Claw((float)s); glPopMatrix();
}

void MrKrabs::DrawBody() const
{
	for (int s = -1; s <= 1; s += 2)
	{
		Tube(0.28f * s, 0.55f, 0, 0.30f * s, 0.12f, 0, 0.12f, 0.08f, 0.30f, 0.32f, 0.62f);   // الساق بالبنطال
		Ellipsoid(0.30f * s, 0.08f, -0.06f, 0.12f, 0.08f, 0.20f, 0.08f, 0.07f, 0.07f);       // الحذاء
	}
	Ellipsoid(0, 0.72f, 0, 0.62f, 0.34f, 0.46f, 0.30f, 0.32f, 0.62f);                    // البنطال
	Ellipsoid(0, 1.16f, 0, 0.68f, 0.46f, 0.50f, 0.62f, 0.80f, 0.95f);                    // القميص الأزرق
	glPushMatrix(); glTranslatef(0, 0.90f, 0); glRotatef(90, 1, 0, 0); glScalef(1.0f, 0.74f, 1.0f); Torus(0.66f, 0.05f, 24, 6, 0.1f, 0.08f, 0.07f, 0.1f, 0.08f, 0.07f); glPopMatrix();   // الحزام
	Box(0, 0.90f, -0.53f, 0.20f, 0.14f, 0.05f, 0.92f, 0.76f, 0.22f);                    // الإبزيم
	Ellipsoid(0, 1.62f, 0, 0.62f, 0.36f, 0.46f, KR, KG, KB);                             // الرأس
	Ellipsoid(0, 1.62f, -0.50f, 0.07f, 0.06f, 0.14f, KR * 1.05f, KG * 1.3f, KB * 1.3f);  // الأنف
	Ellipsoid(0, 1.46f, -0.43f, 0.26f, 0.05f, 0.05f, 0.35f, 0.04f, 0.04f);               // الفم
	Box(0.08f, 1.45f, -0.475f, 0.09f, 0.07f, 0.03f, 0.95f, 0.95f, 0.9f);
	for (int s = -1; s <= 1; s += 2)
	{
		Tube(0.15f * s, 1.88f, -0.10f, 0.17f * s, 2.25f, -0.12f, 0.065f, 0.055f, KR, KG, KB);   // ساق العين
		Eye(0.17f * s, 2.42f, -0.12f, 0.13f, 0.23f, 0.1f, 0.1f, 0.12f);
	}
	OneArm(-1);
}

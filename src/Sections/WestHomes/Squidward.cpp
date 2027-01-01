#include "Common.h"
#include "Sections/WestHomes/Squidward.h"
#include "Core/DrawUtils.h"

void Squidward::OneArm(int s)
{
	const float r = 0.50f, g = 0.80f, b = 0.76f;
	Tube(0.18f * s, 1.42f, 0, 0.50f * s, 1.10f, 0.02f, 0.09f, 0.07f, 0.66f, 0.42f, 0.16f);
	Tube(0.50f * s, 1.10f, 0.02f, 0.28f * s, 0.92f, -0.20f, 0.07f, 0.06f, r, g, b);
	Ball(0.50f * s, 1.10f, 0.02f, 0.07f, r, g, b);
	Ball(0.28f * s, 0.92f, -0.20f, 0.08f, r, g, b);
}

void Squidward::DrawBody() const
{
	const float r = 0.50f, g = 0.80f, b = 0.76f;                      // الفيروزي
	for (int k = 0; k < 4; k++)                                       // 4 مجسات للوقوف (تنحني نحو الخارج)
	{
		float a = PI * (0.25f + 0.5f * k), c = cosf(a), s = sinf(a);
		Tube(0.10f * c, 0.95f, 0.10f * s, 0.24f * c, 0.35f, 0.24f * s, 0.12f, 0.10f, r, g, b);
		Tube(0.24f * c, 0.35f, 0.24f * s, 0.42f * c, 0.07f, 0.42f * s, 0.10f, 0.07f, r, g, b);
		Ball(0.24f * c, 0.35f, 0.24f * s, 0.10f, r, g, b);
		Ellipsoid(0.44f * c, 0.06f, 0.44f * s, 0.12f, 0.06f, 0.12f, r, g, b);
	}
	Tube(0, 0.88f, 0, 0, 1.50f, 0, 0.27f, 0.20f, 0.66f, 0.42f, 0.16f);                   // القميص البني
	Ellipsoid(0, 0.90f, 0, 0.27f, 0.08f, 0.27f, 0.66f, 0.42f, 0.16f);
	Ellipsoid(0, 1.50f, 0, 0.21f, 0.08f, 0.21f, 0.60f, 0.38f, 0.14f);
	Tube(0, 1.50f, 0, 0, 1.75f, 0, 0.11f, 0.11f, r, g, b);                               // الرقبة
	Ellipsoid(0, 1.86f, 0, 0.32f, 0.20f, 0.27f, r, g, b);                                // الفك
	Ellipsoid(0, 2.34f, 0.04f, 0.44f, 0.42f, 0.38f, r, g, b);                            // الجمجمة الكبيرة
	Tube(0, 1.86f, 0, 0, 2.25f, 0.03f, 0.27f, 0.32f, r, g, b);
	for (int s = -1; s <= 1; s += 2)
	{
		Ellipsoid(0.13f * s, 2.12f, -0.29f, 0.13f, 0.17f, 0.10f, 0.96f, 0.95f, 0.72f);    // عينان صفراوان
		Box(0.13f * s, 2.10f, -0.39f, 0.13f, 0.05f, 0.02f, 0.50f, 0.10f, 0.10f);          // بؤبؤ أحمر مستطيل
		Ellipsoid(0.13f * s, 2.22f, -0.31f, 0.145f, 0.10f, 0.11f, r * 0.85f, g * 0.85f, b * 0.85f);   // جفن نصف مغلق
	}
	Ellipsoid(0, 1.90f, -0.36f, 0.085f, 0.26f, 0.11f, r * 0.95f, g * 0.95f, b * 0.95f);  // الأنف المتدلي
	Ball(0, 1.72f, -0.38f, 0.11f, r * 0.95f, g * 0.95f, b * 0.95f);
	Box(0, 1.72f, -0.27f, 0.36f, 0.03f, 0.04f, 0.22f, 0.36f, 0.34f);                     // الفم العابس
	OneArm(-1);
}

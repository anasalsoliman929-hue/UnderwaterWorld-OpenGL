#include "Common.h"
#include "Sections/EastHomes/MrsPuff.h"
#include "Core/DrawUtils.h"

static const float PR = 0.95f, PG = 0.80f, PB = 0.55f;               // لون الجلد

float MrsPuff::Puff(float t) const
{
	float c = fmodf(t, 8.0f);                                         // كل 8 ثوانٍ: انتفاخ سريع ثم زفير بطيء
	return 1.0f + 0.14f * Smooth01((c - 5.0f) / 0.5f) * (1.0f - Smooth01((c - 6.0f) / 1.8f));
}

void MrsPuff::OneArm(int s)
{
	Tube(0.60f * s, 1.28f, 0, 0.90f * s, 1.04f, -0.08f, 0.13f, 0.09f, 0.24f, 0.42f, 0.72f);   // الكمّ
	Tube(0.90f * s, 1.04f, -0.08f, 1.08f * s, 0.90f, -0.14f, 0.085f, 0.07f, PR, PG, PB);
	Ellipsoid(1.13f * s, 0.86f, -0.15f, 0.14f, 0.10f, 0.07f, PR, PG, PB);                      // الزعنفة
}

void MrsPuff::DrawBody() const
{
	for (int s = -1; s <= 1; s += 2)
	{
		Tube(0.24f * s, 0.50f, 0, 0.25f * s, 0.12f, 0, 0.10f, 0.08f, PR, PG, PB);              // الساق والحذاء
		Ellipsoid(0.25f * s, 0.08f, -0.06f, 0.12f, 0.08f, 0.20f, 0.12f, 0.10f, 0.14f);
	}
	Tube(0, 0.86f, 0, 0, 0.36f, 0, 0.62f, 0.74f, 0.74f, 0.20f, 0.24f);                         // التنورة الحمراء
	Ellipsoid(0, 1.32f, 0, 0.74f, 0.70f, 0.64f, PR, PG, PB);                                   // الجسم الكروي
	Ellipsoid(0, 1.02f, 0, 0.755f, 0.46f, 0.655f, 0.24f, 0.42f, 0.72f);                        // السترة الزرقاء
	Ellipsoid(0, 1.28f, -0.52f, 0.30f, 0.10f, 0.13f, 0.96f, 0.96f, 0.98f);                     // الياقة البيضاء
	Ball(0, 1.22f, -0.65f, 0.05f, 0.80f, 0.18f, 0.22f);
	for (int k = 0; k < 2; k++) Ball(0, 1.05f - 0.16f * k, -0.655f + 0.03f * k, 0.035f, 0.95f, 0.80f, 0.25f);   // أزرار ذهبية
	for (int s = -1; s <= 1; s += 2)
	{
		Eye(0.19f * s, 1.70f, -0.47f, 0.13f, 0.16f, 0.20f, 0.45f, 0.70f);
		Ellipsoid(0.19f * s, 1.80f, -0.49f, 0.14f, 0.07f, 0.09f, 0.55f, 0.62f, 0.85f);         // ظل العين
		Ellipsoid(0.42f * s, 1.50f, -0.47f, 0.10f, 0.07f, 0.05f, 0.98f, 0.62f, 0.52f);         // الخد
		Ellipsoid(0.72f * s, 1.52f, 0.12f, 0.05f, 0.15f, 0.13f, PR * 0.85f, PG * 0.8f, PB * 0.7f);   // زعنفة الأذن
	}
	Ellipsoid(0, 1.47f, -0.63f, 0.13f, 0.045f, 0.06f, 0.82f, 0.20f, 0.28f);                    // الشفتان
	Ellipsoid(0, 1.41f, -0.62f, 0.10f, 0.035f, 0.05f, 0.82f, 0.20f, 0.28f);
	for (int k = 0; k < 14; k++)                                                              // أشواك صغيرة على الظهر والجانبين
	{
		float a = PI * (0.12f + 0.76f * (k % 7) / 6.0f), e = k < 7 ? 0.25f : 0.62f, c = cosf(e);
		float nx = cosf(a) * c, ny = sinf(e), nz = sinf(a) * c;
		Tube(0.72f * nx, 1.32f + 0.68f * ny, 0.62f * nz, 0.86f * nx, 1.32f + 0.83f * ny, 0.77f * nz, 0.045f, 0.004f, PR * 0.8f, PG * 0.72f, PB * 0.6f);
	}
	Tube(0, 1.05f, 0.55f, 0, 1.12f, 0.88f, 0.12f, 0.06f, PR, PG, PB);                          // الذيل
	Ellipsoid(0, 1.16f, 0.98f, 0.04f, 0.22f, 0.13f, PR * 0.85f, PG * 0.8f, PB * 0.7f);
	Cyl(0, 1.93f, 0, 0.36f, 0.10f, 0.20f, 0.32f, 0.62f);                                       // قبعة البحّار: شريط وحافة وقمة
	Cyl(0, 2.02f, 0, 0.40f, 0.12f, 0.97f, 0.97f, 0.98f);
	Ellipsoid(0, 2.13f, 0, 0.34f, 0.15f, 0.34f, 0.97f, 0.97f, 0.98f);
	Ball(0, 1.99f, -0.36f, 0.05f, 0.95f, 0.80f, 0.25f);
}

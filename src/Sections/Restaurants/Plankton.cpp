#include "Common.h"
#include "Sections/Restaurants/Plankton.h"
#include "Core/DrawUtils.h"

void Plankton::OneArm(int s)
{
	const float r = 0.16f, g = 0.46f, b = 0.24f;
	Tube(0.15f * s, 0.38f, 0, 0.29f * s, 0.28f, -0.02f, 0.03f, 0.025f, r, g, b);      // الذراع على الخصر
	Tube(0.29f * s, 0.28f, -0.02f, 0.16f * s, 0.22f, -0.09f, 0.025f, 0.025f, r, g, b);
}

void Plankton::DrawBody() const
{
	const float r = 0.16f, g = 0.46f, b = 0.24f;
	Ellipsoid(0, 0.40f, 0, 0.17f, 0.32f, 0.15f, r, g, b);                                // الجسم
	for (int s = -1; s <= 1; s += 2)
	{
		Tube(0.07f * s, 0.15f, 0, 0.08f * s, 0.03f, 0, 0.035f, 0.03f, r, g, b);           // الساق
		Ellipsoid(0.08f * s, 0.025f, -0.03f, 0.045f, 0.025f, 0.07f, r, g, b);
		Tube(0.06f * s, 0.68f, 0, 0.11f * s, 0.88f, 0, 0.018f, 0.015f, r, g, b);          // قرنا الاستشعار
		Tube(0.11f * s, 0.88f, 0, 0.24f * s, 1.02f, 0, 0.015f, 0.01f, r, g, b);
		Ball(0.24f * s, 1.02f, 0, 0.02f, r, g, b);
	}
	Ellipsoid(0, 0.50f, -0.11f, 0.105f, 0.105f, 0.06f, 0.95f, 0.92f, 0.70f);             // العين الواحدة
	Ellipsoid(0, 0.50f, -0.160f, 0.045f, 0.05f, 0.02f, 0.85f, 0.12f, 0.10f);
	Ball(0, 0.50f, -0.178f, 0.016f, 0.02f, 0.02f, 0.02f);
	Box(0, 0.61f, -0.13f, 0.20f, 0.035f, 0.05f, 0.05f, 0.08f, 0.05f);                    // الحاجب
	Ellipsoid(0, 0.32f, -0.135f, 0.085f, 0.03f, 0.025f, 0.35f, 0.06f, 0.08f);            // الفم
	OneArm(-1);
}

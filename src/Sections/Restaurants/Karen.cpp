#include "Common.h"
#include "Sections/Restaurants/Karen.h"
#include "Core/DrawUtils.h"

void Karen::DrawBody() const
{
	const float r = 0.55f, g = 0.60f, b = 0.68f;                      // معدن أزرق رمادي
	for (int k = 0; k < 4; k++)                                       // قاعدة بأربع عجلات
	{
		float a = PI * (0.25f + 0.5f * k), c = 0.42f * cosf(a), s = 0.42f * sinf(a);
		Tube(0, 0.22f, 0, c, 0.14f, s, 0.06f, 0.05f, r, g, b);
		Ball(c, 0.08f, s, 0.085f, 0.12f, 0.12f, 0.14f);
	}
	Cyl(0, 0.15f, 0, 0.18f, 0.30f, r * 0.8f, g * 0.8f, b * 0.8f);
	Cyl(0, 0.45f, 0, 0.07f, 0.80f, 0.75f, 0.78f, 0.82f);                                 // العمود
	Box(0, 1.05f, 0, 0.46f, 0.34f, 0.32f, r * 0.85f, g * 0.85f, b * 0.85f);              // صندوق الجهاز ولوحته
	for (int k = 0; k < 6; k++) Box(-0.14f + 0.14f * (k % 3), 1.10f - 0.11f * (k / 3), -0.17f, 0.09f, 0.06f, 0.03f, (k % 3) == 0 ? 0.9f : 0.25f, (k % 3) == 1 ? 0.85f : 0.3f, (k % 3) == 2 ? 0.9f : 0.2f);
	Box(0, 1.70f, 0.04f, 1.10f, 0.86f, 0.50f, r, g, b);                                  // الشاشة
	Box(0, 1.70f, 0.36f, 0.80f, 0.60f, 0.20f, r * 0.8f, g * 0.8f, b * 0.8f);
	glDisable(GL_LIGHTING);                                                              // صورة الشاشة المتوهجة (تواجه -z)
	UseTex(TexClamp("karen.bmp")); glColor3f(1, 1, 1);
	glBegin(GL_QUADS);
	glTexCoord2f(0, 0); glVertex3f(0.46f, 1.37f, -0.215f); glTexCoord2f(1, 0); glVertex3f(-0.46f, 1.37f, -0.215f);
	glTexCoord2f(1, 1); glVertex3f(-0.46f, 2.03f, -0.215f); glTexCoord2f(0, 1); glVertex3f(0.46f, 2.03f, -0.215f);
	glEnd();
	NoTex(); glEnable(GL_LIGHTING);
}

void Karen::DrawArm() const
{
	for (int s = -1; s <= 1; s += 2) { Tube(0.15f * s, 2.12f, 0.05f, 0.30f * s, 2.42f, 0.05f, 0.02f, 0.015f, 0.8f, 0.8f, 0.82f); Ball(0.30f * s, 2.42f, 0.05f, 0.045f, 0.9f, 0.2f, 0.15f); }   // هوائيان
}

#include "Common.h"
#include "Sections/WestHomes/SpongeBob.h"
#include "Core/DrawUtils.h"

void SpongeBob::OneArm(int s) const
{
	const float yr = 0.97f, yg = 0.85f, yb = 0.15f;
	glPushMatrix();
	glTranslatef(0.62f * s, 1.55f, 0);
	glRotatef(-s * sinf(phase) * 35.0f, 1, 0, 0);
	Box(0, -0.35f, 0, 0.12f, 0.7f, 0.12f, yr, yg, yb);
	Ball(0, -0.75f, 0, 0.12f, yr, yg, yb);
	glPopMatrix();
}

void SpongeBob::DrawBody() const
{
	float sw = sinf(phase) * 35.0f;                           // زاوية تأرجح الأطراف
	const float yr = 0.97f, yg = 0.85f, yb = 0.15f;           // الأصفر

	// الساقان (تدور حول الورك) + الحذاء
	for (int s = -1; s <= 1; s += 2)
	{
		glPushMatrix();
		glTranslatef(0.25f * s, 0.7f, 0);
		glRotatef(s * sw, 1, 0, 0);
		Box(0, -0.35f, 0, 0.16f, 0.7f, 0.16f, yr, yg, yb);
		Box(0, -0.72f, -0.08f, 0.26f, 0.14f, 0.42f, 0.1f, 0.1f, 0.1f);
		glPopMatrix();
	}
	// الجسم: بنطلون + قميص + الجسم الأصفر
	Box(0, 0.90f, 0, 1.0f, 0.40f, 0.52f, 0.55f, 0.35f, 0.15f);
	Box(0, 1.30f, 0, 1.0f, 0.40f, 0.52f, 0.95f, 0.95f, 0.95f);
	Box(0, 1.30f, -0.27f, 0.12f, 0.28f, 0.03f, 0.8f, 0.1f, 0.1f);      // ربطة العنق
	Box(0, 1.90f, 0, 1.0f, 0.80f, 0.50f, yr, yg, yb);
	for (int k = 0; k < 3; k++) Ball(-0.30f + 0.3f * k, 1.62f + 0.35f * (k % 2), -0.25f, 0.06f, 0.85f, 0.72f, 0.1f);   // مسام
	// الذراع اليسرى (اليمنى في DrawArm)
	OneArm(-1);
	// الوجه: عينان + بؤبؤان + فم
	for (int s = -1; s <= 1; s += 2)
	{
		Ball(0.22f * s, 2.05f, -0.27f, 0.2f, 1, 1, 1);
		Ball(0.22f * s, 2.05f, -0.45f, 0.08f, 0.1f, 0.3f, 0.7f);
	}
	Box(0, 1.68f, -0.26f, 0.5f, 0.06f, 0.04f, 0.3f, 0.05f, 0.05f);
}

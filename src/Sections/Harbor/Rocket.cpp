#include "Common.h"
#include "Sections/Harbor/Rocket.h"
#include "Graphics.h"
#include "Core/DrawUtils.h"

void Rocket::Update(float dt)
{
	t += dt;
	if (state == 1 && t >= 3.0f) { state = 2; t = 0; trailTimer = 0; }
	else if (state == 2)
	{
		trailTimer += dt;
		if (trailTimer > 0.06f) { trailTimer = 0; trail.push_back(X()); trail.push_back(Y()); if (trail.size() > 100) trail.erase(trail.begin(), trail.begin() + 2); }
		if (Y() > 62.0f) { state = 3; t = 0; }
	}
	else if (state == 3 && t > 4.0f) { state = 0; trail.clear(); }
}

void Rocket::DrawBody() const
{
	if (state == 3) return;
	float x = 0, y = 0.3f, tilt = 0;
	if (state == 1) x = 0.04f * sinf(t * 70.0f);                         // اهتزاز قبل الإقلاع
	if (state == 2) { x = X(); y = 0.3f + Y(); tilt = Tilt(); }
	glPushMatrix();
	glTranslatef(x, y, 0); glRotatef(tilt, 0, 0, 1);
	Matte();
	Cyl(0, 0, 0, 0.5f, 2.8f, 0.95f, 0.95f, 0.97f);                       // الجسم
	Cyl(0, 1.5f, 0, 0.52f, 0.35f, 0.85f, 0.12f, 0.10f);                   // شريط أحمر
	glPushMatrix(); glTranslatef(0, 2.8f, 0); glRotatef(-90, 1, 0, 0); glColor3f(0.85f, 0.12f, 0.10f); gluCylinder(Quad(), 0.5f, 0.0f, 1.3f, 16, 1); glPopMatrix();   // المقدمة
	for (int k = 0; k < 3; k++)                                           // 3 زعانف
	{
		glPushMatrix(); glRotatef(k * 120.0f, 0, 1, 0);
		glColor3f(0.85f, 0.12f, 0.10f);
		glBegin(GL_TRIANGLES); glNormal3f(0, 0, 1);
		glVertex3f(0.45f, 0.1f, 0.04f); glVertex3f(1.2f, -0.2f, 0.04f); glVertex3f(0.45f, 1.2f, 0.04f);
		glNormal3f(0, 0, -1);
		glVertex3f(0.45f, 0.1f, -0.04f); glVertex3f(0.45f, 1.2f, -0.04f); glVertex3f(1.2f, -0.2f, -0.04f);
		glEnd();
		glPopMatrix();
	}
	Material m(0.4f, 0.7f, 1.0f, 1, 0.9f, 80.0f); m.SetEmission(0.1f, 0.25f, 0.4f); m.Apply();      // النافذة
	glPushMatrix(); glTranslatef(0, 2.0f, 0.46f); gluSphere(Quad(), 0.2f, 12, 10); glPopMatrix();
	Matte();
	Cyl(0, -0.3f, 0, 0.32f, 0.3f, 0.2f, 0.2f, 0.22f);                     // الفوهة
	glPopMatrix();
}

void Rocket::DrawEffects(float time) const
{
	if (state == 0 || state == 3) return;
	glPushAttrib(GL_COLOR_BUFFER_BIT | GL_ENABLE_BIT | GL_DEPTH_BUFFER_BIT | GL_POINT_BIT | GL_CURRENT_BIT);
	glDisable(GL_LIGHTING); glDisable(GL_TEXTURE_2D);
	glBlendFunc(GL_SRC_ALPHA, GL_ONE); glDepthMask(GL_FALSE);
	float x = 0, y = 0.3f, tilt = 0, L = 0.7f + 0.25f * sinf(time * 50.0f);
	if (state == 2) { x = X(); y = 0.3f + Y(); tilt = Tilt(); L = 2.2f + 0.6f * sinf(time * 50.0f); }
	glPushMatrix();
	glTranslatef(x, y - 0.3f, 0); glRotatef(tilt, 0, 0, 1); glRotatef(90, 1, 0, 0);
	glColor4f(1.0f, 0.45f, 0.05f, 0.65f); gluCylinder(Quad(), 0.42f, 0.0f, L, 12, 1);
	glColor4f(1.0f, 0.92f, 0.45f, 0.85f); gluCylinder(Quad(), 0.22f, 0.0f, L * 0.6f, 12, 1);
	glPopMatrix();
	glEnable(GL_POINT_SMOOTH);
	glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
	size_t n = trail.size() / 2;
	for (size_t i = 0; i < n; i++)                                          // مسار الفقاعات يتلاشى مع العمر
	{
		float f = (float)(i + 1) / n;
		glPointSize(3.0f + 5.0f * f);
		glColor4f(0.9f, 0.95f, 1.0f, 0.55f * f);
		glBegin(GL_POINTS); glVertex3f(trail[2 * i], 0.3f + trail[2 * i + 1] - 0.5f, 0); glEnd();
	}
	glPopAttrib();
}

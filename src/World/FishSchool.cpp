#include "Common.h"
#include "World/FishSchool.h"
#include "Core/DrawUtils.h"

void FishSchool::Render(float cx, float cz) const
{
	Matte();
	for (int s = 0; s < 4; s++)
	{
		float sx = SX(s), sy = SY(s), sz = SZ(s), rad = 6.0f + 2.0f * s, dir = (s % 2) ? -1.0f : 1.0f;
		if ((sx - cx) * (sx - cx) + (sz - cz) * (sz - cz) > 130.0f * 130.0f) continue;
		for (int f = 0; f < 6; f++)
		{
			float ph = f * 1.1f + s * 2.0f, ang = dir * time * (0.35f + 0.05f * s) + ph;
			float r = rad + 1.5f * sinf(ph * 3.0f);
			float x = sx + r * cosf(ang), z = sz + r * sinf(ang), y = sy + 1.2f * sinf(time * 0.8f + ph);
			float vx = -dir * r * sinf(ang), vz = dir * r * cosf(ang);                 // اتجاه الحركة
			const float* c = Col(s);
			glPushMatrix();
				glTranslatef(x, y, z);
				glRotatef(-atan2f(vz, vx) * RAD2DEG, 0, 1, 0);
				glScalef(1.6f, 1.6f, 1.6f);
				glColor3fv(c);
				glPushMatrix(); glScalef(1.0f, 0.45f, 0.3f); gluSphere(Quad(), 0.6f, 12, 8); glPopMatrix();
				glPushMatrix();                                                         // الذيل
					glTranslatef(-0.5f, 0, 0); glRotatef(sinf(time * 8.0f + ph) * 25.0f, 0, 1, 0);
					glBegin(GL_TRIANGLES); glNormal3f(0, 0, 1);
					glVertex3f(0, 0, 0); glVertex3f(-0.5f, 0.3f, 0); glVertex3f(-0.5f, -0.3f, 0);
					glEnd();
				glPopMatrix();
				glBegin(GL_TRIANGLES); glNormal3f(0, 0, 1);                             // الزعنفة الظهرية
				glVertex3f(0.15f, 0.25f, 0); glVertex3f(-0.25f, 0.25f, 0); glVertex3f(-0.15f, 0.5f, 0);
				glEnd();
				for (int e = -1; e <= 1; e += 2) Ball(0.38f, 0.1f, 0.15f * e, 0.05f, 0.05f, 0.05f, 0.05f);
			glPopMatrix();
		}
	}
}

const float* FishSchool::Col(int s)
{
	static const float c[4][3] = { {0.95f, 0.55f, 0.15f}, {0.95f, 0.85f, 0.20f}, {0.25f, 0.55f, 0.90f}, {0.85f, 0.30f, 0.55f} };
	return c[s];
}

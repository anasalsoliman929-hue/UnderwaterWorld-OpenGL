#include "Common.h"
#include "World/Skybox.h"
#include "Core/DrawUtils.h"

void Skybox::Init()
{
	const float top[3]     = {0.45f, 0.85f, 0.95f};     // سطح الماء المضيء
	const float horizon[3] = {0.04f, 0.30f, 0.50f};     // = لون الضباب (تذوب الأجسام البعيدة فيه)
	const float bottom[3]  = {0.01f, 0.07f, 0.16f};     // الأعماق
	const int SL = 32, ST = 24;
	dome.Begin();
	for (int j = 0; j < ST; j++)
	{
		float la0 = PI * (-0.5f + (float)j / ST), la1 = PI * (-0.5f + (float)(j + 1) / ST);
		glBegin(GL_QUAD_STRIP);
		for (int i = 0; i <= SL; i++)
		{
			float th = 2.0f * PI * i / SL;
			for (int k = 0; k < 2; k++)
			{
				float la = (k == 0) ? la1 : la0, s = sinf(la), c = cosf(la), col[3];
				const float* a = (s >= 0) ? top : bottom;
				float t = powf(s >= 0 ? s : -s, 0.8f);
				for (int n = 0; n < 3; n++) col[n] = horizon[n] + (a[n] - horizon[n]) * t;
				glColor3fv(col);
				glVertex3f(c * sinf(th), s, c * cosf(th));
			}
		}
		glEnd();
	}
	dome.End();
}

void Skybox::Render(float cx, float cy, float cz, float bright) const
{
	glPushAttrib(GL_ENABLE_BIT | GL_DEPTH_BUFFER_BIT | GL_CURRENT_BIT | GL_LIGHTING_BIT);
	glDisable(GL_FOG); glDisable(GL_TEXTURE_2D);
	glDisable(GL_DEPTH_TEST); glDepthMask(GL_FALSE);
	glEnable(GL_LIGHTING);
	for (int i = 0; i < 8; i++) glDisable(GL_LIGHT0 + i);
	float amb[4] = {bright, bright, bright, 1.0f}, none[4] = {0, 0, 0, 1.0f};
	glLightModelfv(GL_LIGHT_MODEL_AMBIENT, amb);
	glMaterialfv(GL_FRONT_AND_BACK, GL_EMISSION, none);
	glPushMatrix(); glTranslatef(cx, cy, cz); glScalef(250, 250, 250); dome.Call(); glPopMatrix();
	glPopAttrib();
}

void Skybox::RenderRays(float bright) const
{
	glPushAttrib(GL_ENABLE_BIT | GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT | GL_CURRENT_BIT);
	glDisable(GL_LIGHTING); glDisable(GL_FOG); glDisable(GL_TEXTURE_2D);
	glEnable(GL_BLEND); glBlendFunc(GL_SRC_ALPHA, GL_ONE); glDepthMask(GL_FALSE);
	for (int i = 0; i < 18; i++)
	{
		float a = i * 2.39996f, r = 10.0f + 6.0f * i;           // الزاوية الذهبية: توزيع منتظم
		float x = cosf(a) * r, z = sinf(a) * r, w = 1.8f + (i % 4) * 0.9f;
		float sway = sinf(time * 0.35f + i * 1.7f) * 2.5f;
		float alpha = (0.10f + 0.03f * (i % 3) + 0.02f * sinf(time * 0.8f + i)) * bright;
		const float ys[3] = {-1.0f, 28.0f, 130.0f}, as[3] = {0.0f, alpha, 0.0f}, ws[3] = {0.5f, 1.0f, 1.8f};
		for (int plane = 0; plane < 2; plane++)
		{
			glBegin(GL_QUAD_STRIP);
			for (int k = 0; k < 3; k++)
			{
				float cx = x + (16.0f + sway) * (ys[k] + 1.0f) / 71.0f, wd = w * ws[k];
				glColor4f(0.75f, 0.95f, 1.0f, as[k]);
				if (plane == 0) { glVertex3f(cx - wd, ys[k], z); glVertex3f(cx + wd, ys[k], z); }
				else            { glVertex3f(cx, ys[k], z - wd); glVertex3f(cx, ys[k], z + wd); }
			}
			glEnd();
		}
	}
	glPopAttrib();
}

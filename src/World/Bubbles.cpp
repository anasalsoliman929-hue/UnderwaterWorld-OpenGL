#include "Common.h"
#include "World/Bubbles.h"
#include "Core/DrawUtils.h"

void Bubbles::Render(float cx, float cz) const
{
	glPushAttrib(GL_ENABLE_BIT | GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT | GL_CURRENT_BIT | GL_POINT_BIT);
	glDisable(GL_LIGHTING); glDisable(GL_TEXTURE_2D);
	glEnable(GL_BLEND); glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA); glDepthMask(GL_FALSE);
	glEnable(GL_POINT_SMOOTH); glPointSize(5.0f);
	glColor4f(0.85f, 0.97f, 1.0f, 0.65f);
	glBegin(GL_POINTS);
	for (int i = 0; i < 160; i++)
	{
		float t = fmodf(time * (0.05f + 0.07f * Rand01(i * 3 + 1)) + Rand01(i * 3 + 2), 1.0f);      // دورة الصعود 0..1
		float x = Wrap(Rand01(i * 3 + 3) * 80.0f, cx) + 0.4f * sinf(time * 1.3f + i);
		float z = Wrap(Rand01(i * 7 + 5) * 80.0f, cz) + 0.4f * cosf(time * 1.1f + i);
		glVertex3f(x, -3.0f + t * 50.0f, z);
	}
	glEnd();
	glPopAttrib();
}

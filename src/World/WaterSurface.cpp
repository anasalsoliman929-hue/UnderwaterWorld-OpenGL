#include "Common.h"
#include "World/WaterSurface.h"
#include "Core/DrawUtils.h"

void WaterSurface::Render(float cx, float cz) const
{
	const float Y = 48.0f, S = 8.0f;
	const int N = 50;
	float ox = floorf(cx / S) * S - N * S * 0.5f, oz = floorf(cz / S) * S - N * S * 0.5f;     // نثبّت الشبكة على مضاعفات S فلا "تسبح" الأمواج
	glPushAttrib(GL_ENABLE_BIT | GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT | GL_CURRENT_BIT);
	glDisable(GL_LIGHTING); glDisable(GL_TEXTURE_2D);
	glEnable(GL_BLEND); glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA); glDepthMask(GL_FALSE);
	for (int i = 0; i < N; i++)
	{
		glBegin(GL_QUAD_STRIP);
		for (int j = 0; j <= N; j++)
			for (int k = 0; k < 2; k++)
			{
				float x = ox + (i + k) * S, z = oz + j * S, w = Wave(x, z), b = 0.75f + 0.5f * w;   // القمم أسطع
				glColor4f(0.45f * b, 0.80f * b, 0.95f * b, 0.55f);
				glVertex3f(x, Y + w * 1.5f, z);
			}
		glEnd();
	}
	glPopAttrib();
}

float WaterSurface::Wave(float x, float z) const
{
	return 0.5f * sinf(x * 0.15f + time * 1.1f) + 0.35f * sinf(z * 0.2f - time * 0.9f) + 0.25f * sinf((x + z) * 0.3f + time * 1.7f);
}

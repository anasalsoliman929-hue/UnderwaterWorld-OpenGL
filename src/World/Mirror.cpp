#include "Common.h"
#include "World/Mirror.h"
#include "Core/DrawUtils.h"

void Mirror::Init(float x, float y, float z, float yawDeg, float width, float height)
{
	cx = x; cy = y; cz = z; yaw = yawDeg; w = width; h = height;
	SetPlane(x, y, z, sinf(yaw * DEG2RAD), 0, cosf(yaw * DEG2RAD));

	glass.Begin();
	glPushMatrix(); glTranslatef(cx, cy, cz); glRotatef(yaw, 0, 1, 0);
	glBegin(GL_QUADS); glNormal3f(0, 0, 1);
	glVertex3f(-w / 2, -h / 2, 0); glVertex3f(w / 2, -h / 2, 0); glVertex3f(w / 2, h / 2, 0); glVertex3f(-w / 2, h / 2, 0);
	glEnd();
	glPopMatrix();
	glass.End();

	frame.Begin();                                                   // إطار ذهبي بأصداف على الزوايا
	{ Material m(1, 1, 1, 1, 0.6f, 40.0f); m.Apply(); }
	glPushMatrix(); glTranslatef(cx, cy, cz); glRotatef(yaw, 0, 1, 0);
	const float t = 0.13f, r = 0.86f, g = 0.68f, b = 0.26f;
	BoxMM(-w / 2 - t, -h / 2 - t, -0.10f, -w / 2, h / 2 + t, 0.06f, r, g, b); BoxMM(w / 2, -h / 2 - t, -0.10f, w / 2 + t, h / 2 + t, 0.06f, r, g, b);
	BoxMM(-w / 2, h / 2, -0.10f, w / 2, h / 2 + t, 0.06f, r, g, b);           BoxMM(-w / 2, -h / 2 - t, -0.10f, w / 2, -h / 2, 0.06f, r, g, b);
	for (int s = 0; s < 4; s++) Ellipsoid(((s & 1) ? 1 : -1) * (w / 2 + t / 2), ((s & 2) ? 1 : -1) * (h / 2 + t / 2), 0.05f, 0.15f, 0.15f, 0.06f, 0.95f, 0.55f, 0.50f);
	glPopMatrix();
	Matte();
	frame.End();
}

bool Mirror::SeenFrom(float x, float y, float z) const
{
	float dx = x - cx, dz = z - cz, d = Side(x, y, z);
	return d > 0.05f && dx * dx + dz * dz < 12.0f * 12.0f;
}

void Mirror::RenderTint() const
{
	glPushAttrib(GL_ENABLE_BIT | GL_DEPTH_BUFFER_BIT | GL_CURRENT_BIT);
	glDisable(GL_LIGHTING); glDisable(GL_TEXTURE_2D);
	glDepthFunc(GL_LEQUAL);
	glColor4f(0.70f, 0.90f, 1.0f, 0.08f);
	glass.Call();
	glPushMatrix(); glTranslatef(cx, cy, cz + 0.0f); glRotatef(yaw, 0, 1, 0);
	glBegin(GL_QUADS);                                               // لمعتان مائلتان
	for (int k = 0; k < 2; k++)
	{
		float x0 = -w * 0.32f + 0.38f * k, wd = k ? 0.07f : 0.20f, sl = h * 0.35f;
		glColor4f(1, 1, 1, 0.10f); glVertex3f(x0, -h * 0.42f, 0.004f); glVertex3f(x0 + wd, -h * 0.42f, 0.004f);
		glColor4f(1, 1, 1, 0.02f); glVertex3f(x0 + wd + sl, h * 0.42f, 0.004f); glVertex3f(x0 + sl, h * 0.42f, 0.004f);
	}
	glEnd();
	glPopMatrix();
	glPopAttrib();
}

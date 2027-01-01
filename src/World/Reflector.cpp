#include "Common.h"
#include "World/Reflector.h"

void Reflector::Begin() const
{
	glPushAttrib(GL_ENABLE_BIT | GL_STENCIL_BUFFER_BIT | GL_DEPTH_BUFFER_BIT | GL_COLOR_BUFFER_BIT | GL_CURRENT_BIT | GL_POLYGON_BIT | GL_VIEWPORT_BIT);
	glDisable(GL_LIGHTING); glDisable(GL_TEXTURE_2D); glDisable(GL_BLEND);

	// 1) القناع: 1 حيث يظهر السطح ولا يحجبه شيء
	glEnable(GL_STENCIL_TEST);
	glStencilFunc(GL_ALWAYS, 1, 0xFF); glStencilOp(GL_KEEP, GL_KEEP, GL_REPLACE);
	glColorMask(GL_FALSE, GL_FALSE, GL_FALSE, GL_FALSE); glDepthMask(GL_FALSE);
	DrawShape();

	// 2) داخل القناع: عمق = أبعد قيمة ، حتى يُرسم المشهد المنعكس فوقه
	glStencilFunc(GL_EQUAL, 1, 0xFF); glStencilOp(GL_KEEP, GL_KEEP, GL_KEEP);
	glDepthMask(GL_TRUE); glDepthFunc(GL_ALWAYS); glDepthRange(1, 1);
	DrawShape();
	glDepthRange(0, 1); glDepthFunc(GL_LESS);
	glColorMask(GL_TRUE, GL_TRUE, GL_TRUE, GL_TRUE);
	glEnable(GL_LIGHTING);

	// 3) مصفوفة الانعكاس حول المستوى n.p = d :   p' = p - 2 (n.p - d) n
	float d = nx * px + ny * py + nz * pz;
	const float m[16] = { 1 - 2 * nx * nx, -2 * ny * nx, -2 * nz * nx, 0,
	                      -2 * nx * ny, 1 - 2 * ny * ny, -2 * nz * ny, 0,
	                      -2 * nx * nz, -2 * ny * nz, 1 - 2 * nz * nz, 0,
	                      2 * d * nx, 2 * d * ny, 2 * d * nz, 1 };
	glPushMatrix();
	glMultMatrixf(m);
	const double plane[4] = {nx, ny, nz, -d + 0.01};                 // يبقى ما هو أمام السطح فقط
	glClipPlane(GL_CLIP_PLANE1, plane); glEnable(GL_CLIP_PLANE1);
	glFrontFace(GL_CW);                                              // الانعكاس يقلب ترتيب الرؤوس (مهم للإضاءة على الوجهين)
}

void Reflector::End() const
{
	glPopMatrix();
	glDisable(GL_CLIP_PLANE1); glFrontFace(GL_CCW);
	glDisable(GL_LIGHTING); glDisable(GL_TEXTURE_2D);
	glEnable(GL_STENCIL_TEST); glStencilFunc(GL_EQUAL, 1, 0xFF); glStencilOp(GL_KEEP, GL_KEEP, GL_ZERO);      // نعيد القناع صفراً
	glColorMask(GL_FALSE, GL_FALSE, GL_FALSE, GL_FALSE); glDepthMask(GL_TRUE); glDepthFunc(GL_ALWAYS);
	DrawShape();                                                     // عمق السطح نفسه: ما خلفه يبقى مخفياً
	glPopAttrib();
}

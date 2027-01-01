#include "Common.h"
#include "Light.h"

Light::Light() : type(POINT), enabled(false), cutoff(45), exponent(20), attConst(1), attLinear(0), attQuad(0)
{
	pos[0] = pos[1] = pos[2] = 0; dir[0] = 0; dir[1] = -1; dir[2] = 0;
	ambient[0] = ambient[1] = ambient[2] = 0;
	diffuse[0] = diffuse[1] = diffuse[2] = 1;
	specular[0] = specular[1] = specular[2] = 1;
}

void Light::Apply(int id) const
{
	GLenum L = GL_LIGHT0 + id;
	if (!enabled) { glDisable(L); return; }
	glEnable(L);
	GLfloat a[] = {ambient[0], ambient[1], ambient[2], 1}, d[] = {diffuse[0], diffuse[1], diffuse[2], 1}, s[] = {specular[0], specular[1], specular[2], 1};
	glLightfv(L, GL_AMBIENT, a); glLightfv(L, GL_DIFFUSE, d); glLightfv(L, GL_SPECULAR, s);
	if (type == DIRECTIONAL)
	{
		GLfloat p[] = {-dir[0], -dir[1], -dir[2], 0};            // w=0 : اتجاه ، والاتجاه هو نحو المصدر
		glLightfv(L, GL_POSITION, p);
		glLightf(L, GL_SPOT_CUTOFF, 180);
	}
	else
	{
		GLfloat p[] = {pos[0], pos[1], pos[2], 1};
		glLightfv(L, GL_POSITION, p);
		glLightf(L, GL_CONSTANT_ATTENUATION, attConst);
		glLightf(L, GL_LINEAR_ATTENUATION, attLinear);
		glLightf(L, GL_QUADRATIC_ATTENUATION, attQuad);
		if (type == SPOT)
		{
			GLfloat sd[] = {dir[0], dir[1], dir[2]};
			glLightfv(L, GL_SPOT_DIRECTION, sd);
			glLightf(L, GL_SPOT_CUTOFF, cutoff);
			glLightf(L, GL_SPOT_EXPONENT, exponent);
		}
		else glLightf(L, GL_SPOT_CUTOFF, 180);
	}
}

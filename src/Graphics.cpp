#include "Common.h"
#include "Graphics.h"

namespace Gfx
{
	void SetupDefaultState()
	{
		glEnable(GL_DEPTH_TEST);
		glShadeModel(GL_SMOOTH);
		glEnable(GL_NORMALIZE);
		glEnable(GL_LIGHTING);
		glEnable(GL_COLOR_MATERIAL);
		glColorMaterial(GL_FRONT_AND_BACK, GL_AMBIENT_AND_DIFFUSE);
		glLightModeli(GL_LIGHT_MODEL_TWO_SIDE, GL_TRUE);
		glHint(GL_PERSPECTIVE_CORRECTION_HINT, GL_NICEST);
		glPixelStorei(GL_UNPACK_ALIGNMENT, 1);
		GLfloat amb[] = {0.25f, 0.3f, 0.35f, 1.0f};
		glLightModelfv(GL_LIGHT_MODEL_AMBIENT, amb);
	}

	void SetFogParams(float r, float g, float b, float density)
	{
		GLfloat c[] = {r, g, b, 1.0f};
		glClearColor(r, g, b, 1.0f);
		glFogi(GL_FOG_MODE, GL_EXP2);
		glFogfv(GL_FOG_COLOR, c);
		glFogf(GL_FOG_DENSITY, density);
		glHint(GL_FOG_HINT, GL_NICEST);
	}

	void SetUnderwaterFog(float r, float g, float b, float density)
	{
		SetFogParams(r, g, b, density);
		glEnable(GL_FOG);
	}

	void EnableFog(bool on) { if (on) glEnable(GL_FOG); else glDisable(GL_FOG); }

	void BeginTransparent()
	{
		glEnable(GL_BLEND);
		glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
		glDepthMask(GL_FALSE);          // الأجسام الشفافة لا تكتب في الـ depth
	}

	void EndTransparent()
	{
		glDepthMask(GL_TRUE);
		glDisable(GL_BLEND);
	}

	void DrawCube(float size)
	{
		float h = size / 2;
		glBegin(GL_QUADS);
			glNormal3f(0, 0, 1);  glTexCoord2f(0,0); glVertex3f(-h,-h, h); glTexCoord2f(1,0); glVertex3f( h,-h, h); glTexCoord2f(1,1); glVertex3f( h, h, h); glTexCoord2f(0,1); glVertex3f(-h, h, h);
			glNormal3f(0, 0,-1);  glTexCoord2f(0,0); glVertex3f( h,-h,-h); glTexCoord2f(1,0); glVertex3f(-h,-h,-h); glTexCoord2f(1,1); glVertex3f(-h, h,-h); glTexCoord2f(0,1); glVertex3f( h, h,-h);
			glNormal3f(1, 0, 0);  glTexCoord2f(0,0); glVertex3f( h,-h, h); glTexCoord2f(1,0); glVertex3f( h,-h,-h); glTexCoord2f(1,1); glVertex3f( h, h,-h); glTexCoord2f(0,1); glVertex3f( h, h, h);
			glNormal3f(-1,0, 0);  glTexCoord2f(0,0); glVertex3f(-h,-h,-h); glTexCoord2f(1,0); glVertex3f(-h,-h, h); glTexCoord2f(1,1); glVertex3f(-h, h, h); glTexCoord2f(0,1); glVertex3f(-h, h,-h);
			glNormal3f(0, 1, 0);  glTexCoord2f(0,0); glVertex3f(-h, h, h); glTexCoord2f(1,0); glVertex3f( h, h, h); glTexCoord2f(1,1); glVertex3f( h, h,-h); glTexCoord2f(0,1); glVertex3f(-h, h,-h);
			glNormal3f(0,-1, 0);  glTexCoord2f(0,0); glVertex3f(-h,-h,-h); glTexCoord2f(1,0); glVertex3f( h,-h,-h); glTexCoord2f(1,1); glVertex3f( h,-h, h); glTexCoord2f(0,1); glVertex3f(-h,-h, h);
		glEnd();
	}
}

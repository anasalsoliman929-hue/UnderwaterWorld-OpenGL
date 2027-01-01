#include "Common.h"
#include "Core/DrawUtils.h"

GLUquadric* Quad()
{
	static GLUquadric* q = NULL;
	if (!q) { q = gluNewQuadric(); gluQuadricNormals(q, GLU_SMOOTH); }
	return q;
}

void Box(float cx, float cy, float cz, float sx, float sy, float sz, float r, float g, float b)
{
	glColor3f(r, g, b);
	glPushMatrix(); glTranslatef(cx, cy, cz); glScalef(sx, sy, sz); Gfx::DrawCube(1.0f); glPopMatrix();
}
void BoxMM(float x0, float y0, float z0, float x1, float y1, float z1, float r, float g, float b)
{
	Box((x0 + x1) / 2, (y0 + y1) / 2, (z0 + z1) / 2, x1 - x0, y1 - y0, z1 - z0, r, g, b);
}
void Cyl(float cx, float y, float cz, float rad, float h, float r, float g, float b)
{
	glColor3f(r, g, b);
	glPushMatrix(); glTranslatef(cx, y, cz); glRotatef(-90, 1, 0, 0);
	gluCylinder(Quad(), rad, rad, h, 16, 1);
	glTranslatef(0, 0, h); gluDisk(Quad(), 0, rad, 16, 1);
	glPopMatrix();
}
void Ball(float cx, float cy, float cz, float rad, float r, float g, float b)
{
	glColor3f(r, g, b);
	glPushMatrix(); glTranslatef(cx, cy, cz); gluSphere(Quad(), rad, 16, 12); glPopMatrix();
}
void Ellipsoid(float cx, float cy, float cz, float rx, float ry, float rz, float r, float g, float b)
{
	glColor3f(r, g, b);
	glPushMatrix(); glTranslatef(cx, cy, cz); glScalef(rx, ry, rz); gluSphere(Quad(), 1.0f, 16, 12); glPopMatrix();
}
void Tube(float x0, float y0, float z0, float x1, float y1, float z1, float r0, float r1, float r, float g, float b)
{
	float dx = x1 - x0, dy = y1 - y0, dz = z1 - z0, len = sqrtf(dx * dx + dy * dy + dz * dz);
	if (len < 1e-5f) return;
	glColor3f(r, g, b);
	glPushMatrix();
	glTranslatef(x0, y0, z0);
	glRotatef(atan2f(dx, dz) * RAD2DEG, 0, 1, 0);                       // gluCylinder تمتد على +z فنديرها نحو النقطة الثانية
	glRotatef(-asinf(Clamp(dy / len, -1.0f, 1.0f)) * RAD2DEG, 1, 0, 0);
	gluCylinder(Quad(), r0, r1, len, 12, 1);
	glPopMatrix();
}
void FlatDisc(float cx, float y, float cz, float rad, float r, float g, float b)
{
	glColor3f(r, g, b);
	glPushMatrix(); glTranslatef(cx, y, cz); glRotatef(-90, 1, 0, 0); gluDisk(Quad(), 0, rad, 48, 16); glPopMatrix();     // تقسيم دقيق حتى تُضاء الأرضيات جيداً بالإضاءة النقطية
}
void FillDisc(float r, int seg)
{
	glBegin(GL_TRIANGLE_FAN);
	glNormal3f(0, 0, 1); glVertex3f(0, 0, 0);
	for (int i = 0; i <= seg; i++) { float a = 2.0f * PI * i / seg; glVertex3f(r * cosf(a), r * sinf(a), 0); }
	glEnd();
}
void Torus(float R, float r, int seg, int sides, float r1, float g1, float b1, float r2, float g2, float b2)
{
	for (int i = 0; i < seg; i++)
	{
		if (i % 2) glColor3f(r2, g2, b2); else glColor3f(r1, g1, b1);
		glBegin(GL_QUAD_STRIP);
		for (int j = 0; j <= sides; j++)
			for (int k = 0; k < 2; k++)
			{
				float a = 2 * PI * (i + k) / seg, p = 2 * PI * j / sides;
				float cr = cosf(p), sr = sinf(p);
				glNormal3f(cr * cosf(a), cr * sinf(a), sr);
				glVertex3f((R + r * cr) * cosf(a), (R + r * cr) * sinf(a), r * sr);
			}
		glEnd();
	}
}
void ArchFan(float hw, float sh, float z)             // شكل مقوس (مستطيل + نصف دائرة)
{
	glNormal3f(0, 0, 1);
	glBegin(GL_TRIANGLE_FAN);
	glVertex3f(0, sh * 0.5f, z);
	glVertex3f(-hw, 0, z); glVertex3f(hw, 0, z); glVertex3f(hw, sh, z);
	for (int i = 1; i < 12; i++) { float a = PI * i / 12; glVertex3f(hw * cosf(a), sh + hw * sinf(a), z); }
	glVertex3f(-hw, sh, z); glVertex3f(-hw, 0, z);
	glEnd();
}
void GlowBall(float x, float y, float z, float rad, float glow)
{
	Material m(1.0f, 0.9f, 0.6f, 1, 0.1f, 10.0f);
	if (glow > 0.0f) m.SetEmission(0.9f * glow, 0.75f * glow, 0.4f * glow);
	m.Apply();
	glPushMatrix(); glTranslatef(x, y, z); gluSphere(Quad(), rad, 12, 10); glPopMatrix();
	Matte();
}
void Porthole(float x, float y, float z, float rad)
{
	glPushMatrix(); glTranslatef(x, y, z);
	glColor3f(0.04f, 0.09f, 0.14f); gluDisk(Quad(), 0, rad, 24, 1);
	glPushMatrix(); glTranslatef(0, 0, 0.03f); Torus(rad * 1.1f, rad * 0.16f, 24, 8, 0.72f, 0.62f, 0.36f, 0.72f, 0.62f, 0.36f); glPopMatrix();
	for (int k = 0; k < 8; k++) { float a = 2 * PI * k / 8; Ball(rad * 1.1f * cosf(a), rad * 1.1f * sinf(a), 0.03f + rad * 0.16f, 0.045f, 0.40f, 0.34f, 0.2f); }
	glPopMatrix();
}

// ---------------- الخامات ----------------
void PreloadTextures()
{
	const char* rep[] = {"wood_wall.bmp", "wood_floor.bmp", "wallpaper.bmp", "sand.bmp", "rock.bmp", "road.bmp", "pavement.bmp", "metal.bmp", "bark.bmp"};
	const char* clp[] = {"paint_ship.bmp", "paint_fish.bmp", "paint_dollar.bmp", "paint_jelly.bmp", "sign_street.tga"};
	for (size_t i = 0; i < sizeof(rep) / sizeof(rep[0]); i++) Tex(rep[i]);
	for (size_t i = 0; i < sizeof(clp) / sizeof(clp[0]); i++) TexClamp(clp[i]);
}
void TexGenOn(float sx, float sy, float sz, float tx, float ty, float tz)
{
	float ps[4] = {sx, sy, sz, 0}, pt[4] = {tx, ty, tz, 0};
	glEnable(GL_TEXTURE_GEN_S); glEnable(GL_TEXTURE_GEN_T);
	glTexGeni(GL_S, GL_TEXTURE_GEN_MODE, GL_OBJECT_LINEAR); glTexGeni(GL_T, GL_TEXTURE_GEN_MODE, GL_OBJECT_LINEAR);
	glTexGenfv(GL_S, GL_OBJECT_PLANE, ps); glTexGenfv(GL_T, GL_OBJECT_PLANE, pt);
}

// ---------------- أشكال مُخامَّتة ----------------
void TBox(float x0, float y0, float z0, float x1, float y1, float z1, float ts, float r, float g, float b)
{
	float a0 = x0 / ts, a1 = x1 / ts, b0 = y0 / ts, b1 = y1 / ts, c0 = z0 / ts, c1 = z1 / ts;
	glColor3f(r, g, b);
	glBegin(GL_QUADS);
	glNormal3f(0, 0, 1);  glTexCoord2f(a0, b0); glVertex3f(x0, y0, z1); glTexCoord2f(a1, b0); glVertex3f(x1, y0, z1); glTexCoord2f(a1, b1); glVertex3f(x1, y1, z1); glTexCoord2f(a0, b1); glVertex3f(x0, y1, z1);
	glNormal3f(0, 0, -1); glTexCoord2f(a1, b0); glVertex3f(x1, y0, z0); glTexCoord2f(a0, b0); glVertex3f(x0, y0, z0); glTexCoord2f(a0, b1); glVertex3f(x0, y1, z0); glTexCoord2f(a1, b1); glVertex3f(x1, y1, z0);
	glNormal3f(1, 0, 0);  glTexCoord2f(c1, b0); glVertex3f(x1, y0, z1); glTexCoord2f(c0, b0); glVertex3f(x1, y0, z0); glTexCoord2f(c0, b1); glVertex3f(x1, y1, z0); glTexCoord2f(c1, b1); glVertex3f(x1, y1, z1);
	glNormal3f(-1, 0, 0); glTexCoord2f(c0, b0); glVertex3f(x0, y0, z0); glTexCoord2f(c1, b0); glVertex3f(x0, y0, z1); glTexCoord2f(c1, b1); glVertex3f(x0, y1, z1); glTexCoord2f(c0, b1); glVertex3f(x0, y1, z0);
	glNormal3f(0, 1, 0);  glTexCoord2f(a0, c1); glVertex3f(x0, y1, z1); glTexCoord2f(a1, c1); glVertex3f(x1, y1, z1); glTexCoord2f(a1, c0); glVertex3f(x1, y1, z0); glTexCoord2f(a0, c0); glVertex3f(x0, y1, z0);
	glNormal3f(0, -1, 0); glTexCoord2f(a0, c0); glVertex3f(x0, y0, z0); glTexCoord2f(a1, c0); glVertex3f(x1, y0, z0); glTexCoord2f(a1, c1); glVertex3f(x1, y0, z1); glTexCoord2f(a0, c1); glVertex3f(x0, y0, z1);
	glEnd();
}
void TFloor(float x0, float z0, float x1, float z1, float y, bool up, float ts, float r, float g, float b)
{
	int nx = (int)ceilf(x1 - x0), nz = (int)ceilf(z1 - z0);                 // خلية لكل متر تقريباً
	float sx = (x1 - x0) / nx, sz = (z1 - z0) / nz;
	glColor3f(r, g, b);
	glNormal3f(0, up ? 1.0f : -1.0f, 0);
	glBegin(GL_QUADS);
	for (int i = 0; i < nx; i++)
		for (int j = 0; j < nz; j++)
		{
			float a0 = x0 + i * sx, a1 = a0 + sx, b0 = z0 + j * sz, b1 = b0 + sz;
			glTexCoord2f(a0 / ts, b1 / ts); glVertex3f(a0, y, b1); glTexCoord2f(a1 / ts, b1 / ts); glVertex3f(a1, y, b1);
			glTexCoord2f(a1 / ts, b0 / ts); glVertex3f(a1, y, b0); glTexCoord2f(a0 / ts, b0 / ts); glVertex3f(a0, y, b0);
		}
	glEnd();
}
void TaperBox(float x0, float y0, float z0, float hx0, float hz0, float x1, float y1, float z1, float hx1, float hz1, float ts, float r, float g, float b)
{
	const float sx[4] = {-1, 1, 1, -1}, sz[4] = {1, 1, -1, -1};
	float p[2][4][3];
	for (int k = 0; k < 4; k++)
	{
		p[0][k][0] = x0 + hx0 * sx[k]; p[0][k][1] = y0; p[0][k][2] = z0 + hz0 * sz[k];
		p[1][k][0] = x1 + hx1 * sx[k]; p[1][k][1] = y1; p[1][k][2] = z1 + hz1 * sz[k];
	}
	glColor3f(r, g, b);
	glBegin(GL_QUADS);
	for (int k = 0; k < 4; k++)                                             // الجوانب الأربعة (Normal = الضرب المتجهي للقطرين)
	{
		const float *a = p[0][k], *c = p[0][(k + 1) % 4], *d = p[1][(k + 1) % 4], *e = p[1][k];
		float ux = d[0] - a[0], uy = d[1] - a[1], uz = d[2] - a[2], vx = e[0] - c[0], vy = e[1] - c[1], vz = e[2] - c[2];
		glNormal3f(uy * vz - uz * vy, uz * vx - ux * vz, ux * vy - uy * vx);
		int h = (k % 2 == 0) ? 0 : 2;                                       // المحور الأفقي للنسيج: x للأمام والخلف ، z للجانبين
		glTexCoord2f(a[h] / ts, a[1] / ts); glVertex3fv(a); glTexCoord2f(c[h] / ts, c[1] / ts); glVertex3fv(c);
		glTexCoord2f(d[h] / ts, d[1] / ts); glVertex3fv(d); glTexCoord2f(e[h] / ts, e[1] / ts); glVertex3fv(e);
	}
	glNormal3f(0, 1, 0);  for (int k = 0; k < 4; k++) { glTexCoord2f(p[1][k][0] / ts, p[1][k][2] / ts); glVertex3fv(p[1][k]); }
	glNormal3f(0, -1, 0); for (int k = 3; k >= 0; k--) { glTexCoord2f(p[0][k][0] / ts, p[0][k][2] / ts); glVertex3fv(p[0][k]); }
	glEnd();
}
void Picture(GLuint tex, float w, float h)
{
	NoTex(); Matte();
	const float f = 0.09f, fr = 0.32f, fg = 0.20f, fb = 0.09f;
	Box(0, (h + f) / 2, 0, w + 2 * f, f, 0.10f, fr, fg, fb);
	Box(0, -(h + f) / 2, 0, w + 2 * f, f, 0.10f, fr, fg, fb);
	Box(-(w + f) / 2, 0, 0, f, h, 0.10f, fr, fg, fb);
	Box((w + f) / 2, 0, 0, f, h, 0.10f, fr, fg, fb);
	UseTex(tex); glColor3f(1, 1, 1);
	glBegin(GL_QUADS);
	glNormal3f(0, 0, 1);
	glTexCoord2f(0, 0); glVertex3f(-w / 2, -h / 2, 0.045f); glTexCoord2f(1, 0); glVertex3f(w / 2, -h / 2, 0.045f);
	glTexCoord2f(1, 1); glVertex3f(w / 2, h / 2, 0.045f);   glTexCoord2f(0, 1); glVertex3f(-w / 2, h / 2, 0.045f);
	glEnd();
	NoTex();
}
void SignQuad(GLuint tex, float x0, float y0, float x1, float y1, float z)
{
	UseTex(tex);
	glEnable(GL_ALPHA_TEST); glAlphaFunc(GL_GREATER, 0.5f);
	glColor3f(1, 1, 1);
	glBegin(GL_QUADS);
	glNormal3f(0, 0, 1);
	glTexCoord2f(0, 0); glVertex3f(x0, y0, z); glTexCoord2f(1, 0); glVertex3f(x1, y0, z);
	glTexCoord2f(1, 1); glVertex3f(x1, y1, z); glTexCoord2f(0, 1); glVertex3f(x0, y1, z);
	glEnd();
	glDisable(GL_ALPHA_TEST); NoTex();
}

// ---------------- ظلال التلامس ----------------
void SoftDisc(float cx, float y, float cz, float r0, float r, float a)
{
	glDisable(GL_LIGHTING); glDisable(GL_TEXTURE_2D);
	glBegin(GL_TRIANGLE_FAN);
	glColor4f(0, 0, 0, a); glVertex3f(cx, y, cz);
	for (int i = 0; i <= 24; i++) { float t = 2 * PI * i / 24; glVertex3f(cx + r0 * cosf(t), y, cz + r0 * sinf(t)); }
	glEnd();
	glBegin(GL_QUAD_STRIP);
	for (int i = 0; i <= 24; i++)
	{
		float t = 2 * PI * i / 24, c = cosf(t), s = sinf(t);
		glColor4f(0, 0, 0, a); glVertex3f(cx + r0 * c, y, cz + r0 * s);
		glColor4f(0, 0, 0, 0); glVertex3f(cx + r * c, y, cz + r * s);
	}
	glEnd();
	glEnable(GL_LIGHTING);
}
void SoftRect(float x0, float z0, float x1, float z1, float y, float m, float a)
{
	glDisable(GL_LIGHTING); glDisable(GL_TEXTURE_2D);
	const float px[5] = {x0, x1, x1, x0, x0}, pz[5] = {z0, z0, z1, z1, z0};
	const float dx[5] = {-1, 1, 1, -1, -1}, dz[5] = {-1, -1, 1, 1, -1};
	glBegin(GL_QUAD_STRIP);
	for (int i = 0; i < 5; i++)
	{
		glColor4f(0, 0, 0, a); glVertex3f(px[i], y, pz[i]);
		glColor4f(0, 0, 0, 0); glVertex3f(px[i] + dx[i] * m, y, pz[i] + dz[i] * m);
	}
	glEnd();
	glEnable(GL_LIGHTING);
}

#include "Common.h"
#include "World/Lake.h"
#include "Core/DrawUtils.h"

const float Lake::CX = -40.0f;
const float Lake::CZ = 55.0f;
const float Lake::LEVEL = -0.45f;
const float Lake::PIER_HW = 2.25f;
static const float AX = 21.0f, AZ = 15.5f, DEPTH = 3.6f;             // نصفا القطرين والعمق
enum { SEG = 72 };                                                   // قطع محيط الضفة

float Lake::Edge(float x, float z)
{
	float dx = (x - CX) / AX, dz = (z - CZ) / AZ;
	return sqrtf(dx * dx + dz * dz) * Wobble(atan2f(dz, dx));
}
float Lake::Bed(float x, float z)
{
	if (fabsf(x - CX) > AX * 1.1f || fabsf(z - CZ) > AZ * 1.1f) return 0.0f;      // بعيد: لا حساب
	return -DEPTH * Smooth01((1.0f - Edge(x, z)) / 0.24f);
}
void Lake::Shore(float a, float q, float& x, float& z)
{
	float r = q / Wobble(a);
	x = CX + AX * r * cosf(a); z = CZ + AZ * r * sinf(a);
}

void Lake::Init(World& world)
{
	SetPlane(CX, LEVEL, CZ, 0, 1, 0);
	BuildBank(world);
	if (!gateOpen) BuildGate(world);

	surface.Begin();                                                 // سطح الماء: حلقات من المركز إلى الضفة
	glNormal3f(0, 1, 0);
	for (int k = 0; k < 8; k++)
	{
		glBegin(GL_QUAD_STRIP);
		for (int i = 0; i <= SEG; i++)
			for (int s = 0; s < 2; s++) { float x, z; Shore(2 * PI * i / SEG, 1.02f * (k + s) / 8.0f, x, z); glVertex3f(x, LEVEL, z); }
		glEnd();
	}
	surface.End();

	ring.Begin();                                                    // زبد أبيض على خط الشاطئ
	glBegin(GL_QUAD_STRIP);
	for (int i = 0; i <= SEG; i++)
		for (int s = 0; s < 2; s++) { float x, z; Shore(2 * PI * i / SEG, s ? 0.985f : 0.90f, x, z); glColor4f(0.95f, 1.0f, 1.0f, s ? 0.45f : 0.0f); glVertex3f(x, LEVEL + 0.02f, z); }
	glEnd();
	ring.End();
}

// الضفة: مقطع (داخل الماء ، حافة الجرف ، سطحه ، سفحه الخارجي) يدور مع الشاطئ بارتفاع ونتوءات عشوائية ثابتة ،
// وصندوق تصادم لكل قطعة. فتحة واحدة فقط شمالاً يدخل منها الرصيف
void Lake::BuildBank(World& world)
{
	const float q[5] = {0.900f, 0.975f, 1.015f, 1.075f, 1.150f}, hy[5] = {-1.6f, -0.1f, 1.0f, 0.95f, -0.15f};
	bank.Begin();
	Material m(1, 1, 1, 1, 0.05f, 8.0f); m.Apply();
	static float P[SEG + 1][5][3];
	for (int i = 0; i <= SEG; i++)
	{
		int n = i % SEG;
		float a = 2 * PI * n / SEG, sx, sz;
		Shore(a, 1.0f, sx, sz);
		float gap = sz < CZ ? Smooth01((fabsf(sx - CX) - PIER_HW) / 3.0f) : 1.0f;      // ينخفض الجرف عند مدخل الرصيف
		float tall = (0.75f + 0.75f * Rand01(n * 7 + 3)) * (0.35f + 0.65f * gap);
		for (int k = 0; k < 5; k++)
		{
			float jag = (k == 0 || k == 4) ? 0.0f : 0.022f * (Rand01(n * 13 + k * 5) - 0.5f);
			Shore(a, q[k] + jag, P[i][k][0], P[i][k][2]);
			P[i][k][1] = hy[k] > 0 ? hy[k] * tall + 0.18f * Rand01(n * 3 + k) : hy[k];
			if (k > 0 && sz < CZ && fabsf(P[i][k][0] - CX) < PIER_HW) P[i][k][1] = MinF(P[i][k][1], 0.02f);     // لا صخر تحت الرصيف
		}
	}
	glBegin(GL_QUADS);
	for (int i = 0; i < SEG; i++)
		for (int k = 0; k < 4; k++)
		{
			const float *a = P[i][k], *b = P[i + 1][k], *c = P[i + 1][k + 1], *d = P[i][k + 1];
			float ux = c[0] - a[0], uy = c[1] - a[1], uz = c[2] - a[2], vx = d[0] - b[0], vy = d[1] - b[1], vz = d[2] - b[2];
			float nx = uy * vz - uz * vy, ny = uz * vx - ux * vz, nz = ux * vy - uy * vx;
			if (ny < 0) { nx = -nx; ny = -ny; nz = -nz; }
			float sh = 0.86f + 0.24f * Rand01(i * 17 + k * 5);
			glColor3f(sh, 0.88f * sh, 0.70f * sh);                    // حجر رملي
			glNormal3f(nx, ny, nz);
			glVertex3fv(a); glVertex3fv(b); glVertex3fv(c); glVertex3fv(d);
		}
	glEnd();
	bank.End();

	for (int i = 0; i < SEG; i++)
	{
		float x0 = 1e9f, z0 = 1e9f, x1 = -1e9f, z1 = -1e9f;
		for (int e = 0; e < 2; e++) for (int k = 1; k < 4; k++)
		{
			float px, pz; Shore(2 * PI * (i + e) / SEG, q[k], px, pz);
			x0 = MinF(x0, px); x1 = MaxF(x1, px); z0 = MinF(z0, pz); z1 = MaxF(z1, pz);
		}
		if ((z0 + z1) / 2 < CZ)                                       // عند المدخل: يتوقف الجرف على حافتي الرصيف تماماً
		{
			if ((x0 + x1) / 2 < CX) x1 = MinF(x1, CX - PIER_HW); else x0 = MaxF(x0, CX + PIER_HW);
			if (x0 >= x1) continue;
		}
		world.AddBox(x0, -4.0f, z0, x1, 1.7f, z1);
	}
}

void Lake::BuildGate(World& world)
{
	const float z = CZ - 1.09f * AZ;
	gate.Begin();
	Matte();
	for (int k = -2; k <= 2; k++) { Cyl(CX + 1.1f * k, -0.3f, z, 0.13f, 1.6f, 0.42f, 0.28f, 0.16f); Cyl(CX + 1.1f * k, 1.3f, z, 0.15f, 0.10f, 0.93f, 0.92f, 0.86f); }
	for (int k = 0; k < 2; k++) Tube(CX - 2.2f, 0.55f + 0.5f * k, z, CX + 2.2f, 0.55f + 0.5f * k, z, 0.05f, 0.05f, 0.84f, 0.74f, 0.50f);
	gate.End();
	world.AddBox(CX - PIER_HW - 0.2f, -4.0f, z - 0.15f, CX + PIER_HW + 0.2f, 1.7f, CZ - 0.95f * AZ);
}

void Lake::RenderBank() const
{
	UseTex(Tex("rock.bmp")); TexGenOn(0.22f, 0.1f, 0, 0, 0.12f, 0.22f);
	bank.Call();
	TexGenOff(); NoTex();
	gate.Call();
	Matte();
}

void Lake::RenderWater(GLuint ripples) const
{
	glPushAttrib(GL_ENABLE_BIT | GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT | GL_CURRENT_BIT | GL_TEXTURE_BIT);
	glDisable(GL_LIGHTING); glDisable(GL_TEXTURE_2D);
	glEnable(GL_BLEND); glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA); glDepthMask(GL_FALSE); glDepthFunc(GL_LEQUAL);
	glColor4f(0.05f, 0.42f, 0.68f, 0.50f);                           // لون الماء فوق القاع والانعكاس
	surface.Call();
	glBlendFunc(GL_SRC_ALPHA, GL_ONE);                               // لمعان يتحرك باتجاهين
	UseTex(ripples);
	glMatrixMode(GL_TEXTURE); glPushMatrix();
	for (int k = 0; k < 2; k++)
	{
		glLoadIdentity(); glTranslatef(time * (k ? -0.030f : 0.025f), time * (k ? 0.020f : 0.028f), 0);
		TexGenOn(k ? 0.13f : 0.21f, 0, 0, 0, 0, k ? 0.13f : 0.21f);
		glColor4f(0.8f, 1.0f, 1.0f, 0.75f);
		surface.Call();
	}
	glLoadIdentity(); glPopMatrix(); glMatrixMode(GL_MODELVIEW);
	TexGenOff(); NoTex();
	glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
	ring.Call();
	glPopAttrib();
}

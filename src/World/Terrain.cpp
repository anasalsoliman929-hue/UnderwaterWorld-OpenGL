#include "Common.h"
#include "World/Terrain.h"
#include "World/Lake.h"

// ---------- الصخور المتناثرة: سطح دوران بتشويه ثابت ----------
enum { ROCK_SL = 20, ROCK_ST = 12 };

static inline void RockPoint(int j, int i, float rr, float hh, float seed, float* p)
{
	float t = (float)j / ROCK_ST, th = 2.0f * PI * i / ROCK_SL;
	float s4 = 1.0f - t * t * t * t;
	float r = rr * powf(s4 < 0 ? 0 : s4, 0.25f);
	float d = th; if (d > PI) d -= 2.0f * PI;
	float k = Clamp((fabsf(d) - 0.25f) / 0.6f, 0.0f, 1.0f);       // 0 عند الواجهة (حتى يلتصق الباب بالسطح)
	float lump = k * (0.09f * sinf(5.0f * th + seed + 3.0f * t) + 0.06f * sinf(9.0f * th - 2.0f * seed + 5.0f * t));
	r *= 1.0f + lump + k * 0.07f * (Rand01((i % ROCK_SL) * 97 + j * 13 + (int)(seed * 37.0f)) - 0.5f);   // اضطراب عشوائي ثابت
	p[0] = r * sinf(th);
	p[1] = hh * t - 0.3f + 0.25f * k * sinf(7.0f * th + seed) * (1.0f - t);   // القاعدة تغوص في الأرض
	p[2] = r * cosf(th);
}

static inline void EmitRock(float rr, float hh, float seed)
{
	float P[ROCK_ST + 1][ROCK_SL + 1][3];
	for (int j = 0; j <= ROCK_ST; j++) for (int i = 0; i <= ROCK_SL; i++) RockPoint(j, i, rr, hh, seed, P[j][i]);
	glBegin(GL_QUADS);
	for (int j = 0; j < ROCK_ST; j++)
		for (int i = 0; i < ROCK_SL; i++)
		{
			const float *a = P[j][i], *b = P[j][i + 1], *c = P[j + 1][i + 1], *d = P[j + 1][i];
			float ux = c[0] - a[0], uy = c[1] - a[1], uz = c[2] - a[2], vx = d[0] - b[0], vy = d[1] - b[1], vz = d[2] - b[2];
			float nx = uy * vz - uz * vy, ny = uz * vx - ux * vz, nz = ux * vy - uy * vx;
			float cx = (a[0] + b[0] + c[0] + d[0]) * 0.25f, cy = (a[1] + b[1] + c[1] + d[1]) * 0.25f, cz = (a[2] + b[2] + c[2] + d[2]) * 0.25f;
			if (nx * cx + ny * (cy - 0.2f * hh) + nz * cz < 0) { nx = -nx; ny = -ny; nz = -nz; }   // للخارج دائماً
			if (nx * nx + ny * ny + nz * nz < 1e-10f) { nx = 0; ny = 1; nz = 0; }
			float sh = 0.72f + 0.28f * Rand01(i * 97 + j * 13 + (int)(seed * 37.0f) + 5);
			glColor3f(sh + 0.03f, sh, sh - 0.03f);
			glNormal3f(nx, ny, nz);
			glVertex3fv(a); glVertex3fv(b); glVertex3fv(c); glVertex3fv(d);
		}
	glEnd();
}

// تصادم دائري تقريبي (3 صناديق متراكبة تشبه مثمناً)
static inline void AddRoundCollider(World& w, float cx, float cz, float R, float y0, float y1)
{
	w.AddBox(cx - R * 0.93f, y0, cz - R * 0.38f, cx + R * 0.93f, y1, cz + R * 0.38f);
	w.AddBox(cx - R * 0.38f, y0, cz - R * 0.93f, cx + R * 0.38f, y1, cz + R * 0.93f);
	w.AddBox(cx - R * 0.70f, y0, cz - R * 0.70f, cx + R * 0.70f, y1, cz + R * 0.70f);
}

void Terrain::Init(World& world)
{
	BuildMesh();
	BuildTexture();
	BuildRocks(world);
	BuildCorals();
	BuildWeeds();
}

float Terrain::HeightAt(float x, float z) const
{
	float m = Smooth01((FlatDist(x, z) - 4.0f) / 30.0f);            // 0 داخل المناطق المسطحة ثم يزداد تدريجياً
	if (m <= 0.0f) return Lake::Bed(x, z);                          // حوض البحيرة داخل منطقة الميناء المسطحة
	float h = 1.6f * sinf(x * 0.045f + 1.3f) * cosf(z * 0.05f) + 1.1f * sinf(x * 0.11f + z * 0.09f) + 0.5f * sinf(x * 0.23f - z * 0.19f);   // كثبان
	h += 6.0f * Hill(x, z, 85, -45, 24) + 8.0f * Hill(x, z, -85, -55, 20) + 5.0f * Hill(x, z, -80, 35, 18) + 4.0f * Hill(x, z, 20, 100, 25);
	float tz = z - (58.0f + 7.0f * sinf(x * 0.035f));               // الخندق العميق يمتد على طول x
	h -= 15.0f * expf(-(tz * tz) / (14.0f * 14.0f));
	return h * m + Lake::Bed(x, z);
}

void Terrain::Render(float cx, float cz) const
{
	UseTex(Tex("sand.bmp")); TexGenOn(0.1f, 0, 0, 0, 0, 0.1f);                          // رمل: تكرار كل 10 أمتار
	ground.Call();
	UseTex(Tex("rock.bmp")); TexGenOn(0.2f, 0.1f, 0.12f, 0.08f, 0.2f, 0.15f);
	rocks.Call();
	TexGenOff(); NoTex();
	corals.Call();
	DrawWeeds(cx, cz);
}

void Terrain::RenderCaustics() const
{
	glPushAttrib(GL_ENABLE_BIT | GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT | GL_TEXTURE_BIT | GL_FOG_BIT | GL_CURRENT_BIT);
	glDisable(GL_LIGHTING);
	glEnable(GL_TEXTURE_2D); glBindTexture(GL_TEXTURE_2D, tex);
	glEnable(GL_BLEND); glBlendFunc(GL_ONE, GL_ONE);
	glDepthFunc(GL_LEQUAL); glDepthMask(GL_FALSE);
	const float black[4] = {0, 0, 0, 1};
	glFogfv(GL_FOG_COLOR, black);                                    // الإضافة تتلاشى مع البعد
	glEnable(GL_TEXTURE_GEN_S); glEnable(GL_TEXTURE_GEN_T);
	glTexGeni(GL_S, GL_TEXTURE_GEN_MODE, GL_OBJECT_LINEAR);
	glTexGeni(GL_T, GL_TEXTURE_GEN_MODE, GL_OBJECT_LINEAR);
	for (int pass = 0; pass < 2; pass++)
	{
		float sc = (pass == 0) ? 0.07f : 0.045f;
		float ps[4] = {sc, 0, 0, 0}, pt[4] = {0, 0, sc, 0};
		glTexGenfv(GL_S, GL_OBJECT_PLANE, ps);
		glTexGenfv(GL_T, GL_OBJECT_PLANE, pt);
		glMatrixMode(GL_TEXTURE);
		glLoadIdentity();
		glTranslatef(time * (pass == 0 ? 0.03f : -0.02f), time * (pass == 0 ? 0.02f : 0.025f), 0);
		glMatrixMode(GL_MODELVIEW);
		ground.Call();
	}
	glMatrixMode(GL_TEXTURE); glLoadIdentity(); glMatrixMode(GL_MODELVIEW);
	glPopAttrib();
}

float Terrain::RectDist(float x, float z, float x0, float x1, float z0, float z1)
{
	float dx = MaxF(MaxF(x0 - x, x - x1), 0.0f), dz = MaxF(MaxF(z0 - z, z - z1), 0.0f);
	return sqrtf(dx * dx + dz * dz);
}

float Terrain::FlatDist(float x, float z)
{
	float a = MinF(VillageDist(x, z), MinF(RectDist(x, z, -62, -18, 16, 78), RectDist(x, z, 28, 72, -64, -18)));
	a = MinF(a, RectDist(x, z, 42, 78, 8, 30));                                                      // مدرسة القوارب وساحة التدريب
	float b = MinF(RectDist(x, z, -64, 78, -8, 8), MinF(RectDist(x, z, -46, -34, 0, 24), RectDist(x, z, 44, 56, -34, 0)));      // ممرات الطرق
	return MinF(a, b);
}

bool Terrain::Clear(float x, float z, float pad) const
{
	for (size_t i = 0; i < exr.size(); i++)
		if (x > exr[i].x0 - pad && x < exr[i].x1 + pad && z > exr[i].z0 - pad && z < exr[i].z1 + pad) return false;
	for (size_t i = 0; i < ex.size(); i++)
	{
		float dx = x - ex[i].x, dz = z - ex[i].z;
		if (dx * dx + dz * dz < (ex[i].r + pad) * (ex[i].r + pad)) return false;
	}
	return true;
}

void Terrain::Vert(float x, float z, int gi, int gj) const
{
	float h = HeightAt(x, z);
	float hx = HeightAt(x + 1, z) - HeightAt(x - 1, z), hz = HeightAt(x, z + 1) - HeightAt(x, z - 1);
	float slope = sqrtf(hx * hx + hz * hz) * 0.5f;
	float rk = Smooth01((slope - 0.35f) / 0.5f);                    // صخري على المنحدرات
	float dp = Smooth01(-h / 12.0f);                                // أغمق وأبرد في الأعماق
	float v = 0.04f * (Rand01(gi * 131 + gj) - 0.5f);
	const float rock[3] = {0.62f, 0.60f, 0.58f}, deep[3] = {0.40f, 0.46f, 0.55f};          // الخامة نفسها تحمل اللون، هنا نلوّنها فقط
	float c[3] = {0.97f + v, 0.96f + v, 0.94f + v};
	for (int n = 0; n < 3; n++) { c[n] += (rock[n] - c[n]) * rk; c[n] += (deep[n] - c[n]) * dp; }
	glNormal3f(-hx * 0.5f, 1.0f, -hz * 0.5f);
	glColor3fv(c);
	glVertex3f(x, h, z);
}

void Terrain::BuildMesh()
{
	const int N = 100;
	const float S = 3.0f, X0 = -150.0f;                              // 100 خلية × 3 = 300 وحدة
	ground.Begin();
	Matte();
	glBegin(GL_QUADS);
	for (int i = 0; i < N; i++)
		for (int j = 0; j < N; j++)
		{
			Vert(X0 + i * S, X0 + j * S, i, j);
			Vert(X0 + i * S, X0 + (j + 1) * S, i, j + 1);
			Vert(X0 + (i + 1) * S, X0 + (j + 1) * S, i + 1, j + 1);
			Vert(X0 + (i + 1) * S, X0 + j * S, i + 1, j);
		}
	glEnd();
	ground.End();
}

void Terrain::BuildTexture()
{
	const int T = 128;
	std::vector<unsigned char> data(T * T * 3);
	for (int y = 0; y < T; y++)
		for (int x = 0; x < T; x++)
		{
			float u = 2.0f * PI * x / T, v = 2.0f * PI * y / T;
			float s = sinf(u * 2.0f + sinf(v * 3.0f)) + sinf(v * 2.0f + sinf(u * 3.0f));
			float c = powf(Clamp(1.0f - fabsf(s) * 0.7f, 0.0f, 1.0f), 5.0f);
			unsigned char* p = &data[(y * T + x) * 3];
			p[0] = (unsigned char)(c * 0.16f * 255); p[1] = (unsigned char)(c * 0.24f * 255); p[2] = (unsigned char)(c * 0.30f * 255);
		}
	glGenTextures(1, &tex);
	glBindTexture(GL_TEXTURE_2D, tex);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
	gluBuild2DMipmaps(GL_TEXTURE_2D, 3, T, T, GL_RGB, GL_UNSIGNED_BYTE, &data[0]);
}

void Terrain::BuildRocks(World& world)
{
	rocks.Begin();
	Material m(1, 1, 1, 1, 0.05f, 8.0f); m.Apply();
	int count = 0;
	for (int n = 0; n < 200 && count < 45; n++)
	{
		float x = (Rand01(n * 7 + 1) - 0.5f) * 280.0f, z = (Rand01(n * 7 + 2) - 0.5f) * 280.0f;
		if (!Clear(x, z, 4.0f) || VillageDist(x, z) < 6.0f) continue;
		float sz = 1.6f + 3.4f * Rand01(n * 7 + 3) * Rand01(n * 7 + 3), y = HeightAt(x, z);
		glPushMatrix();
			glTranslatef(x, y, z);
			glRotatef(Rand01(n * 7 + 4) * 360.0f, 0, 1, 0);
			EmitRock(sz, sz * 0.8f, n * 0.7f);
		glPopMatrix();
		AddRoundCollider(world, x, z, sz * 0.9f, y - 1.0f, y + sz * 0.8f);
		count++;
	}
	rocks.End();
}

void Terrain::BuildCorals()
{
	const float pal[4][3] = { {0.95f, 0.45f, 0.25f}, {0.90f, 0.35f, 0.55f}, {0.55f, 0.30f, 0.75f}, {0.95f, 0.80f, 0.25f} };
	corals.Begin();
	Matte();
	for (int n = 0; n < 240; n++)
	{
		float x, z;
		if (n % 10 < 8) { x = 24.0f + 80.0f * Rand01(n * 11 + 1); z = -84.0f + 80.0f * Rand01(n * 11 + 2); }      // منطقة الشعاب حول مدينة الألعاب
		else            { x = (Rand01(n * 11 + 3) - 0.5f) * 240.0f; z = (Rand01(n * 11 + 4) - 0.5f) * 240.0f; }
		if (!Clear(x, z, 3.5f) || VillageDist(x, z) < 3.0f) continue;
		const float* c = pal[(int)(Rand01(n * 11 + 5) * 3.99f)];
		int type = n % 3;
		glPushMatrix();
		glTranslatef(x, HeightAt(x, z) - 0.1f, z);
		glColor3fv(c);
		if (type == 0)                                                    // متفرع: أغصان مائلة بأطراف كروية
		{
			for (int b = 0; b < 6; b++)
			{
				float len = 1.2f + 1.0f * Rand01(n * 11 + 20 + b);
				glPushMatrix();
					glRotatef(b * 60.0f + 20.0f * Rand01(n + b), 0, 1, 0);
					glRotatef(20.0f + 25.0f * Rand01(n * 3 + b), 0, 0, 1);
					glRotatef(-90, 1, 0, 0);
					gluCylinder(Quad(), 0.22f, 0.08f, len, 8, 1);
					glTranslatef(0, 0, len); gluSphere(Quad(), 0.13f, 8, 6);
				glPopMatrix();
			}
		}
		else if (type == 1)                                               // قبة (Brain coral) + نتوءات
		{
			glPushMatrix(); glScalef(1.0f, 0.7f, 1.0f); gluSphere(Quad(), 1.2f, 14, 10); glPopMatrix();
			for (int b = 0; b < 5; b++) Ball(0.8f * cosf(b * 1.3f), 0.4f + 0.5f * Rand01(n + b), 0.8f * sinf(b * 1.3f), 0.35f, c[0] * 0.8f, c[1] * 0.8f, c[2] * 0.8f);
		}
		else                                                              // أنابيب عمودية بفتحات داكنة
		{
			for (int b = 0; b < 5; b++)
			{
				float tx = 0.6f * cosf(b * 1.25f), tz = 0.6f * sinf(b * 1.25f), th = 1.0f + 1.2f * Rand01(n * 5 + b);
				Cyl(tx, 0, tz, 0.25f, th, c[0], c[1], c[2]);
				Cyl(tx, th + 0.001f, tz, 0.15f, 0.01f, 0.1f, 0.05f, 0.1f);
			}
		}
		glPopMatrix();
	}
	corals.End();
}

void Terrain::BuildWeeds()
{
	weeds.clear();
	for (int n = 0; n < 400 && weeds.size() < 170; n++)
	{
		float x = (Rand01(n * 5 + 1) - 0.5f) * 270.0f, z = (Rand01(n * 5 + 2) - 0.5f) * 270.0f;
		if (!Clear(x, z, 3.0f)) continue;
		if (VillageDist(x, z) < 2.0f && Rand01(n * 5 + 3) < 0.7f) continue;     // أقل كثافة داخل القرية
		float g = Rand01(n * 5 + 6);
		Weed w = { x, HeightAt(x, z) - 0.1f, z, Rand01(n * 5 + 4) * 6.28f, 2.0f + 2.5f * Rand01(n * 5 + 5), 0.10f + 0.1f * g, 0.45f + 0.3f * g, 0.15f + 0.1f * g };
		weeds.push_back(w);
	}
}

void Terrain::DrawWeeds(float cx, float cz) const
{
	Matte();
	for (size_t i = 0; i < weeds.size(); i++)
	{
		const Weed& p = weeds[i];
		float dx = p.x - cx, dz = p.z - cz;
		if (dx * dx + dz * dz > 90.0f * 90.0f) continue;                  // بعيدة: لا ترسم
		glColor3f(p.r, p.g, p.b);
		for (int b = 0; b < 3; b++)
		{
			float a = b * 60.0f * DEG2RAD, ox = 0.35f * (b - 1), oz = 0.25f * ((b + 1) % 3 - 1);
			glBegin(GL_QUAD_STRIP);
			for (int k = 0; k <= 6; k++)
			{
				float t = k / 6.0f, sway = sinf(time * 1.3f + p.phase + t * 2.0f + b) * 0.45f * t * t, w = 0.18f * (1.0f - t * 0.8f);
				glNormal3f(-sinf(a), 0, cosf(a));
				glVertex3f(p.x + ox + sway - cosf(a) * w, p.y + p.h * t, p.z + oz - sinf(a) * w);
				glVertex3f(p.x + ox + sway + cosf(a) * w, p.y + p.h * t, p.z + oz + sinf(a) * w);
			}
			glEnd();
		}
	}
}

#include "Common.h"
#include "Sections/WestHomes/PatrickRockUnit.h"
#include "Core/DrawUtils.h"
#include "Sound.h"

static const float RK_R = 5.8f;        // نصف قطر الصخرة
static const float RK_H = 5.4f;        // ارتفاعها
static const float RK_LIFT = 3.8f;     // مقدار الرفع
enum { BO_SL = 28, BO_ST = 16 };

static inline void BoulderPoint(int j, int i, float rr, float hh, float seed, float* p)
{
	float t = (float)j / BO_ST, th = 2.0f * PI * i / BO_SL;
	float s = 1.0f - powf(t, 2.4f);                                    // قبة مستديرة (أنعم من القبة العمودية)
	float r = rr * sqrtf(s < 0 ? 0 : s);
	float lump = 0.09f * sinf(3.0f * th + seed + 2.0f * t) + 0.06f * sinf(7.0f * th - 2.0f * seed + 4.0f * t) + 0.04f * sinf(11.0f * th + 3.0f * t);
	float hj = Rand01((i % BO_SL) * 97 + j * 13 + (int)(seed * 31.0f));
	r *= 1.0f + lump * (1.0f - 0.4f * t) + 0.06f * (hj - 0.5f);        // نتوءات كبيرة + اضطراب صغير ثابت
	p[0] = r * sinf(th);
	p[1] = hh * t * (1.0f + 0.07f * sinf(5.0f * th + seed)) - 0.3f;    // القاعدة تغوص قليلاً في الأرض
	p[2] = r * cosf(th);
}

static inline void EmitBoulder(float rr, float hh, float seed)
{
	float P[BO_ST + 1][BO_SL + 1][3];
	for (int j = 0; j <= BO_ST; j++) for (int i = 0; i <= BO_SL; i++) BoulderPoint(j, i, rr, hh, seed, P[j][i]);
	glBegin(GL_QUADS);
	for (int j = 0; j < BO_ST; j++)
		for (int i = 0; i < BO_SL; i++)
		{
			const float *a = P[j][i], *b = P[j][i + 1], *c = P[j + 1][i + 1], *d = P[j + 1][i];
			float ux = c[0] - a[0], uy = c[1] - a[1], uz = c[2] - a[2], vx = d[0] - b[0], vy = d[1] - b[1], vz = d[2] - b[2];
			float nx = uy * vz - uz * vy, ny = uz * vx - ux * vz, nz = ux * vy - uy * vx;
			float cx = (a[0] + b[0] + c[0] + d[0]) * 0.25f, cy = (a[1] + b[1] + c[1] + d[1]) * 0.25f, cz = (a[2] + b[2] + c[2] + d[2]) * 0.25f;
			if (nx * cx + ny * (cy - 0.2f * hh) + nz * cz < 0) { nx = -nx; ny = -ny; nz = -nz; }
			if (nx * nx + ny * ny + nz * nz < 1e-10f) { nx = 0; ny = 1; nz = 0; }
			float sh = 0.82f + 0.18f * Rand01(i * 97 + j * 13 + (int)(seed * 31.0f) + 7);
			glColor3f(sh + 0.08f, sh, sh - 0.08f);                   // الخامة بنية، وهنا اختلاف خفيف بين الأوجه
			glNormal3f(nx, ny, nz);
			glVertex3fv(a); glVertex3fv(b); glVertex3fv(c); glVertex3fv(d);
		}
	glEnd();
}

// ============================================================
//  الأثاث
// ============================================================
void PatrickFurniture::Build()
{
	list.Begin(); Matte();
	UseTex(Tex("sand.bmp")); TexGenOn(0.18f, 0, 0, 0, 0.18f, 0);
	FlatDisc(0, 0.04f, 0, RK_R * 0.92f, 0.95f, 0.88f, 0.72f);
	TexGenOff(); NoTex();
	FlatDisc(-1.0f, 0.05f, 0.2f, 1.9f, 0.75f, 0.28f, 0.30f);       // سجادة
	FlatDisc(-1.0f, 0.06f, 0.2f, 1.3f, 0.92f, 0.78f, 0.35f);
	Box(2.6f, 0.75f, -1.2f, 1.6f, 1.1f, 1.1f, 0.17f, 0.17f, 0.19f);  // التلفاز (الشاشة تُرسم ديناميكياً)
	Box(2.6f, 0.12f, -1.2f, 1.9f, 0.24f, 1.3f, 0.45f, 0.38f, 0.30f);
	for (int s = -1; s <= 1; s += 2) { glPushMatrix(); glTranslatef(2.6f + 0.2f * s, 1.3f, -1.2f); glRotatef(-28.0f * s, 0, 0, 1); Box(0, 0.5f, 0, 0.04f, 1.0f, 0.04f, 0.6f, 0.6f, 0.62f); glPopMatrix(); }   // هوائيان
	Box(-2.7f, 0.35f, 1.9f, 2.6f, 0.7f, 1.6f, 0.86f, 0.72f, 0.47f);   // سرير رملي
	Box(-3.55f, 0.82f, 1.9f, 0.75f, 0.22f, 1.0f, 1.0f, 1.0f, 1.0f);   // وسادة
	Box(-2.25f, 0.76f, 1.9f, 1.5f, 0.08f, 1.62f, 0.90f, 0.45f, 0.55f); // بطانية
	Cyl(-2.7f, 0, -2.6f, 0.75f, 0.8f, 0.55f, 0.45f, 0.36f);           // طاولة حجرية
	Cyl(-2.7f, 0.8f, -2.6f, 0.95f, 0.1f, 0.68f, 0.56f, 0.44f);
	Ball(-2.7f, 1.2f, -2.6f, 0.22f, 0.95f, 0.45f, 0.55f);             // وعاء عليها
	list.End();
}

void PatrickFurniture::Draw(float glow) const
{
	list.Call();
	glDisable(GL_LIGHTING);
	if (glow > 0.0f) { UseTex(TexClamp("paint_jelly.bmp")); glColor3f(glow, glow, glow); } else glColor3f(0.04f, 0.05f, 0.07f);
	glBegin(GL_QUADS);
		glTexCoord2f(0, 0); glVertex3f(2.0f, 0.45f, -0.64f); glTexCoord2f(1, 0); glVertex3f(3.2f, 0.45f, -0.64f);
		glTexCoord2f(1, 1); glVertex3f(3.2f, 1.2f, -0.64f);  glTexCoord2f(0, 1); glVertex3f(2.0f, 1.2f, -0.64f);
	glEnd();
	NoTex();
	glEnable(GL_LIGHTING);
	Matte();
}

void PatrickFurniture::RegisterColliders(const HomeUnitBase& home, World& w) const
{
	home.Wall(w, 1.8f, 0, -1.8f, 3.4f, 1.5f, -0.6f);                       // التلفاز
	home.Wall(w, -4.0f, 0, 1.1f, -1.4f, 1.0f, 2.7f);                       // السرير
	home.Wall(w, -3.7f, 0, -3.5f, -1.7f, 1.2f, -1.5f);                     // الطاولة
}

// ============================================================
//  الصخرة
// ============================================================
PatrickRockUnit::PatrickRockUnit() : p(0), target(0), landing(false), world(NULL)
{
	for (int i = 0; i < 3; i++) down[i] = up[i] = -1;
}

void PatrickRockUnit::Build()
{
	Material m(1, 1, 1, 1, 0.06f, 8.0f);

	rock.Begin(); m.Apply();                                     // الصخرة الكبيرة (تُرفع)
	EmitBoulder(RK_R, RK_H, 3.0f);
	glColor3f(0.32f, 0.24f, 0.17f);                              // قاعها يُرى عند رفعها
	glPushMatrix(); glTranslatef(0, -0.28f, 0); glRotatef(90, 1, 0, 0); gluDisk(Quad(), 0, RK_R * 0.95f, 28, 4); glPopMatrix();
	rock.End();

	pebbles.Begin(); m.Apply();                                  // صخور أصغر حولها
	for (int k = 0; k < 6; k++)
	{
		float sz = 0.8f + 0.45f * (k % 3);
		glPushMatrix();
			glRotatef(25.0f + k * 62.0f, 0, 1, 0);
			glTranslatef(0, 0, RK_R + 0.9f + 0.7f * (k % 2));
			EmitBoulder(sz, sz * 0.75f, 1.7f * k + 0.5f);
		glPopMatrix();
	}
	pebbles.End();

	furniture.Build();
	patrick.Place(0.4f, 0.05f, -2.3f, 180.0f);
	patrick.Bake();

	PlaceLight(lamp.light, 0, 2.6f, 0.5f);
	lamp.light.SetColor(0.75f, 0.88f, 1.0f);
	lamp.light.attConst = 1.0f; lamp.light.attLinear = 0.10f; lamp.light.attQuad = 0.02f;
	lamp.Build(LampItem::FLOOR, 1.95f);  lamp.Place(3.3f, 1.95f, 2.4f, 0);
	curtain.Build(2.6f, 1.9f, 0.30f, 0.72f, 0.45f, false, true);  curtain.Place(-2.7f, 2.0f, 1.0f, 180.0f);      // ستارة السرير على عمودين
	radio.Build(0.90f, 0.45f, 0.55f);  radio.Place(3.9f, 0.04f, 0.6f, -90.0f);
}

void PatrickRockUnit::RegisterColliders(World& w)
{
	world = &w;
	RoundWall(w, 0, 0, RK_R, 0, RK_H, down);                      // صلبة وهي منزلة
	RoundWall(w, 0, 0, RK_R, RK_LIFT - 0.3f, RK_LIFT + RK_H, up); // سقف للكاميرا وهي مرفوعة
	for (int i = 0; i < 3; i++) w.SetBoxEnabled(up[i], false);
	furniture.RegisterColliders(*this, w);
	RegisterItems(w);
	patrick.RegisterCollider(*this, w);
}

void PatrickRockUnit::Update(float dt)
{
	float rate = 0.5f * dt, d = target - p;                          // الرفع يستغرق ثانيتين
	p += (fabsf(d) <= rate) ? d : (d > 0 ? rate : -rate);
	if (world) for (int i = 0; i < 3; i++) { world->SetBoxEnabled(down[i], p < 0.3f); world->SetBoxEnabled(up[i], p > 0.7f); }
	UpdateItems(dt);
	lamp.light.enabled = lamp.On() && p > 0.5f;                       // الضوء محجوب والصخرة منزلة
	patrick.Update(dt, visitorX, visitorZ);
	if (landing && p == 0.0f) { landing = false; Sound::PlayEffect("fx_rock_down.wav", 1.0f); }
}

bool PatrickRockUnit::InteractLocal(float lx, float lz)
{
	float d = Dist(lx, lz, 0, 0);
	if (d > RK_R + 3.0f) return false;
	if (target == 0.0f) { target = 1.0f; landing = false; Sound::PlayEffect("fx_rock_lift.wav", 1.0f); return true; }
	if (d < RK_R * 0.8f) return false;                               // لا تُنزل الصخرة وأنت تحتها
	target = 0.0f; landing = true;
	return true;
}
const char* PatrickRockUnit::PromptLocal(float lx, float lz) const
{
	float d = Dist(lx, lz, 0, 0);
	if (d > RK_R + 3.0f) return NULL;
	if (target == 0.0f) return "lift the rock";
	return (d < RK_R * 0.8f) ? NULL : "lower the rock";
}
bool PatrickRockUnit::ContainsLocal(float lx, float lz) const { return p > 0.5f && Dist(lx, lz, 0, 0) < RK_R * 0.75f; }

void PatrickRockUnit::DrawOpaque() const
{
	Matte();
	furniture.Draw(Clamp((p - 0.4f) / 0.3f, 0.0f, 1.0f));         // الشاشة تتوهج بعد الرفع
	if (p > 0.0f) { DrawItems(); patrick.Draw(); }                                 // مخفي تحت الصخرة وهي منزلة

	float e = p * p * (3.0f - 2.0f * p);                          // تسارع وتباطؤ ناعمان
	UseTex(Tex("rock_brown.bmp")); TexGenOn(0.18f, 0.07f, 0.12f, 0.05f, 0.18f, 0.10f);
	pebbles.Call();
	glPushMatrix(); glTranslatef(0, RK_LIFT * e, 0); rock.Call(); glPopMatrix();
	TexGenOff(); NoTex();
}
void PatrickRockUnit::DrawTransparent() const
{
	float a = 0.5f * (1.0f - p);
	if (a > 0.01f) SoftDisc(0, 0.08f, 0, RK_R * 0.95f, RK_R + 3.5f, a);      // الظل يزول مع رفع الصخرة
	if (p > 0.0f) patrick.DrawTransparent();
}

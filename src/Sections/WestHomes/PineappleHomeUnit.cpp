#include "Common.h"
#include "Sections/WestHomes/PineappleHomeUnit.h"
#include "Core/DrawUtils.h"
#include "Sound.h"

static const float PA_R = 4.2f;          // نصف القطر
static const float PA_H = 11.0f;         // الارتفاع
static const float PA_FLOOR = 1.136f;    // ارتفاع الأرضية الداخلية (= ارتفاع الصف 5 في شبكة الجسم)
static const float PA_DOOR_TOP = 4.077f; // أعلى الباب (= ارتفاع الصف 10)
static const float PA_DOOR_HW = 1.08f;   // نصف عرض الباب
static const float PA_DOOR_Z = 4.3f;     // موضع لوح الباب
static const float PA_RAMP_END = 7.4f;   // نهاية المنحدر أمام الباب
static const float PA_LINING = 0.15f;    // سماكة الجدار (بين القشرة والبطانة)

struct PinePic { float ang, y, w, h; int tex; };

// ============================================================
//  الأثاث
// ============================================================
void PineappleFurniture::Build()
{
	const float F = PA_FLOOR;
	list.Begin();
	Matte();
	// السرير والكومودينو والطاولة بخشب مُخامَّت
	UseTex(Tex("wood_floor.bmp"));
	TBox(-2.4f, F, -2.5f, -0.4f, F + 0.5f, -1.3f, 1.2f, 0.75f, 0.6f, 0.5f);                 // هيكل السرير
	TBox(0.2f, F, -3.1f, 0.8f, F + 0.7f, -2.5f, 1.2f, 0.85f, 0.7f, 0.6f);                   // الكومودينو
	TBox(1.55f, F + 0.8f, -0.35f, 3.05f, F + 0.88f, 1.15f, 1.2f, 0.95f, 0.8f, 0.65f);       // سطح الطاولة (مربع)
	NoTex();
	Box(-1.4f, F + 0.60f, -1.9f, 1.9f, 0.2f, 1.1f, 0.50f, 0.70f, 0.90f);                    // الفراش
	Box(-0.95f, F + 0.72f, -1.9f, 1.0f, 0.06f, 1.12f, 0.90f, 0.45f, 0.45f);                 // البطانية
	Box(-2.05f, F + 0.78f, -1.9f, 0.5f, 0.15f, 0.8f, 1, 1, 1);                              // الوسادة
	Cyl(2.3f, F, 0.4f, 0.12f, 0.8f, 0.45f, 0.28f, 0.15f);                                   // ساق الطاولة
	Cyl(1.1f, F, 0.4f, 0.28f, 0.5f, 0.75f, 0.30f, 0.25f);                                   // كرسيان
	Cyl(2.3f, F, 1.7f, 0.28f, 0.5f, 0.75f, 0.30f, 0.25f);
	Box(2.1f, F + 1.0f, -2.0f, 0.8f, 2.0f, 0.8f, 0.92f, 0.92f, 0.95f);                      // الثلاجة
	Box(1.66f, F + 1.2f, -2.0f, 0.05f, 0.5f, 0.06f, 0.5f, 0.5f, 0.5f);

	// لوحات معلقة على الجدار الداخلي (تواجه مركز الغرفة)
	static const PinePic pics[4] = { {-145.0f, 3.9f, 1.6f, 1.2f, 0}, {-178.0f, 3.7f, 1.3f, 1.0f, 1}, {152.0f, 4.3f, 1.2f, 0.9f, 2}, {72.0f, 3.6f, 1.2f, 1.2f, 3} };
	const char* names[4] = {"paint_ship.bmp", "paint_fish.bmp", "paint_dollar.bmp", "paint_jelly.bmp"};
	for (int i = 0; i < 4; i++)
	{
		glPushMatrix();
			glRotatef(pics[i].ang, 0, 1, 0);
			glTranslatef(0, pics[i].y, PineappleHomeUnit::LiningR(pics[i].y) - 0.02f);
			glRotatef(180, 0, 1, 0);
			Picture(TexClamp(names[pics[i].tex]), pics[i].w, pics[i].h);
		glPopMatrix();
	}
	list.End();
}

void PineappleFurniture::RegisterColliders(const HomeUnitBase& home, World& world) const
{
	home.Wall(world, -2.4f, 0, -2.5f, -0.4f, PA_FLOOR + 1.5f, -1.3f);       // السرير
	home.Wall(world, 0.2f, 0, -3.1f, 0.8f, PA_FLOOR + 1.5f, -2.5f);         // الكومودينو
	home.Wall(world, 1.55f, 0, -0.35f, 3.05f, PA_FLOOR + 1.5f, 1.15f);      // الطاولة
	home.Wall(world, 1.7f, 0, -2.4f, 2.5f, PA_FLOOR + 2.0f, -1.6f);         // الثلاجة
}

// ============================================================
//  البيت
// ============================================================
void PineappleHomeUnit::Build()
{
	BuildBody();
	BuildLining();
	BuildDetails();
	BuildRoom();
	furniture.Build();
	spongeBob.Place(-2.2f, PA_FLOOR, 0.9f, 210.0f);              // واقف قرب السرير ينظر نحو الباب
	spongeBob.Bake();

	PlaceLight(lamp.light, 0.5f, PA_FLOOR + 1.5f, -2.8f);
	lamp.light.SetColor(1.0f, 0.85f, 0.55f);
	lamp.light.attConst = 1.0f; lamp.light.attLinear = 0.12f; lamp.light.attQuad = 0.03f;
	lamp.Build(LampItem::TABLE, 0.55f);  lamp.Place(0.5f, PA_FLOOR + 1.27f, -2.8f, 0);
	curtain.Build(1.7f, 1.7f, 0.95f, 0.55f, 0.20f, true, false);
	curtain.Place(-3.72f * sinf(60 * DEG2RAD), PA_FLOOR + 3.0f, 3.72f * cosf(60 * DEG2RAD), 120.0f);       // على الجدار الأيسر الأمامي
	radio.Build(0.20f, 0.55f, 0.75f);  radio.Place(2.45f, PA_FLOOR, 2.5f, -135.0f);
	chAmb = Sound::StartLoop("amb_pine.wav", 0.0f);
}

void PineappleHomeUnit::RegisterColliders(World& world)
{
	RingWall(world, 3.75f, 4.35f, 32, 0, PA_H);
	Wall(world, -1.2f, PA_DOOR_TOP, 3.75f, 1.2f, PA_H, 4.35f);          // الجدار فوق الباب
	Wall(world, -3.7f, 7.5f, -3.7f, 3.7f, 8.2f, 3.7f);                 // السقف (يمنع الكاميرا من الخروج للأعلى)
	furniture.RegisterColliders(*this, world);
	RegisterItems(world);
	door.Init(world, ToWorldBox(-1.1f, 0, 4.2f, 1.1f, PA_DOOR_TOP, 4.45f), -100.0f);
	spongeBob.RegisterCollider(*this, world);
}

void PineappleHomeUnit::SoundsLocal(float lx, float lz, float dt) { Sound::SetLoopVolume(chAmb, ContainsLocal(lx, lz) ? 0.8f : 0.0f); }

bool PineappleHomeUnit::InteractLocal(float lx, float lz)
{
	if (Dist(lx, lz, 0, 5.4f) < 3.2f)     { door.Toggle(); return true; }
	return false;
}
const char* PineappleHomeUnit::PromptLocal(float lx, float lz) const
{
	if (Dist(lx, lz, 0, 5.4f) < 3.2f)     return door.IsOpen() ? "close the door" : "open the door";
	return NULL;
}

float PineappleHomeUnit::FloorLocal(float lx, float lz) const
{
	if (lx * lx + lz * lz < 4.0f * 4.0f) return PA_FLOOR;                       // داخل البيت
	if (fabsf(lx) < 1.4f && lz > 3.5f) return PA_FLOOR * Clamp((PA_RAMP_END - lz) / (PA_RAMP_END - 4.5f), 0, 1);   // المنحدر
	return -1000.0f;
}

void PineappleHomeUnit::DrawOpaque() const
{
	body.Call(); lining.Call(); details.Call(); room.Call();
	furniture.Draw();
	DrawItems();
	spongeBob.Draw();

	// لوح الباب (يدور حول المفصلة)
	Matte();
	float dh = PA_DOOR_TOP - PA_FLOOR;
	glPushMatrix();
		glTranslatef(-PA_DOOR_HW, 0, PA_DOOR_Z);
		glRotatef(door.angle, 0, 1, 0);
		Box(PA_DOOR_HW, PA_FLOOR + dh / 2, 0, 2 * PA_DOOR_HW, dh, 0.15f, 0.16f, 0.55f, 0.66f);
		glColor3f(0.92f, 0.96f, 1.0f);                                   // كوّة في الباب
		glPushMatrix(); glTranslatef(PA_DOOR_HW, PA_FLOOR + dh * 0.68f, 0.08f); gluDisk(Quad(), 0.28f, 0.40f, 20, 1); glColor3f(0.05f, 0.10f, 0.15f); gluDisk(Quad(), 0, 0.28f, 20, 1); glPopMatrix();
		Ball(2 * PA_DOOR_HW - 0.35f, PA_FLOOR + dh * 0.45f, 0.18f, 0.13f, 0.9f, 0.75f, 0.2f);   // المقبض
	glPopMatrix();
}

void PineappleHomeUnit::DrawTransparent() const
{
	SoftDisc(0, 0.05f, 0, PA_R * 0.95f, PA_R + 3.0f, 0.5f);               // ظل تلامس حول القاعدة
	glDisable(GL_LIGHTING);                                                // زجاج النوافذ
	glColor4f(0.45f, 0.80f, 0.95f, 0.35f);
	for (int i = 0; i < 3; i++)
	{
		const PineWindow& w = Win(i);
		glPushMatrix(); glRotatef(w.ang, 0, 1, 0); glTranslatef(0, w.y, RadiusAt(w.y) + 0.14f); FillDisc(w.rad * 0.82f, 24); glPopMatrix();
	}
	glEnable(GL_LIGHTING);
	spongeBob.DrawTransparent();
}

const PineWindow& PineappleHomeUnit::Win(int i)
{
	static const PineWindow w[3] = { {35.0f, 5.0f, 0.80f}, {-32.0f, 6.2f, 0.65f}, {-60.0f, 3.4f, 0.55f} };
	return w[i];
}
float PineappleHomeUnit::RadiusAt(float y)
{
	float t = Clamp(y / PA_H, 0.0f, 1.0f), w = 2.0f * t - 1.0f, w2 = w * w, w5 = w2 * w2 * w, s = 1.0f - w5 * w5;
	return PA_R * sqrtf(s < 0 ? 0 : s);
}
float PineappleHomeUnit::LiningR(float y) { return RadiusAt(y) - PA_LINING; }
float PineappleHomeUnit::StackY(int j) { return PA_H * 0.5f * (1.0f - cosf(PI * j / ST)); }

// رأس من سطح الدوران: off = إزاحة للداخل (للبطانة) ، (us, vs) = تكرار النسيج حول المحيط/بالارتفاع
void PineappleHomeUnit::PineVertex(int j, int i, float off, float us, float vs, bool skin)
{
	float th = 2.0f * PI * i / SL;
	float t = 0.5f * (1.0f - cosf(PI * j / ST)), w = 2.0f * t - 1.0f;
	float w2 = w * w, w4 = w2 * w2, w5 = w4 * w, w9 = w5 * w4, s = 1.0f - w5 * w5;
	if (s < 0) s = 0;
	float sq = sqrtf(s), r = PA_R * sq - off;
	if (skin) glColor3f(1.0f, 0.92f + 0.08f * t, 0.86f + 0.14f * t); else glColor3f(0.97f, 0.94f, 0.88f);
	glTexCoord2f(us * i / SL, vs * PA_H * t);
	glNormal3f(PA_H * sq * sinf(th), 10.0f * PA_R * w9, PA_H * sq * cosf(th));
	glVertex3f(r * sinf(th), PA_H * t, r * cosf(th));
}

void PineappleHomeUnit::BuildBody()                                       // القشرة الخارجية بنسيج الأناناس
{
	body.Begin();
	Material m(1, 1, 1, 1, 0.25f, 30.0f); m.Apply();
	UseTex(Tex("pineapple.bmp"));
	glBegin(GL_QUADS);
	for (int j = 0; j < ST; j++)
		for (int i = 0; i < SL; i++)
		{
			if (j >= JLO && j < JHI && (i == 0 || i == SL - 1)) continue;    // فتحة الباب في الجدار
			PineVertex(j, i, 0, 8.0f, 0.30f, true); PineVertex(j, i + 1, 0, 8.0f, 0.30f, true);
			PineVertex(j + 1, i + 1, 0, 8.0f, 0.30f, true); PineVertex(j + 1, i, 0, 8.0f, 0.30f, true);
		}
	glEnd();
	NoTex();
	body.End();
}

void PineappleHomeUnit::BuildLining()                                     // الجدار الداخلي بورق الجدران (من الأرضية إلى السقف)
{
	lining.Begin();
	Material m(1, 1, 1, 1, 0.05f, 8.0f); m.Apply();
	UseTex(Tex("wallpaper.bmp"));
	glBegin(GL_QUADS);
	for (int j = JLO; j < JCEIL; j++)
		for (int i = 0; i < SL; i++)
		{
			if (j < JHI && (i == 0 || i == SL - 1)) continue;
			PineVertex(j, i, PA_LINING, 6.0f, 0.23f, false); PineVertex(j, i + 1, PA_LINING, 6.0f, 0.23f, false);
			PineVertex(j + 1, i + 1, PA_LINING, 6.0f, 0.23f, false); PineVertex(j + 1, i, PA_LINING, 6.0f, 0.23f, false);
		}
	glEnd();
	NoTex();
	lining.End();
}

void PineappleHomeUnit::BuildDetails()
{
	details.Begin();
	Matte();
	// ---- تاج الأوراق ----
	for (int ring = 0; ring < 2; ring++)
	{
		int n = (ring == 0) ? 9 : 6;
		for (int k = 0; k < n; k++)
		{
			float len = (ring == 0) ? 4.2f + 0.9f * (k % 3) : 5.8f + 0.7f * (k % 2);
			if (ring == 0) glColor3f(0.13f, 0.55f, 0.16f); else glColor3f(0.20f, 0.68f, 0.22f);
			glPushMatrix();
				glTranslatef(0, PA_H - 0.5f, 0);
				glRotatef(360.0f * k / n + ring * 20.0f, 0, 1, 0);
				glRotatef(ring == 0 ? 42.0f : 14.0f, 0, 0, 1);
				glRotatef(-90, 1, 0, 0);
				gluCylinder(Quad(), 0.75f, 0.0f, len, 10, 2);
			glPopMatrix();
		}
	}
	// ---- إطار الباب: عمودان وعتبة علوية بخشب ، وعتبة سفلية حجرية ----
	const float zf = 4.45f;
	UseTex(Tex("wood_wall.bmp"));
	TBox(PA_DOOR_HW, PA_FLOOR - 0.3f, 3.3f, PA_DOOR_HW + 0.32f, PA_DOOR_TOP + 0.35f, zf, 1.5f, 0.9f, 0.9f, 0.9f);
	TBox(-PA_DOOR_HW - 0.32f, PA_FLOOR - 0.3f, 3.3f, -PA_DOOR_HW, PA_DOOR_TOP + 0.35f, zf, 1.5f, 0.9f, 0.9f, 0.9f);
	TBox(-PA_DOOR_HW, PA_DOOR_TOP, 3.3f, PA_DOOR_HW, PA_DOOR_TOP + 0.35f, zf, 1.5f, 0.9f, 0.9f, 0.9f);
	NoTex();
	BoxMM(-PA_DOOR_HW, 0.0f, 3.3f, PA_DOOR_HW, PA_FLOOR, zf, 0.45f, 0.42f, 0.36f);              // العتبة الحجرية
	// ---- المنحدر أمام الباب (ألواح خشب) ----
	UseTex(Tex("wood_floor.bmp"));
	glColor3f(0.85f, 0.85f, 0.85f);
	float sl = PA_FLOOR, ln = PA_RAMP_END - zf;
	glBegin(GL_QUADS);
		glNormal3f(0, ln, sl);
		glTexCoord2f(-0.87f, zf / 1.5f);          glVertex3f(-1.3f, sl, zf);
		glTexCoord2f(-0.87f, PA_RAMP_END / 1.5f); glVertex3f(-1.3f, 0, PA_RAMP_END);
		glTexCoord2f(0.87f, PA_RAMP_END / 1.5f);  glVertex3f(1.3f, 0, PA_RAMP_END);
		glTexCoord2f(0.87f, zf / 1.5f);           glVertex3f(1.3f, sl, zf);
	glEnd();
	NoTex();
	glColor3f(0.40f, 0.30f, 0.20f);
	glBegin(GL_TRIANGLES);
		glNormal3f(1, 0, 0);  glVertex3f(1.3f, 0, zf);  glVertex3f(1.3f, sl, zf);  glVertex3f(1.3f, 0, PA_RAMP_END);
		glNormal3f(-1, 0, 0); glVertex3f(-1.3f, 0, zf); glVertex3f(-1.3f, 0, PA_RAMP_END); glVertex3f(-1.3f, sl, zf);
	glEnd();
	// ---- النوافذ: خلفية داكنة + إطار أبيض (الزجاج في DrawGlass) ----
	for (int i = 0; i < 3; i++)
	{
		const PineWindow& w = Win(i);
		glPushMatrix();
			glRotatef(w.ang, 0, 1, 0);
			glTranslatef(0, w.y, RadiusAt(w.y) + 0.09f);
			glColor3f(0.04f, 0.09f, 0.14f); gluDisk(Quad(), 0, w.rad * 0.82f, 24, 1);
			glTranslatef(0, 0, 0.02f);
			glColor3f(0.92f, 0.96f, 1.0f); gluDisk(Quad(), w.rad * 0.82f, w.rad, 24, 1);
		glPopMatrix();
	}
	details.End();
}

void PineappleHomeUnit::BuildRoom()                              // الأرضية والسجادة والسقف والنوافذ من الداخل
{
	const float F = PA_FLOOR;
	room.Begin();
	Matte();
	// الأرضية الخشبية (نسيج بتوليد الإحداثيات) + سجادة
	UseTex(Tex("wood_floor.bmp")); TexGenOn(0.35f, 0, 0, 0, 0.35f, 0);
	FlatDisc(0, F + 0.005f, 0, LiningR(F) + 0.05f, 1.0f, 1.0f, 1.0f);
	TexGenOff(); NoTex();
	FlatDisc(0, F + 0.02f, 0, 1.4f, 0.15f, 0.50f, 0.60f);
	FlatDisc(0, F + 0.03f, 0, 0.9f, 0.90f, 0.80f, 0.30f);
	// السقف (يواجه الأسفل) بورق الجدران
	UseTex(Tex("wallpaper.bmp")); TexGenOn(0.25f, 0, 0, 0, 0.25f, 0);
	glColor3f(0.92f, 0.86f, 0.72f);
	glPushMatrix(); glTranslatef(0, CeilY(), 0); glRotatef(90, 1, 0, 0); gluDisk(Quad(), 0, LiningR(CeilY()) + 0.05f, 32, 6); glPopMatrix();
	TexGenOff(); NoTex();

	// النوافذ من الداخل: أقراص مضيئة (بلا إضاءة) على الجدار الداخلي
	glDisable(GL_LIGHTING);
	glColor3f(0.55f, 0.82f, 0.95f);
	for (int i = 0; i < 3; i++)
	{
		const PineWindow& w = Win(i);
		glPushMatrix(); glRotatef(w.ang, 0, 1, 0); glTranslatef(0, w.y, LiningR(w.y) - 0.01f); gluDisk(Quad(), 0, w.rad * 0.82f, 24, 1); glPopMatrix();
	}
	glEnable(GL_LIGHTING);
	room.End();
}

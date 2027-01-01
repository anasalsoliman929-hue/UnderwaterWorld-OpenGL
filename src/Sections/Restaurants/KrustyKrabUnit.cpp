#include "Common.h"
#include "Sections/Restaurants/KrustyKrabUnit.h"
#include "Core/DrawUtils.h"
#include "Sound.h"

static const float KK_WH = 5.2f;        // ارتفاع الجدران

// ============================================================
//  الأثاث
// ============================================================
float KrustyKrabFurniture::TX(int t) { static const float v[3] = {-5.2f, -2.8f, 4.0f}; return v[t]; }
float KrustyKrabFurniture::TZ(int t) { static const float v[3] = {3.0f, 0.8f, 3.0f}; return v[t]; }

void KrustyKrabFurniture::Build() { BuildInside(); BuildProps(); }

void KrustyKrabFurniture::RegisterColliders(const HomeUnitBase& home, World& world) const
{
	// الأثاث الداخلي
	home.Wall(world, -1.0f, 0, -1.5f, 7.5f, 2.5f, -0.5f);    // الكاونتر
	home.Wall(world, 1.3f, 0, -5.4f, 3.7f, 2.5f, -4.2f);     // الشواية
	home.Wall(world, 4.5f, 0, -5.4f, 6.1f, 2.5f, -4.2f);     // القلاية
	home.Wall(world, 6.5f, 0, -4.3f, 7.5f, 3.0f, -2.9f);     // الثلاجة
	for (int t = 0; t < 3; t++) home.Wall(world, TX(t) - 0.75f, 0, TZ(t) - 0.75f, TX(t) + 0.75f, 2.5f, TZ(t) + 0.75f);   // الطاولات
	// الخارج: طاولتان وبرميلان
	for (int s = -1; s <= 1; s += 2)
	{
		home.Wall(world, 5.5f * s - 0.9f, 0, 8.6f, 5.5f * s + 0.9f, 2.5f, 10.4f);
		home.Wall(world, 2.8f * s - 0.6f, 0, 6.6f, 2.8f * s + 0.6f, 1.2f, 7.8f);
	}
}

void KrustyKrabFurniture::BuildInside()
{
	inside.Begin();
	Matte();
	UseTex(Tex("wood_floor.bmp"));
	TBox(-1.0f, 0, -1.5f, 7.5f, 1.1f, -0.5f, 1.2f, 0.75f, 0.55f, 0.40f);   // الكاونتر
	TBox(-1.1f, 1.1f, -1.6f, 7.6f, 1.18f, -0.4f, 1.2f, 1.0f, 0.9f, 0.75f);  // سطحه
	NoTex();

	// الكاشير + الجرس
	Box(5.8f, 1.40f, -1.0f, 0.6f, 0.5f, 0.5f, 0.55f, 0.55f, 0.58f);
	Box(5.8f, 1.85f, -1.2f, 0.5f, 0.35f, 0.06f, 0.10f, 0.35f, 0.18f);
	Ball(3.2f, 1.25f, -0.6f, 0.12f, 0.9f, 0.75f, 0.2f);
	// المطبخ: شواية بقطع لحم + مدخنة ، قلاية ، ثلاجة ، رف بجرار
	Box(2.5f, 0.45f, -4.8f, 2.4f, 0.9f, 1.2f, 0.25f, 0.25f, 0.27f);
	Box(2.5f, 0.92f, -4.8f, 2.2f, 0.06f, 1.0f, 0.85f, 0.35f, 0.10f);
	for (int k = 0; k < 3; k++) Cyl(1.8f + 0.7f * k, 0.95f, -4.8f, 0.22f, 0.07f, 0.35f, 0.17f, 0.08f);
	Box(2.5f, 3.3f, -4.8f, 2.6f, 0.8f, 1.4f, 0.55f, 0.55f, 0.58f);
	Cyl(2.5f, 3.7f, -4.8f, 0.3f, KK_WH - 3.7f, 0.5f, 0.5f, 0.52f);
	Box(5.3f, 0.45f, -4.8f, 1.6f, 0.9f, 1.2f, 0.60f, 0.60f, 0.62f);
	Box(5.3f, 0.92f, -4.8f, 1.3f, 0.06f, 0.9f, 0.95f, 0.80f, 0.20f);
	Box(7.0f, 1.5f, -3.6f, 1.0f, 3.0f, 1.4f, 0.92f, 0.92f, 0.95f);
	Box(0.5f, 2.6f, -5.35f, 3.0f, 0.12f, 0.35f, 0.45f, 0.28f, 0.14f);
	for (int k = 0; k < 5; k++) Cyl(-0.6f + 0.6f * k, 2.72f, -5.35f, 0.14f, 0.32f, 0.3f + 0.12f * k, 0.7f - 0.1f * k, 0.3f);
	// لوحة القائمة + أول دولار على الجدار الخلفي
	glPushMatrix(); glTranslatef(-3.5f, 3.2f, -5.44f); Picture(TexClamp("menu.bmp"), 4.0f, 2.5f); glPopMatrix();
	glPushMatrix(); glTranslatef(4.6f, 3.9f, -5.44f); Picture(TexClamp("paint_dollar.bmp"), 1.3f, 1.0f); glPopMatrix();
	// لوحات على الجدارين الجانبيين
	glPushMatrix(); glTranslatef(-7.44f, 3.2f, -3.6f); glRotatef(90, 0, 1, 0); Picture(TexClamp("paint_ship.bmp"), 1.8f, 1.35f); glPopMatrix();
	glPushMatrix(); glTranslatef(-7.44f, 3.2f, 3.6f);  glRotatef(90, 0, 1, 0); Picture(TexClamp("paint_fish.bmp"), 1.6f, 1.2f); glPopMatrix();
	glPushMatrix(); glTranslatef(7.44f, 3.2f, 2.6f);   glRotatef(-90, 0, 1, 0); Picture(TexClamp("paint_jelly.bmp"), 1.6f, 1.2f); glPopMatrix();
	// عجلة سفينة على الجدار الأيسر
	glPushMatrix();
		glTranslatef(-7.4f, 3.3f, 0.0f); glRotatef(90, 0, 1, 0);
		Torus(0.75f, 0.07f, 20, 6, 0.38f, 0.22f, 0.10f, 0.38f, 0.22f, 0.10f);
		for (int k = 0; k < 8; k++)
		{
			glPushMatrix(); glRotatef(k * 45.0f, 0, 0, 1);
			Box(0, 0.55f, 0, 0.07f, 1.1f, 0.07f, 0.38f, 0.22f, 0.10f);
			Ball(0, 1.12f, 0, 0.08f, 0.45f, 0.27f, 0.12f);
			glPopMatrix();
		}
		Ball(0, 0, 0, 0.16f, 0.45f, 0.27f, 0.12f);
	glPopMatrix();
	// الطاولات: قاعدة + سطح + كراسٍ بوسائد حمراء + كاتشب وخردل
	for (int t = 0; t < 3; t++)
	{
		float x = TX(t), z = TZ(t);
		Cyl(x, 0, z, 0.12f, 0.8f, 0.40f, 0.24f, 0.12f);
		Cyl(x, 0.8f, z, 0.75f, 0.08f, 0.72f, 0.55f, 0.35f);
		Cyl(x + 0.25f, 0.88f, z, 0.06f, 0.26f, 0.85f, 0.10f, 0.08f);
		Cyl(x - 0.05f, 0.88f, z + 0.25f, 0.06f, 0.26f, 0.95f, 0.80f, 0.10f);
		for (int s = -1; s <= 1; s += 2)
		{
			Cyl(x + 1.1f * s, 0, z, 0.26f, 0.5f, 0.35f, 0.2f, 0.1f);
			Cyl(x + 1.1f * s, 0.5f, z, 0.30f, 0.10f, 0.80f, 0.14f, 0.10f);
		}
	}
	inside.End();
}

// ---------- زينة وأثاث الرصيف: طاولتان بمظلتين ، برميلان ، مرساة ----------
void KrustyKrabFurniture::BuildProps()
{
	props.Begin();
	Matte();
	for (int s = -1; s <= 1; s += 2)
	{
		float x = 5.5f * s, z = 9.5f;
		Cyl(x, 0.03f, z, 0.10f, 0.8f, 0.40f, 0.24f, 0.12f);
		Cyl(x, 0.83f, z, 0.80f, 0.08f, 0.72f, 0.55f, 0.35f);
		Cyl(x, 0.83f, z, 0.05f, 1.8f, 0.85f, 0.85f, 0.85f);                       // عمود المظلة
		glBegin(GL_TRIANGLES);                                                    // المظلة: 12 قطاعاً بأحمر وأبيض
		for (int k = 0; k < 12; k++)
		{
			float a0 = 2 * PI * k / 12, a1 = 2 * PI * (k + 1) / 12;
			if (k % 2) glColor3f(0.92f, 0.92f, 0.92f); else glColor3f(0.85f, 0.12f, 0.10f);
			glNormal3f(0, 1, 0);
			glVertex3f(x, 3.15f, z); glVertex3f(x + 1.8f * cosf(a0), 2.55f, z + 1.8f * sinf(a0)); glVertex3f(x + 1.8f * cosf(a1), 2.55f, z + 1.8f * sinf(a1));
		}
		glEnd();
		for (int c = -1; c <= 1; c += 2)
		{
			Cyl(x + 1.15f * c, 0.03f, z, 0.26f, 0.5f, 0.35f, 0.2f, 0.1f);
			Cyl(x + 1.15f * c, 0.53f, z, 0.30f, 0.10f, 0.80f, 0.14f, 0.10f);
		}
		// برميل بجانب الباب
		float bx = 2.8f * s, bz = 7.2f;
		Cyl(bx, 0.03f, bz, 0.55f, 1.1f, 0.45f, 0.28f, 0.12f);
		Cyl(bx, 0.28f, bz, 0.575f, 0.07f, 0.18f, 0.17f, 0.16f);
		Cyl(bx, 0.80f, bz, 0.575f, 0.07f, 0.18f, 0.17f, 0.16f);
	}
	// مرساة مائلة عند الزاوية
	glPushMatrix();
		glTranslatef(-7.3f, 0.03f, 8.8f); glRotatef(-12, 0, 0, 1);
		Cyl(0, 0.1f, 0, 0.09f, 1.7f, 0.18f, 0.18f, 0.2f);
		Box(0, 1.75f, 0, 1.0f, 0.10f, 0.10f, 0.18f, 0.18f, 0.2f);
		for (int a = -1; a <= 1; a += 2) { glPushMatrix(); glTranslatef(0.38f * a, 0.25f, 0); glRotatef(-35.0f * a, 0, 0, 1); Box(0, 0, 0, 0.75f, 0.10f, 0.10f, 0.18f, 0.18f, 0.2f); glPopMatrix(); }
		glPushMatrix(); glTranslatef(0, 1.95f, 0); Torus(0.14f, 0.03f, 10, 5, 0.18f, 0.18f, 0.2f, 0.18f, 0.18f, 0.2f); glPopMatrix();
	glPopMatrix();
	props.End();
}

// ============================================================
//  المطعم
// ============================================================
void KrustyKrabUnit::Build()
{
	BuildShell();
	BuildFront();
	BuildFloor();
	furniture.Build();
	mrKrabs.Place(4.5f, 0.01f, -2.5f, 180.0f);                   // خلف الكاونتر قرب الكاشير
	mrKrabs.Bake();
	door.SetSounds("fx_door_open.wav", "fx_door_close.wav", "fx_door_bell.wav");     // جرس المحل

	PlaceLight(light, 0, 4.6f, 0.5f);
	light.SetColor(1.0f, 0.88f, 0.62f);
	light.attConst = 1.0f; light.attLinear = 0.06f; light.attQuad = 0.006f;
	light.enabled = lightOn;
	chAmb = Sound::StartLoop("amb_krab.wav", 0.0f);
}

void KrustyKrabUnit::RegisterColliders(World& world)
{
	// تصادم الجدران
	Wall(world, -8, 0, -6, 8, KK_WH, -5.5f);            // الخلفي
	Wall(world, -8, 0, -6, -7.5f, KK_WH, 6);            // الأيسر
	Wall(world, 7.5f, 0, -6, 8, KK_WH, 6);              // الأيمن
	Wall(world, -8, 0, 5.5f, -1.3f, KK_WH, 6);          // الأمامي يسار الباب
	Wall(world, 1.3f, 0, 5.5f, 8, KK_WH, 6);            // الأمامي يمين الباب
	Wall(world, -1.3f, 3.4f, 5.5f, 1.3f, KK_WH, 6);     // فوق الباب
	Wall(world, -7.5f, 6.3f, -5.5f, 7.5f, 7.0f, 5.5f);  // السقف (للكاميرا)
	furniture.RegisterColliders(*this, world);
	door.Init(world, ToWorldBox(-1.3f, 0, 5.5f, 1.3f, 3.4f, 6), -100.0f);
	mrKrabs.RegisterCollider(*this, world);
}

void KrustyKrabUnit::SoundsLocal(float lx, float lz, float dt)      // همهمة وطبخ: عالية داخلاً وتخفت مع البعد
{
	float g = ContainsLocal(lx, lz) ? 0.9f : 0.45f * Clamp(1.0f - (Dist(lx, lz, 0, 0) - 6.0f) / 16.0f, 0.0f, 1.0f);
	Sound::SetLoopVolume(chAmb, g);
}

bool KrustyKrabUnit::InteractLocal(float lx, float lz)
{
	if (Dist(lx, lz, 0, 7.2f) < 3.4f)    { door.Toggle(); return true; }
	if (Dist(lx, lz, 5.8f, 0.3f) < 3.0f) { lightOn = !lightOn; light.enabled = lightOn; Sound::PlayEffect("fx_switch.wav", 0.8f); return true; }
	return false;
}
const char* KrustyKrabUnit::PromptLocal(float lx, float lz) const
{
	if (Dist(lx, lz, 0, 7.2f) < 3.4f)    return door.IsOpen() ? "close the door" : "open the door";
	if (Dist(lx, lz, 5.8f, 0.3f) < 3.0f) return lightOn ? "turn the lights off" : "turn the lights on";
	return NULL;
}

void KrustyKrabUnit::DrawOpaque() const
{
	shell.Call(); front.Call(); floor.Call();
	furniture.Draw();
	Matte();
	mrKrabs.Draw();

	// لوح الباب بخشب مُخامَّت (مفصلته على الجانب الأيسر)
	glPushMatrix();
		glTranslatef(-1.3f, 0, 5.75f);
		glRotatef(door.angle, 0, 1, 0);
		UseTex(Tex("wood_wall.bmp"));
		TBox(0, 0, -0.075f, 2.6f, 3.3f, 0.075f, 1.5f, 1.0f, 0.85f, 0.75f);
		NoTex();
		Box(1.3f, 1.65f, 0.09f, 2.0f, 2.7f, 0.03f, 0.50f, 0.31f, 0.15f);              // إطار بارز
		Ball(2.2f, 1.6f, 0.2f, 0.12f, 0.9f, 0.75f, 0.2f);                              // المقبض
	glPopMatrix();

	// مصباحان معلقان يتوهجان حين تكون الإضاءة مفعّلة
	for (int s = -1; s <= 1; s += 2)
	{
		Cyl(3.5f * s, 5.2f, 1.5f, 0.03f, 2.2f, 0.2f, 0.2f, 0.2f);
		Material m(1.0f, 0.9f, 0.6f, 1, 0.1f, 10.0f);
		if (lightOn) m.SetEmission(0.9f, 0.75f, 0.4f);
		m.Apply();
		glPushMatrix(); glTranslatef(3.5f * s, 5.0f, 1.5f); gluSphere(Quad(), 0.3f, 12, 10); glPopMatrix();
		Matte();
	}
}

void KrustyKrabUnit::DrawTransparent() const
{
	SoftRect(-8, -6, 8, 6, 0.05f, 2.0f, 0.40f);                      // ظل تلامس حول المبنى
	glDisable(GL_LIGHTING);                                          // زجاج النافذتين الدائريتين
	glColor4f(0.55f, 0.85f, 1.0f, 0.28f);
	for (int s = -1; s <= 1; s += 2)
	{
		glPushMatrix(); glTranslatef(4.8f * s, 2.4f, 5.75f); FillDisc(0.72f, 24); glPopMatrix();
	}
	glEnable(GL_LIGHTING);
	mrKrabs.DrawTransparent();
}

bool KrustyKrabUnit::InHole(float x, float y)
{
	if (fabsf(x) < 1.3f && y < 3.4f) return true;
	for (int s = -1; s <= 1; s += 2) { float dx = x - 4.8f * s, dy = y - 2.4f; if (dx * dx + dy * dy < 0.95f * 0.95f) return true; }
	return false;
}

// ---------- الهيكل: جدران جانبية وخلفية ، أعمدة ، شرائط ، سقف مقوّس ، علم ----------
void KrustyKrabUnit::BuildShell()
{
	shell.Begin();
	Matte();
	UseTex(Tex("wood_wall.bmp"));
	TBox(-8, 0, -6, 8, KK_WH, -5.5f, 2.0f, 1, 1, 1);                    // الخلفي
	TBox(-8, 0, -6, -7.5f, KK_WH, 6, 2.0f, 1, 1, 1);                    // الأيسر
	TBox(7.5f, 0, -6, 8, KK_WH, 6, 2.0f, 1, 1, 1);                      // الأيمن
	UseTex(Tex("wood_floor.bmp"));                                      // ألواح داخلية أفتح
	TBox(-7.5f, 0, -5.5f, 7.5f, KK_WH, -5.46f, 2.0f, 0.85f, 0.75f, 0.65f);
	TBox(-7.5f, 0, -5.5f, -7.46f, KK_WH, 5.5f, 2.0f, 0.85f, 0.75f, 0.65f);
	TBox(7.46f, 0, -5.5f, 7.5f, KK_WH, 5.5f, 2.0f, 0.85f, 0.75f, 0.65f);
	NoTex();
	for (int sx = -1; sx <= 1; sx += 2)                                  // أعمدة الزوايا
		for (int sz = -1; sz <= 1; sz += 2)
			BoxMM(8.0f * sx - 0.2f, 0, 6.0f * sz - 0.2f, 8.0f * sx + 0.2f, KK_WH + 0.1f, 6.0f * sz + 0.2f, 0.22f, 0.13f, 0.07f);
	const float br = 0.20f, bg = 0.18f, bb = 0.16f;                       // شرائط معدنية
	BoxMM(-8.06f, 0.85f, -6.06f, 8.06f, 1.05f, -5.44f, br, bg, bb);
	BoxMM(-8.06f, 0.85f, -6.06f, -7.44f, 1.05f, 6.06f, br, bg, bb);
	BoxMM(7.44f, 0.85f, -6.06f, 8.06f, 1.05f, 6.06f, br, bg, bb);
	BoxMM(-8.06f, 4.0f, -6.06f, 8.06f, 4.2f, -5.44f, br, bg, bb);
	BoxMM(-8.06f, 4.0f, -6.06f, -7.44f, 4.2f, 6.06f, br, bg, bb);
	BoxMM(7.44f, 4.0f, -6.06f, 8.06f, 4.2f, 6.06f, br, bg, bb);

	// السقف المقوّس: قطع ناقص (z نصف قطره 6 ، y نصف قطره 2.8) على طول x ، بنسيج الألواح
	UseTex(Tex("wood_wall.bmp"));
	const int AS = 16;
	glColor3f(0.78f, 0.62f, 0.52f);
	for (int i = 0; i < AS; i++)
	{
		float a0 = PI * i / AS, a1 = PI * (i + 1) / AS;
		glBegin(GL_QUAD_STRIP);
		for (int k = 0; k < 2; k++)
		{
			float a = (k == 0) ? a0 : a1, z = 6.0f * cosf(a), y = KK_WH + 2.8f * sinf(a);
			glNormal3f(0, sinf(a) / 2.8f, cosf(a) / 6.0f);
			glTexCoord2f(-8.3f / 2.5f, a * 2.4f); glVertex3f(-8.3f, y, z);
			glTexCoord2f(8.3f / 2.5f, a * 2.4f);  glVertex3f(8.3f, y, z);
		}
		glEnd();
	}
	glColor3f(0.70f, 0.55f, 0.45f);                                       // الجداران الجانبيان تحت القوس
	for (int s = -1; s <= 1; s += 2)
	{
		glBegin(GL_TRIANGLE_FAN);
		glNormal3f((float)s, 0, 0);
		glTexCoord2f(0, KK_WH / 2); glVertex3f(8.0f * s, KK_WH, 0);
		for (int i = 0; i <= AS; i++) { float a = PI * i / AS, z = 6.0f * cosf(a), y = KK_WH + 2.8f * sinf(a); glTexCoord2f(z / 2, y / 2); glVertex3f(8.0f * s, y, z); }
		glEnd();
	}
	NoTex();
	// رمح علم فوق السقف
	Cyl(0, KK_WH + 2.7f, 0, 0.05f, 2.3f, 0.25f, 0.15f, 0.08f);
	glDisable(GL_LIGHTING);
	glBegin(GL_TRIANGLES); glColor3f(0.85f, 0.12f, 0.10f); glVertex3f(0.05f, KK_WH + 4.9f, 0); glVertex3f(0.05f, KK_WH + 4.1f, 0); glVertex3f(1.1f, KK_WH + 4.5f, 0); glEnd();
	glEnable(GL_LIGHTING);
	shell.End();
}

// ---------- الواجهة: جدار بخلايا (فتحات حقيقية) + حلقات النوافذ + اللافتة + زينة ----------
void KrustyKrabUnit::BuildFront()
{
	front.Begin();
	Matte();
	const float C = 0.25f;
	const int NX = 64, NY = 21;
	for (int face = 0; face < 2; face++)                                  // الوجه الخارجي z=6 والداخلي z=5.5
	{
		UseTex(Tex(face == 0 ? "wood_wall.bmp" : "wood_floor.bmp"));
		float z = face == 0 ? 6.0f : 5.5f;
		glColor3f(1, 1, 1);
		glBegin(GL_QUADS);
		glNormal3f(0, 0, face == 0 ? 1.0f : -1.0f);
		for (int ix = 0; ix < NX; ix++)
			for (int iy = 0; iy < NY; iy++)
			{
				float x0 = -8.0f + ix * C, y0 = iy * C, x1 = x0 + C, y1 = MinF(y0 + C, KK_WH);
				if (InHole(x0 + C / 2, y0 + C / 2)) continue;
				glTexCoord2f(x0 / 2, y0 / 2); glVertex3f(x0, y0, z); glTexCoord2f(x1 / 2, y0 / 2); glVertex3f(x1, y0, z);
				glTexCoord2f(x1 / 2, y1 / 2); glVertex3f(x1, y1, z); glTexCoord2f(x0 / 2, y1 / 2); glVertex3f(x0, y1, z);
			}
		glEnd();
	}
	NoTex();
	// حلقات النوافذ الدائرية المعدنية: حلقة أمامية وخلفية وأنبوب بينهما + براغي
	for (int s = -1; s <= 1; s += 2)
	{
		float cx = 4.8f * s;
		glColor3f(0.40f, 0.34f, 0.28f);
		glPushMatrix(); glTranslatef(cx, 2.4f, 6.015f); gluDisk(Quad(), 0.72f, 1.22f, 28, 1); glPopMatrix();
		glPushMatrix(); glTranslatef(cx, 2.4f, 5.485f); gluDisk(Quad(), 0.72f, 1.22f, 28, 1); glPopMatrix();
		glPushMatrix(); glTranslatef(cx, 2.4f, 5.5f); gluCylinder(Quad(), 0.72f, 0.72f, 0.5f, 28, 1); glPopMatrix();
		for (int k = 0; k < 8; k++) { float a = 2 * PI * k / 8; Ball(cx + 0.97f * cosf(a), 2.4f + 0.97f * sinf(a), 6.04f, 0.06f, 0.75f, 0.65f, 0.35f); }
	}
	// إطار الباب
	BoxMM(-1.55f, 0, 5.45f, -1.3f, 3.5f, 6.08f, 0.25f, 0.15f, 0.08f);
	BoxMM(1.3f, 0, 5.45f, 1.55f, 3.5f, 6.08f, 0.25f, 0.15f, 0.08f);
	BoxMM(-1.55f, 3.4f, 5.45f, 1.55f, 3.6f, 6.08f, 0.25f, 0.15f, 0.08f);
	// اللافتة: لوح خلفي + صورة السلطع (بقناع ألفا للزوايا المدورة)
	Box(0, 4.40f, 6.10f, 3.5f, 1.8f, 0.14f, 0.20f, 0.12f, 0.07f);
	UseTex(TexClamp("sign_krab.tga"));
	glEnable(GL_ALPHA_TEST); glAlphaFunc(GL_GREATER, 0.5f);
	glColor3f(1, 1, 1);
	glBegin(GL_QUADS);
		glNormal3f(0, 0, 1);
		glTexCoord2f(0, 0); glVertex3f(-1.65f, 3.55f, 6.18f); glTexCoord2f(1, 0); glVertex3f(1.65f, 3.55f, 6.18f);
		glTexCoord2f(1, 1); glVertex3f(1.65f, 5.20f, 6.18f); glTexCoord2f(0, 1); glVertex3f(-1.65f, 5.20f, 6.18f);
	glEnd();
	glDisable(GL_ALPHA_TEST); NoTex();
	// أطواق نجاة
	for (int s = -1; s <= 1; s += 2)
	{
		glPushMatrix(); glTranslatef(6.9f * s, 3.0f, 6.15f); Torus(0.55f, 0.17f, 12, 8, 0.85f, 0.12f, 0.10f, 0.95f, 0.95f, 0.95f); glPopMatrix();
	}
	// فوانيس بجانب الباب
	for (int s = -1; s <= 1; s += 2)
	{
		Box(2.1f * s, 3.35f, 6.15f, 0.12f, 0.5f, 0.12f, 0.15f, 0.1f, 0.06f);
		Material m(1, 0.9f, 0.6f, 1, 0.1f, 10); m.SetEmission(0.9f, 0.7f, 0.3f); m.Apply();
		glPushMatrix(); glTranslatef(2.1f * s, 2.95f, 6.3f); gluSphere(Quad(), 0.22f, 12, 10); glPopMatrix();
		Matte();
	}
	// رايات ملونة على حافة السقف
	glDisable(GL_LIGHTING);
	const float fc[4][3] = { {0.90f, 0.15f, 0.10f}, {0.95f, 0.80f, 0.15f}, {0.15f, 0.40f, 0.85f}, {0.95f, 0.95f, 0.95f} };
	for (int k = 0; k < 16; k++)
	{
		float x = -7.2f + k * 0.96f;
		if (fabsf(x) < 1.9f) continue;
		float y = KK_WH + 0.05f - 0.4f * (1 - (x / 7.6f) * (x / 7.6f));
		glColor3fv(fc[k % 4]);
		glBegin(GL_TRIANGLES); glVertex3f(x - 0.38f, y, 6.25f); glVertex3f(x + 0.38f, y, 6.25f); glVertex3f(x, y - 0.65f, 6.25f); glEnd();
	}
	glEnable(GL_LIGHTING);
	// رصيف خشبي أمام المطعم (ألواح)
	UseTex(Tex("wood_floor.bmp"));
	glColor3f(1.0f, 0.93f, 0.84f);
	glBegin(GL_QUADS);
		glNormal3f(0, 1, 0);
		glTexCoord2f(-4.25f, 3.1f);  glVertex3f(-8.5f, 0.03f, 6.2f);  glTexCoord2f(-4.25f, 6.25f); glVertex3f(-8.5f, 0.03f, 12.5f);
		glTexCoord2f(4.25f, 6.25f);  glVertex3f(8.5f, 0.03f, 12.5f);  glTexCoord2f(4.25f, 3.1f);  glVertex3f(8.5f, 0.03f, 6.2f);
	glEnd();
	NoTex();
	front.End();
}

void KrustyKrabUnit::BuildFloor()
{
	floor.Begin();
	Matte();
	UseTex(Tex("wood_floor.bmp"));                                         // الأرضية: خلايا 1×1 (لتُضاء جيداً)
	glColor3f(1, 1, 1);
	glNormal3f(0, 1, 0);
	glBegin(GL_QUADS);
	for (int ix = -7; ix < 8; ix++)
		for (int iz = -5; iz < 6; iz++)
		{
			glTexCoord2f(ix / 2.0f, (iz + 1) / 2.0f);        glVertex3f(ix + 0.0f, 0.01f, iz + 1.0f);
			glTexCoord2f((ix + 1) / 2.0f, (iz + 1) / 2.0f);  glVertex3f(ix + 1.0f, 0.01f, iz + 1.0f);
			glTexCoord2f((ix + 1) / 2.0f, iz / 2.0f);        glVertex3f(ix + 1.0f, 0.01f, iz + 0.0f);
			glTexCoord2f(ix / 2.0f, iz / 2.0f);              glVertex3f(ix + 0.0f, 0.01f, iz + 0.0f);
		}
	glEnd();
	NoTex();
	floor.End();
}

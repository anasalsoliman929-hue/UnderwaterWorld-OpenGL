#include "Common.h"
#include "Sections/AmusementPark/AmusementParkUnit.h"
#include "Core/DrawUtils.h"
#include "Sound.h"

static const float PV_WH = 4.0f;          // ارتفاع جدران الصالة

// ============================================================
//  أثاث الصالة
// ============================================================
void ArcadeFurniture::Build()
{
	list.Begin();
	Matte();
	// آلات الأركيد الخمس
	const float ac[5][3] = { {0.55f, 0.1f, 0.6f}, {0.1f, 0.35f, 0.7f}, {0.75f, 0.15f, 0.2f}, {0.1f, 0.55f, 0.35f}, {0.8f, 0.5f, 0.1f} };
	for (int k = 0; k < 5; k++)
	{
		float x = -6.4f + 2.0f * k; const float* c = ac[k];
		Box(x, 1.15f, -17.6f, 1.4f, 2.3f, 1.0f, c[0], c[1], c[2]);
		Box(x, 1.0f, -16.95f, 1.4f, 0.12f, 0.5f, 0.12f, 0.12f, 0.15f);                 // لوحة التحكم
		Cyl(x - 0.3f, 1.06f, -16.95f, 0.03f, 0.28f, 0.7f, 0.7f, 0.72f); Ball(x - 0.3f, 1.4f, -16.95f, 0.07f, 0.9f, 0.1f, 0.1f);
		Ball(x + 0.15f, 1.09f, -16.95f, 0.06f, 0.95f, 0.85f, 0.1f); Ball(x + 0.35f, 1.09f, -16.95f, 0.06f, 0.2f, 0.8f, 0.95f);
		glDisable(GL_LIGHTING);                                                        // اللافتة العلوية وشاشة متوهجة
		glColor3f(c[0] * 1.6f, c[1] * 1.6f, c[2] * 1.6f); glBegin(GL_QUADS); glVertex3f(x - 0.65f, 2.0f, -17.09f); glVertex3f(x + 0.65f, 2.0f, -17.09f); glVertex3f(x + 0.65f, 2.3f, -17.09f); glVertex3f(x - 0.65f, 2.3f, -17.09f); glEnd();
		UseTex(TexClamp((k % 2) ? "arcade2.bmp" : "arcade1.bmp")); glColor3f(1, 1, 1);
		glBegin(GL_QUADS);
			glTexCoord2f(0, 0); glVertex3f(x - 0.55f, 1.2f, -17.08f); glTexCoord2f(1, 0); glVertex3f(x + 0.55f, 1.2f, -17.08f);
			glTexCoord2f(1, 1); glVertex3f(x + 0.55f, 1.9f, -17.08f); glTexCoord2f(0, 1); glVertex3f(x - 0.55f, 1.9f, -17.08f);
		glEnd();
		NoTex(); glEnable(GL_LIGHTING);
	}
	// آلة المخلب: قاعدة ، إطار ، جوائز
	Box(2.7f, 0.5f, -13.1f, 1.8f, 1.0f, 1.8f, 0.85f, 0.2f, 0.35f);
	Box(2.7f, 2.65f, -13.1f, 1.8f, 0.3f, 1.8f, 0.85f, 0.2f, 0.35f);
	for (int cx = 0; cx < 2; cx++) for (int cz = 0; cz < 2; cz++) Box(1.85f + 1.7f * cx, 1.75f, -13.95f + 1.7f * cz, 0.1f, 1.5f, 0.1f, 0.9f, 0.9f, 0.95f);
	const float pz[6][3] = { {0.95f, 0.4f, 0.5f}, {0.4f, 0.8f, 0.95f}, {0.95f, 0.85f, 0.3f}, {0.6f, 0.9f, 0.5f}, {0.8f, 0.5f, 0.95f}, {1.0f, 0.6f, 0.2f} };
	for (int k = 0; k < 6; k++) Ball(2.2f + 0.45f * (k % 3), 1.2f + 0.05f * (k % 2), -13.6f + 0.6f * (k / 3), 0.22f, pz[k][0], pz[k][1], pz[k][2]);
	// رفوف الجوائز على الجدار الأيسر
	for (int s = 0; s < 3; s++)
	{
		Box(-7.35f, 0.8f + 0.8f * s, -14.0f, 0.5f, 0.07f, 6.0f, 0.45f, 0.28f, 0.14f);
		for (int k = 0; k < 10; k++) { const float* c = pz[(k + s) % 6]; Ball(-7.3f, 0.8f + 0.8f * s + 0.25f, -16.7f + 0.6f * k, 0.22f, c[0], c[1], c[2]); }
	}
	// الكاونتر والكاشير
	UseTex(Tex("wood_floor.bmp"));
	TBox(0.5f, 0, -11.2f, 3.5f, 1.0f, -10.2f, 1.2f, 0.8f, 0.5f, 0.7f);
	TBox(0.4f, 1.0f, -11.3f, 3.6f, 1.08f, -10.1f, 1.2f, 1.0f, 0.9f, 1.0f);
	NoTex();
	Box(2.6f, 1.3f, -10.7f, 0.6f, 0.45f, 0.5f, 0.55f, 0.55f, 0.6f); Box(2.6f, 1.7f, -10.55f, 0.5f, 0.3f, 0.05f, 0.1f, 0.35f, 0.2f);
	Cyl(1.2f, 1.08f, -10.7f, 0.2f, 0.12f, 0.95f, 0.85f, 0.3f);
	list.End();
}

void ArcadeFurniture::Draw() const
{
	list.Call();
	Matte();
	// مخلب آلة الألعاب يتحرك يميناً ويساراً
	float cx = 2.7f + 0.45f * sinf(time * 1.1f);
	Cyl(cx, 2.05f, -13.1f, 0.03f, 0.45f, 0.5f, 0.5f, 0.55f);
	for (int s = -1; s <= 1; s += 2) { glPushMatrix(); glTranslatef(cx, 2.05f, -13.1f); glRotatef(25.0f * s, 0, 0, 1); Box(0.0f, -0.1f, 0, 0.05f, 0.3f, 0.05f, 0.7f, 0.7f, 0.75f); glPopMatrix(); }
}

void ArcadeFurniture::DrawGlass() const
{
	glColor4f(0.6f, 0.9f, 1.0f, 0.22f);
	glBegin(GL_QUADS);
	glVertex3f(1.85f, 1.0f, -12.25f); glVertex3f(3.55f, 1.0f, -12.25f); glVertex3f(3.55f, 2.5f, -12.25f); glVertex3f(1.85f, 2.5f, -12.25f);
	glVertex3f(1.85f, 1.0f, -13.95f); glVertex3f(3.55f, 1.0f, -13.95f); glVertex3f(3.55f, 2.5f, -13.95f); glVertex3f(1.85f, 2.5f, -13.95f);
	glVertex3f(1.85f, 1.0f, -13.95f); glVertex3f(1.85f, 1.0f, -12.25f); glVertex3f(1.85f, 2.5f, -12.25f); glVertex3f(1.85f, 2.5f, -13.95f);
	glVertex3f(3.55f, 1.0f, -13.95f); glVertex3f(3.55f, 1.0f, -12.25f); glVertex3f(3.55f, 2.5f, -12.25f); glVertex3f(3.55f, 2.5f, -13.95f);
	glEnd();
}

void ArcadeFurniture::RegisterColliders(const HomeUnitBase& home, World& world) const
{
	home.Wall(world, -7.1f, 0, -18.1f, 2.3f, 2.5f, -17.0f);                 // آلات الأركيد
	home.Wall(world, 1.8f, 0, -14.0f, 3.6f, 2.5f, -12.2f);                  // آلة المخلب
	home.Wall(world, -7.6f, 0, -17.0f, -7.0f, 3.0f, -11.0f);                // رفوف الجوائز
	home.Wall(world, 0.5f, 0, -11.2f, 3.5f, 1.5f, -10.2f);                  // الكاونتر
}

// ============================================================
//  مدينة الألعاب
// ============================================================
void AmusementParkUnit::Build()
{
	BuildFence();
	BuildArch();
	BuildHall();
	wheel.Build();
	furniture.Build();
	door.SetSounds("fx_door_slide.wav", "fx_door_slide.wav");        // باب إلكتروني منزلق

	PlaceLight(light, -2.0f, 3.3f, -14.0f);
	light.SetColor(1.0f, 0.88f, 0.95f);
	light.attConst = 1.0f; light.attLinear = 0.08f; light.attQuad = 0.012f;
	light.enabled = true;
	chCar = Sound::StartLoop("loop_carousel.wav", 0.0f);
	chWheel = Sound::StartLoop("loop_wheel.wav", 0.0f);
	chArcade = Sound::StartLoop("loop_arcade.wav", 0.0f);
}

void AmusementParkUnit::RegisterColliders(World& world)
{
	// الصالة: جدران
	Wall(world, -8, 0, -18.5f, 4, PV_WH, -18.1f);
	Wall(world, -8, 0, -18.5f, -7.6f, PV_WH, -9.5f);
	Wall(world, 3.6f, 0, -18.5f, 4, PV_WH, -9.5f);
	Wall(world, -8, 0, -9.9f, -3.2f, PV_WH, -9.5f);
	Wall(world, -0.8f, 0, -9.9f, 4, PV_WH, -9.5f);
	Wall(world, -3.2f, 2.8f, -9.9f, -0.8f, PV_WH, -9.5f);              // فوق الباب
	Wall(world, -7.6f, PV_WH - 0.35f, -18.1f, 3.6f, PV_WH + 0.5f, -9.9f);   // السقف (للكاميرا)
	furniture.RegisterColliders(*this, world);
	door.Init(world, ToWorldBox(-3.2f, 0, -9.9f, -0.8f, 2.8f, -9.5f), -100.0f);
	// الخارج
	RoundWall(world, -9.0f, 4.0f, 4.8f, 0, 4.0f);                    // الدوّامة
	for (int sx = -1; sx <= 1; sx += 2) for (int sz = -1; sz <= 1; sz += 2)
		Wall(world, 12.0f + 5.0f * sx - 0.7f, 0, 6.0f + 1.1f * sz - 0.7f, 12.0f + 5.0f * sx + 0.7f, 1.2f, 6.0f + 1.1f * sz + 0.7f);   // أقدام الدولاب
	Wall(world, -3.9f, 0, 15.3f, -2.5f, 5.0f, 16.7f);                  // عمودا القوس
	Wall(world, 2.5f, 0, 15.3f, 3.9f, 5.0f, 16.7f);
	float x0, z0, x1, z1;
	for (int k = 0; FenceRun(k, x0, z0, x1, z1); k++) Wall(world, x0 - 0.12f, 0, z0 - 0.12f, x1 + 0.12f, 1.7f, z1 + 0.12f);      // السور
}

// موسيقى الدوّامة وصوت الدولاب تقويان بالاقتراب ، موسيقى الأركيد داخل الصالة ، ومؤثرات عشوائية (عملة، مخلب، قنديل بحر)
void AmusementParkUnit::SoundsLocal(float lx, float lz, float dt)
{
	bool in = ContainsLocal(lx, lz);
	Sound::SetLoopVolume(chCar, carousel.On() ? 0.85f * Clamp(1.0f - Dist(lx, lz, -9, 4) / 34.0f, 0.0f, 1.0f) * (in ? 0.3f : 1.0f) : 0.0f);
	Sound::SetLoopVolume(chWheel, wheel.On() ? 0.6f * Clamp(1.0f - Dist(lx, lz, 12, 6) / 26.0f, 0.0f, 1.0f) * (in ? 0.3f : 1.0f) : 0.0f);
	Sound::SetLoopVolume(chArcade, in ? 0.85f : 0.3f * Clamp(1.0f - Dist(lx, lz, -2, -9.7f) / 12.0f, 0.0f, 1.0f));
	fxTimer -= dt;
	if (fxTimer <= 0 && ZoneLocal(lx, lz))
	{
		fxTimer = 4.0f + 5.0f * Rand01(fxN * 3 + 1);
		int k = (int)(Rand01(fxN * 3 + 2) * 2.99f); fxN++;
		if (in) Sound::PlayEffect(k == 0 ? "fx_coin.wav" : (k == 1 ? "fx_bleep.wav" : "fx_claw.wav"), 0.45f);
		else Sound::PlayEffect("fx_jelly.wav", 0.35f, 0.9f + 0.2f * Rand01(fxN));
	}
}

void AmusementParkUnit::Update(float dt)
{
	time += dt;
	door.Update(dt); carousel.Update(dt); wheel.Update(dt); furniture.Update(dt);
}

bool AmusementParkUnit::InteractLocal(float lx, float lz)
{
	if (Dist(lx, lz, -2.0f, -8.0f) < 3.2f) { door.Toggle(); return true; }
	if (Dist(lx, lz, -9.0f, 4.0f) < 7.0f)  { carousel.Toggle(); Sound::PlayEffect(carousel.On() ? "fx_machine_on.wav" : "fx_machine_off.wav", 0.8f); return true; }
	if (Dist(lx, lz, 12.0f, 6.0f) < 9.0f)  { wheel.Toggle(); Sound::PlayEffect(wheel.On() ? "fx_machine_on.wav" : "fx_machine_off.wav", 0.8f); return true; }
	return false;
}
const char* AmusementParkUnit::PromptLocal(float lx, float lz) const
{
	if (Dist(lx, lz, -2.0f, -8.0f) < 3.2f) return door.IsOpen() ? "close the arcade door" : "open the arcade door";
	if (Dist(lx, lz, -9.0f, 4.0f) < 7.0f)  return carousel.On() ? "stop the carousel" : "start the carousel";
	if (Dist(lx, lz, 12.0f, 6.0f) < 9.0f)  return wheel.On() ? "stop the ferris wheel" : "start the ferris wheel";
	return NULL;
}

void AmusementParkUnit::DrawOpaque() const
{
	fence.Call(); arch.Call(); hall.Call();
	furniture.Draw();
	Matte();
	glPushMatrix(); glTranslatef(-9.0f, 0, 4.0f); carousel.Draw(); glPopMatrix();
	glPushMatrix(); glTranslatef(12.0f, 0, 6.0f); wheel.Draw(); glPopMatrix();

	// لوح باب الصالة
	glPushMatrix();
		glTranslatef(-3.2f, 0, -9.7f);
		glRotatef(door.angle, 0, 1, 0);
		UseTex(Tex("wood_floor.bmp"));
		TBox(0, 0, -0.06f, 2.4f, 2.8f, 0.06f, 1.5f, 0.95f, 0.45f, 0.75f);
		NoTex();
		Ball(2.05f, 1.2f, 0.12f, 0.1f, 0.95f, 0.85f, 0.3f);
	glPopMatrix();
}

void AmusementParkUnit::DrawTransparent() const
{
	SoftRect(-8.0f, -18.5f, 4.0f, -9.5f, 0.05f, 2.0f, 0.40f);          // ظل الصالة
	SoftDisc(-9.0f, 0.05f, 4.0f, 4.5f, 7.0f, 0.4f);                    // ظل الدوّامة
	glDisable(GL_LIGHTING);
	furniture.DrawGlass();
	// قناديل البحر العائمة
	static const float jp[6][3] = { {-12, 9, -2}, {6, 12, -6}, {18, 8, 10}, {-4, 11, 22}, {24, 10, -6}, {-20, 13, 14} };
	for (int i = 0; i < 6; i++) Jelly(jp[i][0], jp[i][1], jp[i][2], i * 1.7f);
	glLineWidth(1.0f);
	glEnable(GL_LIGHTING);
}

// قنديل بحر: جرس نصف كروي ينبض (قطع بمستوى) + مجسات متموجة
void AmusementParkUnit::Jelly(float x, float y, float z, float ph) const
{
	float pulse = 0.85f + 0.2f * sinf(time * 2.0f + ph);
	glPushMatrix();
	glTranslatef(x + 1.5f * sinf(time * 0.3f + ph), y + 0.8f * sinf(time * 0.6f + ph), z + 1.5f * cosf(time * 0.25f + ph));
	glEnable(GL_CLIP_PLANE0);
	double pl[4] = {0, 1, 0, 0};
	glClipPlane(GL_CLIP_PLANE0, pl);
	glPushMatrix(); glScalef(1.3f, pulse, 1.3f); glColor4f(1.0f, 0.55f, 0.85f, 0.5f); gluSphere(Quad(), 1.0f, 18, 10); glPopMatrix();
	glDisable(GL_CLIP_PLANE0);
	glLineWidth(2.0f);
	glColor4f(1.0f, 0.72f, 0.92f, 0.6f);
	for (int k = 0; k < 8; k++)
	{
		float a = 2.0f * PI * k / 8;
		glBegin(GL_LINE_STRIP);
		for (int j = 0; j <= 8; j++)
		{
			float t = j / 8.0f, w = 0.25f * sinf(time * 2.5f + ph + t * 5.0f + k);
			glVertex3f(1.15f * cosf(a) * (1.0f - 0.3f * t) + w, -t * 3.0f, 1.15f * sinf(a) * (1.0f - 0.3f * t) + w * 0.6f);
		}
		glEnd();
	}
	glPopMatrix();
}

void AmusementParkUnit::Pyramid(float x0, float z0, float x1, float z1, float y0, float ax, float ay, float az, int n)
{
	float cx = (x0 + x1) / 2, cz = (z0 + z1) / 2;
	const float px[5] = {x0, x1, x1, x0, x0}, pz[5] = {z0, z0, z1, z1, z0};
	glBegin(GL_TRIANGLES);
	for (int e = 0; e < 4; e++)
		for (int i = 0; i < n; i++)
		{
			float t0 = (float)i / n, t1 = (float)(i + 1) / n;
			float bx0 = px[e] + (px[e + 1] - px[e]) * t0, bz0 = pz[e] + (pz[e + 1] - pz[e]) * t0;
			float bx1 = px[e] + (px[e + 1] - px[e]) * t1, bz1 = pz[e] + (pz[e + 1] - pz[e]) * t1;
			float ux = bx1 - bx0, uz = bz1 - bz0, vx = ax - bx0, vy = ay - y0, vz = az - bz0;
			float nx = -uz * vy, ny = uz * vx - ux * vz, nz = ux * vy;                     // u × v  (u.y = 0)
			float mx = (bx0 + bx1) / 2 - cx, mz = (bz0 + bz1) / 2 - cz;
			if (nx * mx + nz * mz < 0) { nx = -nx; ny = -ny; nz = -nz; float tx = bx0, tz = bz0; bx0 = bx1; bz0 = bz1; bx1 = tx; bz1 = tz; }
			if ((i + e) % 2) glColor3f(0.95f, 0.95f, 0.95f); else glColor3f(0.9f, 0.15f, 0.2f);
			glNormal3f(nx, ny, nz);
			glVertex3f(bx0, y0, bz0); glVertex3f(bx1, y0, bz1); glVertex3f(ax, ay, az);
		}
	glEnd();
}

// السور: خمسة أضلاع ، والفتحة الوحيدة عند القوس (x بين -3.6 و 3.6)
bool AmusementParkUnit::FenceRun(int k, float& x0, float& z0, float& x1, float& z1)
{
	static const float r[5][4] = {{-20, 16, -3.6f, 16}, {3.6f, 16, 20, 16}, {-20, -21, 20, -21}, {-20, -21, -20, 16}, {20, -21, 20, 16}};
	if (k >= 5) return false;
	x0 = r[k][0]; z0 = r[k][1]; x1 = r[k][2]; z1 = r[k][3];
	return true;
}
void AmusementParkUnit::BuildFence()                             // ألواح مدببة وعارضتان وعمود كل مترين ونصف تقريباً
{
	fence.Begin();
	Matte();
	float x0, z0, x1, z1;
	for (int k = 0; FenceRun(k, x0, z0, x1, z1); k++)
	{
		float len = Dist(x0, z0, x1, z1);
		int posts = (int)(len / 2.5f + 0.5f), n = (int)(len / 0.42f);
		glPushMatrix();
		glTranslatef(x0, 0, z0); if (z1 > z0) glRotatef(-90, 0, 1, 0);           // الضلع على طول x محلياً
		Box(len / 2, 0.45f, 0, len, 0.11f, 0.06f, 0.52f, 0.35f, 0.20f); Box(len / 2, 1.10f, 0, len, 0.11f, 0.06f, 0.52f, 0.35f, 0.20f);
		for (int i = 0; i <= posts; i++) { float x = len * i / posts; Box(x, 0.80f, 0, 0.20f, 1.60f, 0.20f, 0.45f, 0.29f, 0.16f); Ball(x, 1.66f, 0, 0.13f, 0.95f, 0.72f, 0.30f); }
		for (int i = 0; i < n; i++)
		{
			float x = len * (i + 0.5f) / n, h = 1.28f + 0.10f * Rand01(i * 7 + k * 31), c = 0.86f + 0.16f * Rand01(i * 3 + k), w = 0.13f;
			Box(x, 0.08f + h / 2 - 0.08f, 0.05f, 2 * w, h, 0.035f, 0.80f * c, 0.60f * c, 0.38f * c);
			glBegin(GL_TRIANGLES); glNormal3f(0, 0, 1); glVertex3f(x - w, h, 0.05f); glVertex3f(x + w, h, 0.05f); glVertex3f(x, h + 0.17f, 0.05f); glEnd();      // رأس مدبب
		}
		glPopMatrix();
	}
	fence.End();
}

void AmusementParkUnit::BuildArch()
{
	arch.Begin();
	Matte();
	const float cc[4][3] = { {0.95f, 0.45f, 0.30f}, {0.90f, 0.35f, 0.55f}, {0.55f, 0.30f, 0.75f}, {0.95f, 0.80f, 0.25f} };
	for (int k = 0; k <= 12; k++)
	{
		float a = PI * k / 12, x = 3.2f * cosf(a), y = 3.2f + 3.2f * sinf(a);
		const float* c = cc[k % 4];
		Ball(x, y, 16.0f, 0.6f, c[0], c[1], c[2]);
		if (k % 2 == 0) Ball(x * 1.0f, y + 0.5f, 16.0f, 0.3f, c[0] * 0.8f, c[1] * 0.8f, c[2] * 0.8f);
	}
	for (int s = -1; s <= 1; s += 2) for (int k = 0; k < 6; k++)
	{
		const float* c = cc[(k + (s > 0)) % 4];
		Ball(3.2f * s + 0.2f * ((k % 2) ? 1 : -1), 0.5f + k * 0.55f, 16.0f, 0.65f - 0.03f * k, c[0], c[1], c[2]);
	}
	Cyl(-1.6f, 4.0f, 16.0f, 0.03f, 1.8f, 0.3f, 0.3f, 0.3f); Cyl(1.6f, 4.0f, 16.0f, 0.03f, 1.8f, 0.3f, 0.3f, 0.3f);
	Box(0, 3.55f, 16.0f, 3.5f, 1.4f, 0.1f, 0.2f, 0.12f, 0.07f);
	UseTex(TexClamp("sign_park.tga")); glEnable(GL_ALPHA_TEST); glAlphaFunc(GL_GREATER, 0.5f); glColor3f(1, 1, 1);
	glBegin(GL_QUADS);
		glNormal3f(0, 0, 1);  glTexCoord2f(0, 0); glVertex3f(-1.7f, 2.9f, 16.07f); glTexCoord2f(1, 0); glVertex3f(1.7f, 2.9f, 16.07f); glTexCoord2f(1, 1); glVertex3f(1.7f, 4.2f, 16.07f); glTexCoord2f(0, 1); glVertex3f(-1.7f, 4.2f, 16.07f);
		glNormal3f(0, 0, -1); glTexCoord2f(1, 0); glVertex3f(1.7f, 2.9f, 15.93f); glTexCoord2f(0, 0); glVertex3f(-1.7f, 2.9f, 15.93f); glTexCoord2f(0, 1); glVertex3f(-1.7f, 4.2f, 15.93f); glTexCoord2f(1, 1); glVertex3f(1.7f, 4.2f, 15.93f);
	glEnd();
	glDisable(GL_ALPHA_TEST); NoTex();
	arch.End();
}

void AmusementParkUnit::BuildHall()
{
	hall.Begin();
	Matte();
	// ---------- صالة الألعاب: الجدران بورق جدران أزرق ----------
	UseTex(Tex("wallpaper.bmp"));
	TBox(-8, 0, -18.5f, 4, PV_WH, -18.1f, 2.0f, 0.65f, 0.8f, 1.0f);
	TBox(-8, 0, -18.5f, -7.6f, PV_WH, -9.5f, 2.0f, 0.65f, 0.8f, 1.0f);
	TBox(3.6f, 0, -18.5f, 4, PV_WH, -9.5f, 2.0f, 0.65f, 0.8f, 1.0f);
	TBox(-8, 0, -9.9f, -3.2f, PV_WH, -9.5f, 2.0f, 0.65f, 0.8f, 1.0f);
	TBox(-0.8f, 0, -9.9f, 4, PV_WH, -9.5f, 2.0f, 0.65f, 0.8f, 1.0f);
	TBox(-3.2f, 2.8f, -9.9f, -0.8f, PV_WH, -9.5f, 2.0f, 0.65f, 0.8f, 1.0f);
	NoTex();
	BoxMM(-7.6f, 0, -18.1f, 3.6f, 0.3f, -18.02f, 0.25f, 0.15f, 0.35f);                // شريط سفلي على الجدران الداخلية
	BoxMM(-7.6f, 0, -18.1f, -7.52f, 0.3f, -9.9f, 0.25f, 0.15f, 0.35f);
	BoxMM(3.52f, 0, -18.1f, 3.6f, 0.3f, -9.9f, 0.25f, 0.15f, 0.35f);
	BoxMM(-7.6f, 0, -9.98f, -3.2f, 0.3f, -9.9f, 0.25f, 0.15f, 0.35f);
	BoxMM(-0.8f, 0, -9.98f, 3.6f, 0.3f, -9.9f, 0.25f, 0.15f, 0.35f);
	BoxMM(-8.05f, PV_WH - 0.15f, -18.55f, 4.05f, PV_WH, -9.45f, 0.95f, 0.35f, 0.55f);  // إفريز علوي
	Pyramid(-8.6f, -19.1f, 4.6f, -8.9f, PV_WH, -2.0f, PV_WH + 3.6f, -14.0f, 8);       // سقف الخيمة المخطط
	Cyl(-2.0f, PV_WH + 3.55f, -14.0f, 0.04f, 1.0f, 0.7f, 0.7f, 0.7f);
	glDisable(GL_LIGHTING); glBegin(GL_TRIANGLES); glColor3f(0.95f, 0.8f, 0.15f);
	glVertex3f(-1.96f, PV_WH + 4.5f, -14.0f); glVertex3f(-1.96f, PV_WH + 3.9f, -14.0f); glVertex3f(-0.9f, PV_WH + 4.2f, -14.0f); glEnd(); glEnable(GL_LIGHTING);
	// لافتة ARCADE فوق الباب
	UseTex(TexClamp("sign_arcade.tga")); glEnable(GL_ALPHA_TEST); glAlphaFunc(GL_GREATER, 0.5f); glColor3f(1, 1, 1);
	glBegin(GL_QUADS); glNormal3f(0, 0, 1);
		glTexCoord2f(0, 0); glVertex3f(-3.4f, 2.9f, -9.45f); glTexCoord2f(1, 0); glVertex3f(-0.6f, 2.9f, -9.45f); glTexCoord2f(1, 1); glVertex3f(-0.6f, 3.9f, -9.45f); glTexCoord2f(0, 1); glVertex3f(-3.4f, 3.9f, -9.45f);
	glEnd();
	glDisable(GL_ALPHA_TEST); NoTex();
	BoxMM(-3.45f, 0, -9.95f, -3.2f, 2.9f, -9.45f, 0.25f, 0.15f, 0.35f);               // إطار الباب
	BoxMM(-0.8f, 0, -9.95f, -0.55f, 2.9f, -9.45f, 0.25f, 0.15f, 0.35f);
	UseTex(Tex("tiles.bmp")); glColor3f(1, 1, 1); glNormal3f(0, 1, 0);
	glBegin(GL_QUADS);
	for (int ix = -8; ix < 4; ix++) for (int iz = -19; iz < -10; iz++)
	{
		glTexCoord2f(ix / 4.0f, (iz + 1) / 4.0f);       glVertex3f(ix + 0.0f, 0.03f, iz + 1.0f);
		glTexCoord2f((ix + 1) / 4.0f, (iz + 1) / 4.0f); glVertex3f(ix + 1.0f, 0.03f, iz + 1.0f);
		glTexCoord2f((ix + 1) / 4.0f, iz / 4.0f);       glVertex3f(ix + 1.0f, 0.03f, iz + 0.0f);
		glTexCoord2f(ix / 4.0f, iz / 4.0f);             glVertex3f(ix + 0.0f, 0.03f, iz + 0.0f);
	}
	glEnd();
	NoTex();
	hall.End();
}

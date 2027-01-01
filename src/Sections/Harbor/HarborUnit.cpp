#include "Common.h"
#include "Sections/Harbor/HarborUnit.h"
#include "Core/DrawUtils.h"
#include "World/Lake.h"
#include "Sound.h"

// الرصيف على شكل حرف L (محلياً): منحدر z من 6.5 إلى 8.5 ، الممر الرئيسي حتى 24 ، والذراع شرقاً
static const float DECK = 0.5f, PX = 2.2f, RAMP0 = 6.5f, RAMP1 = 8.5f, ARM_X = 12.0f, ARM_Z0 = 20.5f, ARM_Z1 = 24.0f;

HarborUnit::HarborUnit() : time(0), chAmb(-1), chRocket(-1), hornTimer(9.0f), prevState(0) {}

bool HarborUnit::OnDeck(float lx, float lz) { return (fabsf(lx) < PX + 0.1f && lz > RAMP0 && lz < ARM_Z1 + 0.1f) || (lx > 0 && lx < ARM_X + 0.1f && lz > ARM_Z0 - 0.1f && lz < ARM_Z1 + 0.1f); }
float HarborUnit::FloorLocal(float lx, float lz) const { return OnDeck(lx, lz) ? DECK * Clamp((lz - RAMP0) / (RAMP1 - RAMP0), 0.0f, 1.0f) : -1000.0f; }

void HarborUnit::Build()
{
	BuildPier();
	BuildProps();
	BuildLaunchPad();
	BuildLighthouse();

	PlaceLight(lantern, 2.0f, 3.0f, 20.2f);
	lantern.SetColor(1.0f, 0.80f, 0.45f);
	lantern.attConst = 1.0f; lantern.attLinear = 0.10f; lantern.attQuad = 0.02f;
	lantern.enabled = true;
	beam.SetColor(1.0f, 0.95f, 0.65f);                                  // ضوء بقعي (Spot) للفنار يدور ويضيء القاع
	beam.attConst = 1.0f; beam.attLinear = 0.015f; beam.attQuad = 0.0f;
	AimBeam();
	beam.enabled = true;
	chAmb = Sound::StartLoop("amb_harbor.wav", 0.0f);
}

void HarborUnit::RegisterColliders(World& world)
{
	// سور غير مرئي على حواف الرصيف: اللاعب لا يسقط في الماء والمركبات لا تدخل تحته
	const float y0 = -3.0f, y1 = 1.9f, t = 0.15f, e = PX + 0.05f;
	Wall(world, -e - t, y0, RAMP0, -e, y1, ARM_Z1 + 0.05f + t);
	Wall(world, e, y0, RAMP0, e + t, y1, ARM_Z0 - 0.05f);
	Wall(world, e, y0, ARM_Z0 - 0.05f - t, ARM_X + 0.05f + t, y1, ARM_Z0 - 0.05f);
	Wall(world, ARM_X + 0.05f, y0, ARM_Z0 - 0.05f - t, ARM_X + 0.05f + t, y1, ARM_Z1 + 0.05f + t);
	Wall(world, -e - t, y0, ARM_Z1 + 0.05f, ARM_X + 0.05f + t, y1, ARM_Z1 + 0.05f + t);
	Wall(world, -PX, -1.0f, RAMP1, PX, DECK - 0.05f, ARM_Z1);           // سطح الرصيف (للكاميرا)
	Wall(world, PX, -1.0f, ARM_Z0, ARM_X, DECK - 0.05f, ARM_Z1);
	for (int s = -1; s <= 1; s += 2) Wall(world, 0.78f * s - 0.12f, 0, 5.2f, 0.78f * s + 0.12f, 1.1f, 5.44f);     // وتدان: يمر المشاة لا السيارة
	for (int s = -1; s <= 1; s += 2) Wall(world, 2.55f * s - 0.2f, 0, 5.1f, 2.55f * s + 0.2f, 5.0f, 5.5f);        // عمودا اللافتة
	// على الرصيف وحوله
	Wall(world, 10.4f, 0, 20.5f, 12.0f, 2.6f, 21.7f);                   // صناديق
	Wall(world, -2.2f, 0, 22.8f, -1.2f, 1.7f, 24.0f);                   // برميل
	Wall(world, 7.6f, 0, 5.1f, 9.4f, 6.0f, 6.9f);                       // الرافعة
	Wall(world, 4.0f, 0, 5.2f, 5.9f, 2.3f, 6.8f);                       // صناديق الشاطئ
	RoundWall(world, 18.0f, -8.0f, 2.0f, 0, 14.0f);                     // الفنار
	Wall(world, 11.2f, 0, -2.0f, 11.8f, 7.0f, 0.0f);                    // برج الخدمة
}

// أمواج وصرير ، بوق الفنار كل 17 ثانية ، وصوت الصاروخ (محركات المركبات في DrivableUnit)
void HarborUnit::SoundsLocal(float lx, float lz, float dt)
{
	Sound::SetLoopVolume(chAmb, 0.7f * Clamp(1.0f - Dist(lx, lz, 0, 16) / 50.0f, 0.0f, 1.0f));
	hornTimer += dt;
	if (hornTimer > 17.0f) { hornTimer = 0; Sound::PlayEffect("fx_foghorn.wav", 0.85f * Clamp(1.0f - Dist(lx, lz, 18, -8) / 100.0f, 0.1f, 1.0f)); }
	int st = rocket.State();
	if (st != prevState)
	{
		if (st == 2) { Sound::PlayEffect("fx_ignite.wav", 0.9f); chRocket = Sound::StartLoop("loop_rocket.wav", 0.0f); }
		if (st != 2 && chRocket >= 0) { Sound::StopLoop(chRocket); chRocket = -1; }
		prevState = st;
	}
	if (chRocket >= 0)                                                         // يخفت صوته كلما ابتعد وارتفع
	{
		float rx, ry; rocket.Pos(rx, ry);
		float dx = lx - (8.0f + rx), dz = lz + 1.0f, dy = ry - 2.0f;
		Sound::SetLoopVolume(chRocket, 0.9f * Clamp(1.0f - sqrtf(dx * dx + dz * dz + dy * dy) / 80.0f, 0.0f, 1.0f));
	}
}

void HarborUnit::AimBeam()
{
	float ba = time * 70.0f * DEG2RAD;
	PlaceSpot(beam, 18.0f, 12.9f, -8.0f, cosf(ba), -0.12f, -sinf(ba), 24.0f, 8.0f);
}

void HarborUnit::Update(float dt) { time += dt; rocket.Update(dt); AimBeam(); }

bool HarborUnit::InteractLocal(float lx, float lz)
{
	if (!NearPad(lx, lz)) return false;
	rocket.Launch(); Sound::PlayEffect("fx_countdown.wav", 0.9f);
	return true;
}

void HarborUnit::Buoy(float x, float z, float phase, bool red) const
{
	glPushMatrix();
	glTranslatef(x, Lake::LEVEL + 0.06f * sinf(time * 1.6f + phase), z);
	glRotatef(7.0f * sinf(time * 1.2f + phase), 0, 0, 1); glRotatef(6.0f * sinf(time * 1.0f + phase * 2.0f), 1, 0, 0);
	if (red) { Ball(0, 0.10f, 0, 0.42f, 0.88f, 0.18f, 0.14f); Cyl(0, 0.12f, 0, 0.43f, 0.12f, 0.96f, 0.95f, 0.92f); }
	else     { Ball(0, 0.10f, 0, 0.42f, 0.98f, 0.78f, 0.15f); Cyl(0, 0.12f, 0, 0.43f, 0.12f, 0.20f, 0.35f, 0.55f); }
	Cyl(0, 0.45f, 0, 0.03f, 1.1f, 0.85f, 0.86f, 0.88f);
	if (red) glColor3f(0.92f, 0.22f, 0.18f); else glColor3f(0.98f, 0.82f, 0.20f);
	glBegin(GL_TRIANGLES); glNormal3f(0, 0, 1); glVertex3f(0.03f, 1.55f, 0); glVertex3f(0.03f, 1.15f, 0); glVertex3f(0.62f, 1.35f, 0.10f * sinf(time * 5.0f + phase)); glEnd();
	glPopMatrix();
}

void HarborUnit::DrawOpaque() const
{
	pier.Call(); props.Call(); launchPad.Call(); lighthouse.Call();
	Matte();
	glPushMatrix(); glTranslatef(8.0f, 0.28f, -1.0f); rocket.DrawBody(); glPopMatrix();      // الصاروخ على المنصة
	static const float b[7][2] = {{-15, 19}, {-9, 33}, {2, 36.5f}, {12, 33}, {17.5f, 24}, {14, 15.5f}, {-9.5f, 13.5f}};
	for (int k = 0; k < 7; k++) Buoy(b[k][0], b[k][1], k * 1.3f, k % 2 == 0);
}

void HarborUnit::DrawTransparent() const
{
	SoftDisc(18.0f, 0.05f, -8.0f, 1.9f, 4.5f, 0.5f);                  // ظل الفنار
	SoftRect(4.0f, 5.2f, 5.9f, 6.8f, 0.05f, 0.7f, 0.4f);              // والصناديق
	glDisable(GL_LIGHTING);
	// شعاع الفنار: مروحة ضوئية تدور (إضافة)
	glPushAttrib(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
	glBlendFunc(GL_SRC_ALPHA, GL_ONE); glDepthMask(GL_FALSE);
	glPushMatrix(); glTranslatef(18.0f, 12.9f, -8.0f); glRotatef(time * 70.0f, 0, 1, 0);
	for (int k = 0; k < 2; k++)
	{
		glRotatef(180.0f * k, 0, 1, 0);
		glBegin(GL_TRIANGLES);
		glColor4f(1.0f, 0.95f, 0.6f, 0.55f); glVertex3f(0, 0, 0);
		glColor4f(1.0f, 0.95f, 0.6f, 0.0f);  glVertex3f(32.0f, -2.5f, 4.0f); glVertex3f(32.0f, -2.5f, -4.0f);
		glEnd();
	}
	glPopMatrix();
	glPopAttrib();
	// لهب الصاروخ ومسار فقاعاته
	glPushMatrix(); glTranslatef(8.0f, 0.28f, -1.0f); rocket.DrawEffects(time); glPopMatrix();
	glEnable(GL_LIGHTING);
}

void HarborUnit::Crate(float x, float y, float z, float s, float yaw)     // صندوق بإطار
{
	glPushMatrix(); glTranslatef(x, y, z); glRotatef(yaw, 0, 1, 0);
	float h = s / 2, f = s * 0.10f;
	UseTex(Tex("wood_wall.bmp")); TBox(-h, 0, -h, h, s, h, 1.2f, 1.0f, 0.84f, 0.66f); NoTex();
	for (int a = 0; a < 2; a++) for (int e = -1; e <= 1; e += 2)
	{
		glPushMatrix(); glRotatef(90.0f * a, 0, 1, 0);
		for (int k = -1; k <= 1; k += 2) { Box(0, h + (h - f / 2) * k, h * e, s + 0.04f, f, 0.05f, 0.45f, 0.30f, 0.17f); Box((h - f / 2) * k, h, h * e, f, s, 0.05f, 0.45f, 0.30f, 0.17f); }
		glPopMatrix();
	}
	glPopMatrix();
}
void HarborUnit::Barrel(float x, float y, float z)
{
	Tube(x, y, z, x, y + 0.5f, z, 0.38f, 0.46f, 0.52f, 0.33f, 0.17f); Tube(x, y + 0.5f, z, x, y + 1.0f, z, 0.46f, 0.38f, 0.52f, 0.33f, 0.17f);
	Cyl(x, y + 0.98f, z, 0.37f, 0.03f, 0.62f, 0.42f, 0.24f);
	Cyl(x, y + 0.18f, z, 0.43f, 0.06f, 0.22f, 0.22f, 0.24f); Cyl(x, y + 0.76f, z, 0.43f, 0.06f, 0.22f, 0.22f, 0.24f);
}

void HarborUnit::BuildPier()
{
	pier.Begin();
	Matte();
	UseTex(Tex("wood_floor.bmp"));
	for (int k = 0; k < 33; k++)                                       // ممشى من ألواح منفصلة من نهاية الطريق حتى الرصيف
	{
		float z = -10.0f + 0.5f * k, w = 2.6f + 0.12f * (Rand01(k * 3) - 0.5f), c = 0.86f + 0.16f * Rand01(k * 5 + 1);
		TBox(-w, 0, z + 0.02f, w, 0.07f, z + 0.48f, 1.3f, c, 0.92f * c, 0.82f * c);
	}
	for (int k = 0; k < 6; k++) { float x = -6.05f + 0.55f * k, c = 0.88f + 0.14f * Rand01(k * 9 + 2); TBox(x, 0, -5.6f, x + 0.51f, 0.07f, -3.4f, 1.3f, c, 0.92f * c, 0.82f * c); }      // فرع نحو باب الكشك
	for (int k = 0; k < 4; k++)                                        // المنحدر: أربع درجات خشبية منخفضة
	{
		float z = RAMP0 + 0.5f * k, y = DECK * (k + 0.5f) / 4.0f;
		TBox(-PX, 0, z, PX, y, z + 0.5f, 1.3f, 0.96f, 0.88f, 0.78f);
	}
	for (int k = 0; k < 31; k++)                                       // سطح الممر الرئيسي
	{
		float z = RAMP1 + 0.5f * k, c = 0.84f + 0.18f * Rand01(k * 11 + 4), w = PX + 0.05f * Rand01(k * 7);
		TBox(-w, DECK - 0.12f, z + 0.015f, w, DECK, z + 0.485f, 1.3f, c, 0.92f * c, 0.82f * c);
	}
	for (int k = 0; k < 20; k++)                                       // سطح الذراع
	{
		float x = PX + 0.49f * k, c = 0.84f + 0.18f * Rand01(k * 13 + 8);
		TBox(x + 0.015f, DECK - 0.12f, ARM_Z0, x + 0.475f, DECK, ARM_Z1, 1.3f, c, 0.92f * c, 0.82f * c);
	}
	NoTex();
	for (int s = -1; s <= 1; s += 2) Box((PX - 0.25f) * s, DECK - 0.24f, 16.2f, 0.20f, 0.24f, 15.4f, 0.36f, 0.24f, 0.14f);       // جسور تحت السطح
	for (int s = 0; s < 2; s++) Box(7.1f, DECK - 0.24f, s ? ARM_Z1 - 0.25f : ARM_Z0 + 0.25f, 9.8f, 0.24f, 0.20f, 0.36f, 0.24f, 0.14f);

	static const float p[15][2] = {{-2.1f, 9.2f}, {2.1f, 9.2f}, {-2.1f, 12.9f}, {2.1f, 12.9f}, {-2.1f, 16.6f}, {2.1f, 16.6f}, {-2.1f, 20.3f}, {2.1f, 20.3f}, {-2.1f, 23.9f}, {2.4f, 23.9f},
	                               {7.1f, 20.6f}, {7.1f, 23.9f}, {11.9f, 20.6f}, {11.9f, 23.9f}, {4.8f, 23.9f}};
	for (int k = 0; k < 15; k++)                                       // أعمدة تنزل إلى القاع بأطواق حبل ورؤوس بيضاء
	{
		Cyl(p[k][0], -3.7f, p[k][1], 0.17f, 5.0f, 0.42f, 0.28f, 0.16f);
		Cyl(p[k][0], 1.3f, p[k][1], 0.19f, 0.12f, 0.93f, 0.92f, 0.86f);
		for (int j = 0; j < 3; j++) Cyl(p[k][0], 0.92f + 0.07f * j, p[k][1], 0.20f, 0.05f, 0.84f, 0.74f, 0.50f);
	}
	static const int rope[12][2] = {{0, 2}, {2, 4}, {4, 6}, {6, 8}, {1, 3}, {3, 5}, {5, 7}, {7, 10}, {10, 12}, {12, 13}, {13, 11}, {14, 9}};
	for (int k = 0; k < 12; k++)                                       // حبال متدلية بين الأعمدة
	{
		const float *a = p[rope[k][0]], *b = p[rope[k][1]];
		for (int j = 0; j < 8; j++)
		{
			float u = j / 8.0f, v = (j + 1) / 8.0f;
			Tube(a[0] + (b[0] - a[0]) * u, 1.0f - 1.2f * u * (1 - u), a[1] + (b[1] - a[1]) * u, a[0] + (b[0] - a[0]) * v, 1.0f - 1.2f * v * (1 - v), a[1] + (b[1] - a[1]) * v, 0.035f, 0.035f, 0.84f, 0.74f, 0.50f);
		}
	}
	static const float c[3][2] = {{-1.95f, 15.0f}, {1.2f, 23.75f}, {8.5f, 23.75f}};
	for (int k = 0; k < 3; k++)                                        // مربط لكل مركبة
	{
		Cyl(c[k][0], DECK, c[k][1], 0.10f, 0.22f, 0.30f, 0.31f, 0.34f);
		Tube(c[k][0] - (k ? 0.24f : 0), DECK + 0.24f, c[k][1] - (k ? 0 : 0.24f), c[k][0] + (k ? 0.24f : 0), DECK + 0.24f, c[k][1] + (k ? 0 : 0.24f), 0.06f, 0.06f, 0.30f, 0.31f, 0.34f);
	}
	pier.End();
}

void HarborUnit::BuildProps()
{
	props.Begin();
	Matte();
	for (int s = -1; s <= 1; s += 2)                                   // بوابة اللافتة ووتدان في المدخل
	{
		Cyl(2.55f * s, 0, 5.3f, 0.17f, 5.0f, 0.42f, 0.28f, 0.16f); Ball(2.55f * s, 5.05f, 5.3f, 0.22f, 0.93f, 0.92f, 0.86f);
		Cyl(0.78f * s, 0, 5.32f, 0.12f, 0.95f, 0.42f, 0.28f, 0.16f); Cyl(0.78f * s, 0.95f, 5.32f, 0.135f, 0.10f, 0.93f, 0.92f, 0.86f);
	}
	Box(0, 4.0f, 5.3f, 5.0f, 1.45f, 0.12f, 0.24f, 0.14f, 0.08f);
	SignQuad(TexClamp("sign_harbor.tga"), -1.8f, 3.3f, 1.8f, 4.72f, 5.38f);
	glPushMatrix(); glTranslatef(0, 0, 10.6f); glRotatef(180, 0, 1, 0); SignQuad(TexClamp("sign_harbor.tga"), -1.8f, 3.3f, 1.8f, 4.72f, 5.38f); glPopMatrix();
	Tube(-2.55f, 4.9f, 5.3f, 2.55f, 4.9f, 5.3f, 0.10f, 0.10f, 0.42f, 0.28f, 0.16f);

	Crate(11.4f, DECK, 21.1f, 1.0f, 8); Crate(10.75f, DECK, 21.0f, 0.65f, -12); Crate(11.35f, DECK + 1.0f, 21.1f, 0.75f, 25);      // على الذراع
	Barrel(-1.70f, DECK, 23.4f);
	Crate(5.2f, 0, 6.0f, 1.2f, -6); Crate(4.45f, 0, 5.75f, 0.8f, 15); Crate(5.2f, 1.2f, 6.0f, 0.9f, 20);                            // على الشاطئ
	Cyl(2.0f, DECK, 20.2f, 0.06f, 2.6f, 0.25f, 0.26f, 0.29f); Box(2.0f, DECK + 2.62f, 20.2f, 0.34f, 0.06f, 0.34f, 0.25f, 0.26f, 0.29f);                     // فانوس الرصيف
	GlowBall(2.0f, DECK + 2.42f, 20.2f, 0.17f, 1.0f); Matte();
	glPushMatrix(); glTranslatef(-1.98f, 1.1f, 18.4f); glRotatef(90, 0, 1, 0); Torus(0.34f, 0.10f, 18, 8, 0.90f, 0.22f, 0.16f, 0.97f, 0.96f, 0.93f); glPopMatrix();      // طوق نجاة معلق

	TaperBox(8.5f, 0, 6.0f, 0.85f, 0.85f, 8.5f, 0.5f, 6.0f, 0.65f, 0.65f, 1.0f, 0.45f, 0.46f, 0.50f);                                 // رافعة خشبية
	Box(8.5f, 2.7f, 6.0f, 0.34f, 4.6f, 0.34f, 0.55f, 0.37f, 0.21f);
	Tube(8.5f, 3.0f, 6.0f, 8.5f, 5.9f, 9.6f, 0.13f, 0.09f, 0.55f, 0.37f, 0.21f); Tube(8.5f, 4.9f, 6.0f, 8.5f, 5.85f, 9.5f, 0.03f, 0.03f, 0.25f, 0.25f, 0.27f);
	Tube(8.5f, 5.85f, 9.55f, 8.5f, 3.4f, 9.55f, 0.025f, 0.025f, 0.25f, 0.25f, 0.27f); Crate(8.5f, 2.5f, 9.55f, 0.9f, 30);
	glPushMatrix(); glTranslatef(8.5f, 1.4f, 5.75f); glRotatef(90, 0, 1, 0); Torus(0.26f, 0.05f, 16, 6, 0.80f, 0.20f, 0.15f, 0.80f, 0.20f, 0.15f); glPopMatrix();

	static const float co[8][3] = {{-15.0f, 5.5f, 0}, {-12.5f, 7.0f, 1}, {-20.5f, 11.0f, 2}, {14.0f, 7.0f, 1}, {17.0f, 5.0f, 0}, {21.0f, 11.5f, 2}, {-5.5f, 7.2f, 2}, {22.5f, 2.0f, 1}};
	static const float cc[3][3] = {{0.95f, 0.45f, 0.30f}, {0.92f, 0.40f, 0.62f}, {0.95f, 0.78f, 0.28f}};
	for (int k = 0; k < 8; k++)                                        // مرجان على الشاطئ حول البحيرة
	{
		const float* c = cc[(int)co[k][2]];
		for (int b = 0; b < 7; b++)
		{
			float a = b * 0.9f + k, l = 0.7f + 0.7f * Rand01(k * 9 + b), tx = co[k][0] + 0.55f * l * cosf(a), tz = co[k][1] + 0.55f * l * sinf(a);
			Tube(co[k][0], 0, co[k][1], tx, l * 1.2f, tz, 0.16f, 0.09f, c[0], c[1], c[2]); Ball(tx, l * 1.2f, tz, 0.13f, MinF(c[0] + 0.05f, 1), c[1] + 0.12f, c[2] + 0.1f);
		}
	}
	props.End();
}

void HarborUnit::BuildLaunchPad()                                // منصة الإطلاق وبرج الخدمة
{
	launchPad.Begin();
	Matte();
	Cyl(8.0f, 0, -1.0f, 3.3f, 0.28f, 0.50f, 0.50f, 0.52f);
	FlatDisc(8.0f, 0.285f, -1.0f, 3.0f, 0.95f, 0.8f, 0.1f);
	FlatDisc(8.0f, 0.29f, -1.0f, 2.7f, 0.1f, 0.1f, 0.1f);
	FlatDisc(8.0f, 0.295f, -1.0f, 2.45f, 0.5f, 0.5f, 0.52f);
	const float gr = 0.62f, gg = 0.18f, gb = 0.10f;
	Box(11.5f, 3.5f, -1.8f, 0.3f, 7.0f, 0.3f, gr, gg, gb); Box(11.5f, 3.5f, -0.2f, 0.3f, 7.0f, 0.3f, gr, gg, gb);
	for (int k = 0; k < 4; k++) Box(11.5f, 1.2f + 1.7f * k, -1.0f, 0.2f, 0.15f, 1.7f, gr, gg, gb);
	Box(10.2f, 5.6f, -1.0f, 2.6f, 0.2f, 0.2f, gr, gg, gb);                    // ذراع الخدمة نحو الصاروخ
	launchPad.End();
}

void HarborUnit::BuildLighthouse()
{
	lighthouse.Begin();
	Matte();
	for (int k = 0; k < 4; k++)
	{
		if (k % 2) glColor3f(0.95f, 0.95f, 0.95f); else glColor3f(0.85f, 0.12f, 0.10f);
		glPushMatrix(); glTranslatef(18.0f, 3.0f * k, -8.0f); glRotatef(-90, 1, 0, 0); gluCylinder(Quad(), 1.9f - 0.2f * k, 1.9f - 0.2f * (k + 1), 3.0f, 20, 1); glPopMatrix();
	}
	Cyl(18.0f, 12.0f, -8.0f, 1.8f, 0.25f, 0.15f, 0.15f, 0.17f);              // الشرفة
	for (int k = 0; k < 12; k++) { float a = 2 * PI * k / 12; Cyl(18.0f + 1.7f * cosf(a), 12.25f, -8.0f + 1.7f * sinf(a), 0.04f, 0.8f, 0.15f, 0.15f, 0.17f); }
	{ Material m(1.0f, 0.95f, 0.7f, 1, 0.3f, 20.0f); m.SetEmission(0.95f, 0.85f, 0.5f); m.Apply();
	  glPushMatrix(); glTranslatef(18.0f, 12.25f, -8.0f); glRotatef(-90, 1, 0, 0); gluCylinder(Quad(), 1.0f, 1.0f, 1.2f, 16, 1); glPopMatrix(); Matte(); }
	glPushMatrix(); glTranslatef(18.0f, 13.45f, -8.0f); glRotatef(-90, 1, 0, 0); glColor3f(0.85f, 0.12f, 0.10f); gluCylinder(Quad(), 1.3f, 0.0f, 1.2f, 16, 1); glPopMatrix();
	Box(18.0f, 0.9f, -6.1f, 0.9f, 1.8f, 0.1f, 0.2f, 0.12f, 0.07f);            // باب الفنار
	lighthouse.End();
}

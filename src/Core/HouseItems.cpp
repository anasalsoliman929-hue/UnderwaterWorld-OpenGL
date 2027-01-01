#include "Common.h"
#include "Core/HouseItems.h"
#include "Core/DrawUtils.h"
#include "Sound.h"

void HouseItem::Update(float dt)
{
	time += dt;
	t += Clamp((on ? 1.0f : 0.0f) - t, -1.3f * dt, 1.3f * dt);
}
void HouseItem::Draw() const
{
	glPushMatrix();
	glTranslatef(x, y, z); glRotatef(yawDeg, 0, 1, 0);
	DrawItem();
	glPopMatrix();
}

// ============================================================
//  المصباح: الأصل عند مركز الكرة المضيئة
// ============================================================
void LampItem::Build(Shape s, float length)
{
	shape = s;
	light.enabled = on;
	fixed.Begin();
	Matte();
	if (s == PENDANT)                                                // سلك من السقف وغطاء مخروطي
	{
		Tube(0, 0.16f, 0, 0, length, 0, 0.025f, 0.025f, 0.20f, 0.20f, 0.22f);
		Tube(0, 0.04f, 0, 0, 0.24f, 0, 0.36f, 0.08f, 0.80f, 0.62f, 0.25f);
		Cyl(0, length - 0.05f, 0, 0.10f, 0.05f, 0.30f, 0.30f, 0.32f);
	}
	else                                                             // قاعدة وعمود وغطاء قماشي
	{
		float base = s == TABLE ? 0.13f : 0.24f;
		Cyl(0, -length, 0, base, 0.05f, 0.45f, 0.32f, 0.18f);
		Tube(0, -length, 0, 0, -0.10f, 0, 0.035f, 0.030f, 0.55f, 0.40f, 0.22f);
		Tube(0, -0.12f, 0, 0, 0.20f, 0, 0.30f, 0.16f, 0.95f, 0.80f, 0.55f);
	}
	fixed.End();
}
void LampItem::DrawItem() const { fixed.Call(); GlowBall(0, 0, 0, shape == PENDANT ? 0.20f : 0.13f, t); }
void LampItem::OnToggle() { light.enabled = on; Sound::PlayEffect("fx_switch.wav", 0.8f); }

// ============================================================
//  الستارة: الأصل عند منتصف القضيب ، والقماش يتدلى للأسفل
// ============================================================
void CurtainItem::Build(float width, float height, float cr, float cg, float cb, bool window, bool poles)
{
	w = width; h = height; r = cr; g = cg; b = cb;
	fixed.Begin();
	Matte();
	Tube(-w * 0.58f, 0, 0, w * 0.58f, 0, 0, 0.035f, 0.035f, 0.80f, 0.64f, 0.26f);          // القضيب وكرتاه
	for (int s = -1; s <= 1; s += 2)
	{
		Ball(w * 0.58f * s, 0, 0, 0.065f, 0.86f, 0.70f, 0.30f);
		if (poles) { Cyl(w * 0.55f * s, -h - 0.08f, 0, 0.14f, 0.06f, 0.40f, 0.28f, 0.16f); Tube(w * 0.55f * s, -h - 0.08f, 0, w * 0.55f * s, 0, 0, 0.04f, 0.04f, 0.55f, 0.38f, 0.22f); }
	}
	if (window)                                                      // إطار ولوح زجاج يضيئه ماء النهار
	{
		float x0 = w * 0.40f, y0 = -h * 0.86f, y1 = -0.16f, zb = -0.10f;
		BoxMM(-x0 - 0.08f, y0 - 0.08f, zb - 0.03f, x0 + 0.08f, y1 + 0.08f, zb, 0.92f, 0.94f, 0.96f);
		glDisable(GL_LIGHTING);
		glBegin(GL_QUADS);
		glColor3f(0.25f, 0.58f, 0.76f); glVertex3f(-x0, y0, zb + 0.01f); glVertex3f(x0, y0, zb + 0.01f);
		glColor3f(0.66f, 0.92f, 0.98f); glVertex3f(x0, y1, zb + 0.01f); glVertex3f(-x0, y1, zb + 0.01f);
		glEnd();
		glEnable(GL_LIGHTING);
		BoxMM(-0.025f, y0, zb, 0.025f, y1, zb + 0.03f, 0.92f, 0.94f, 0.96f);
		BoxMM(-x0, (y0 + y1) / 2 - 0.025f, zb, x0, (y0 + y1) / 2 + 0.025f, zb + 0.03f, 0.92f, 0.94f, 0.96f);
	}
	fixed.End();
}

// قطعتا قماش بثنيات: كلما انفتحت الستارة قلّ عرض القماش وتعمّقت الثنيات
void CurtainItem::DrawItem() const
{
	fixed.Call();
	Matte();
	float e = Smooth01(t), half = w * 0.52f, width = half * (1.0f - 0.74f * e), depth = 0.030f + 0.045f * e;
	const int N = 28;
	for (int s = -1; s <= 1; s += 2)
	{
		glBegin(GL_QUAD_STRIP);
		for (int i = 0; i <= N; i++)
		{
			float u = (float)i / N, a = u * 7.0f * 2.0f * PI, px = (half - width * u) * s, pz = depth * sinf(a), shade = 0.80f + 0.20f * sinf(a);
			glNormal3f(-cosf(a) * 0.7f * s, 0, 1);
			glColor3f(r * shade, g * shade, b * shade);
			glVertex3f(px, -0.02f, pz * 0.6f + 0.03f); glVertex3f(px * (1.0f - 0.02f * e), -h, pz + 0.03f);
		}
		glEnd();
	}
}
void CurtainItem::OnToggle() { Sound::PlayEffect("fx_door_slide.wav", 0.35f, 1.5f); }

// ============================================================
//  المسجّل: على طاولة صغيرة ، الأصل على الأرض
// ============================================================
void RadioItem::Build(float r, float g, float b)
{
	fixed.Begin();
	Matte();
	UseTex(Tex("wood_floor.bmp"));
	TBox(-0.42f, 0.62f, -0.25f, 0.42f, 0.69f, 0.25f, 1.2f, 0.85f, 0.65f, 0.50f);            // الطاولة
	NoTex();
	for (int k = 0; k < 4; k++) Tube(0.35f * ((k & 1) ? 1 : -1), 0, 0.18f * ((k & 2) ? 1 : -1), 0.33f * ((k & 1) ? 1 : -1), 0.62f, 0.17f * ((k & 2) ? 1 : -1), 0.025f, 0.03f, 0.45f, 0.30f, 0.18f);
	Box(0, 0.91f, 0, 0.70f, 0.44f, 0.24f, r, g, b);                   // الصندوق ومقبضه وهوائيه
	Box(0, 0.98f, 0.122f, 0.20f, 0.14f, 0.01f, 0.12f, 0.12f, 0.14f);
	Tube(-0.22f, 1.20f, 0, 0.22f, 1.20f, 0, 0.018f, 0.018f, 0.75f, 0.76f, 0.80f);
	for (int s = -1; s <= 1; s += 2) Tube(0.22f * s, 1.12f, 0, 0.22f * s, 1.20f, 0, 0.018f, 0.018f, 0.75f, 0.76f, 0.80f);
	Tube(0.30f, 1.13f, -0.08f, 0.44f, 1.62f, -0.12f, 0.010f, 0.006f, 0.80f, 0.81f, 0.85f);
	for (int k = 0; k < 4; k++) Box(-0.075f + 0.05f * k, 0.82f, 0.125f, 0.035f, 0.05f, 0.02f, 0.85f, 0.85f, 0.88f);
	fixed.End();
}

void RadioItem::Update(float dt)
{
	HouseItem::Update(dt);
	if (channel >= 0) Sound::SetLoopVolume(channel, 0.75f * Clamp(1.0f - (distance - 2.0f) / 14.0f, 0.0f, 1.0f));
}

void RadioItem::DrawItem() const
{
	fixed.Call();
	Matte();
	float beat = on ? 0.5f + 0.5f * sinf(time * 13.0f) : 0.0f;       // السماعتان تنبضان
	for (int s = -1; s <= 1; s += 2)
	{
		glPushMatrix(); glTranslatef(0.23f * s, 0.92f, 0.125f + 0.012f * beat);
		glColor3f(0.10f, 0.10f, 0.12f); FillDisc(0.105f, 20);
		glTranslatef(0, 0, 0.008f); glColor3f(0.62f, 0.64f, 0.68f); FillDisc(0.045f + 0.012f * beat, 14);
		glPopMatrix();
	}
	for (int k = 0; k < 5; k++)                                       // مؤشر الصوت
	{
		float lv = on ? 0.3f + 0.7f * fabsf(sinf(time * (5.0f + k) + k * 1.7f)) : 0.08f;
		Material m(1, 1, 1, 1, 0, 1); if (on) m.SetEmission(0.1f, 0.6f, 0.3f); m.Apply();
		Box(-0.07f + 0.035f * k, 0.92f + 0.055f * lv, 0.130f, 0.022f, 0.11f * lv, 0.008f, 0.2f, 0.95f, 0.5f);
	}
	Matte();
	if (!on) return;
	glDisable(GL_LIGHTING);                                           // نوتات موسيقية تصعد
	for (int k = 0; k < 4; k++)
	{
		float u = fmodf(time * 0.35f + k * 0.25f, 1.0f), px = 0.25f * sinf(u * 7.0f + k * 1.6f), py = 1.35f + 1.0f * u, sz = 0.05f * (1.0f - u * 0.6f);
		Ellipsoid(px, py, 0.05f, sz * 1.2f, sz, sz * 0.5f, 1.0f, 0.88f, 0.30f);
		Box(px + sz, py + sz * 2.2f, 0.05f, sz * 0.35f, sz * 4.4f, sz * 0.35f, 1.0f, 0.88f, 0.30f);
		Box(px + sz * 1.7f, py + sz * 4.2f, 0.05f, sz * 1.5f, sz * 0.6f, sz * 0.35f, 1.0f, 0.88f, 0.30f);
	}
	glEnable(GL_LIGHTING);
}

void RadioItem::OnToggle()
{
	Sound::PlayEffect("fx_switch.wav", 0.6f, 1.3f);
	if (on) channel = Sound::StartLoop("loop_radio.wav", 0.0f);
	else { Sound::StopLoop(channel); channel = -1; }
}

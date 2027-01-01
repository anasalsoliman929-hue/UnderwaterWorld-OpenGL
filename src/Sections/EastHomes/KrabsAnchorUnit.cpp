#include "Common.h"
#include "Sections/EastHomes/KrabsAnchorUnit.h"
#include "Core/DrawUtils.h"

static const float AN_HW = 4.0f, AN_HD = 3.2f, AN_H = 4.2f, AN_T = 0.35f;     // القاعدة: نصف العرض والعمق ، الارتفاع ، سماكة الجدار
static const float AN_DW = 1.2f, AN_DH = 3.0f;                                // نصف عرض الباب وارتفاعه
static const float AR = 0.50f, AG = 0.58f, AB = 0.70f;                        // صبغة المعدن

// ============================================================
//  الأثاث
// ============================================================
void KrabsAnchorFurniture::CoinPile(float x, float z, float r, int seed)      // كومة نقود ذهبية
{
	Ellipsoid(x, 0.05f, z, r, r * 0.55f, r, 0.90f, 0.70f, 0.15f);
	for (int k = 0; k < 16; k++)
	{
		float a = 6.28f * Rand01(seed + k * 3), d = r * 1.15f * sqrtf(Rand01(seed + k * 7 + 1)), h = 0.05f + r * 0.52f * MaxF(0.0f, 1.0f - d / r);
		Cyl(x + d * cosf(a), h, z + d * sinf(a), 0.09f, 0.03f, 1.0f, 0.84f, 0.28f);
	}
}

void KrabsAnchorFurniture::Build()
{
	list.Begin();
	Matte();
	// سرير لؤلؤة
	Box(-2.45f, 0.30f, -1.55f, 2.2f, 0.50f, 2.4f, 0.98f, 0.88f, 0.94f);
	Box(-2.45f, 0.62f, -1.35f, 2.24f, 0.20f, 2.0f, 0.95f, 0.50f, 0.70f);
	Box(-2.45f, 0.74f, -2.45f, 1.5f, 0.22f, 0.5f, 1, 1, 1);
	Box(-2.45f, 0.90f, -2.80f, 2.3f, 1.70f, 0.10f, 0.95f, 0.62f, 0.78f);
	for (int s = -1; s <= 1; s += 2) { Ball(-2.45f + 0.16f * s, 1.42f, -2.72f, 0.20f, 0.95f, 0.25f, 0.45f); }      // قلب على الرأسية
	Tube(-2.45f, 1.36f, -2.72f, -2.45f, 1.02f, -2.72f, 0.33f, 0.02f, 0.95f, 0.25f, 0.45f);
	// طاولة الزينة ومرآتها وكرسيها
	Box(-3.25f, 0.45f, 1.3f, 0.7f, 0.90f, 1.5f, 0.98f, 0.80f, 0.88f);
	glPushMatrix(); glTranslatef(-3.55f, 1.65f, 1.3f); glRotatef(90, 0, 1, 0); glColor3f(0.75f, 0.90f, 0.98f); FillDisc(0.55f, 24); Torus(0.58f, 0.06f, 24, 6, 0.95f, 0.50f, 0.70f, 0.95f, 0.50f, 0.70f); glPopMatrix();
	Cyl(-3.15f, 0.90f, 0.9f, 0.06f, 0.20f, 0.85f, 0.3f, 0.5f); Cyl(-3.15f, 0.90f, 1.15f, 0.05f, 0.14f, 0.5f, 0.4f, 0.9f); Ball(-3.10f, 0.97f, 1.7f, 0.08f, 0.98f, 0.95f, 0.92f);
	Cyl(-2.35f, 0, 1.3f, 0.30f, 0.50f, 0.95f, 0.50f, 0.70f);
	// خزنة السيد سلطع: باب بعجلة أرقام ومقبض
	UseTex(Tex("metal.bmp"));
	TBox(1.9f, 0, -2.75f, 3.5f, 1.9f, -1.55f, 1.0f, 0.45f, 0.48f, 0.52f);
	TBox(2.05f, 0.15f, -1.55f, 3.35f, 1.75f, -1.47f, 1.0f, 0.62f, 0.66f, 0.70f);
	NoTex();
	glPushMatrix(); glTranslatef(2.55f, 1.0f, -1.42f); Torus(0.20f, 0.035f, 18, 6, 0.92f, 0.76f, 0.22f, 0.92f, 0.76f, 0.22f); Ball(0, 0, 0, 0.09f, 0.92f, 0.76f, 0.22f); glPopMatrix();
	Box(3.1f, 1.0f, -1.42f, 0.07f, 0.40f, 0.08f, 0.85f, 0.85f, 0.88f);
	CoinPile(2.6f, -0.75f, 0.55f, 11);
	CoinPile(3.0f, 2.2f, 0.60f, 47);
	// صندوق كنز مفتوح
	UseTex(Tex("wood_wall.bmp"));
	TBox(2.4f, 0, 0.35f, 3.5f, 0.65f, 1.15f, 1.0f, 1.2f, 0.9f, 0.7f);
	NoTex();
	Ellipsoid(2.95f, 0.65f, 0.75f, 0.48f, 0.18f, 0.32f, 1.0f, 0.82f, 0.25f);
	Box(3.45f, 0.98f, 0.75f, 0.10f, 0.70f, 0.84f, 0.45f, 0.28f, 0.14f);
	// صور على الجدران: أول دولار وسفينة
	glPushMatrix(); glTranslatef(0.6f, 2.55f, -2.80f); Picture(TexClamp("paint_dollar.bmp"), 1.5f, 1.1f); glPopMatrix();
	glPushMatrix(); glTranslatef(3.60f, 2.6f, 0.4f); glRotatef(-90, 0, 1, 0); Picture(TexClamp("paint_ship.bmp"), 1.5f, 1.1f); glPopMatrix();
	list.End();
}

void KrabsAnchorFurniture::RegisterColliders(const HomeUnitBase& home, World& world) const
{
	home.Wall(world, -3.6f, 0, -2.8f, -1.3f, 1.5f, -0.35f);           // السرير
	home.Wall(world, -3.6f, 0, 0.5f, -2.05f, 1.5f, 2.1f);             // طاولة الزينة والكرسي
	home.Wall(world, 1.9f, 0, -2.8f, 3.5f, 1.9f, -0.3f);              // الخزنة والنقود
	home.Wall(world, 2.4f, 0, 0.3f, 3.6f, 1.4f, 2.7f);                // الصندوق والكومة
}

// ============================================================
//  المرساة
// ============================================================
void KrabsAnchorUnit::BuildAnchor()
{
	const float W = AN_HW, D = AN_HD, H = AN_H, T = AN_T;
	anchor.Begin();
	{ Material m(1, 1, 1, 1, 0.35f, 30.0f); m.Apply(); }
	UseTex(Tex("metal.bmp"));
	TBox(-W, 0, -D, W, H, -D + T, 2.0f, AR, AG, AB);                  // جدران القاعدة
	TBox(-W, 0, -D + T, -W + T, H, D - T, 2.0f, AR, AG, AB);
	TBox(W - T, 0, -D + T, W, H, D - T, 2.0f, AR, AG, AB);
	TBox(-W, 0, D - T, -AN_DW, H, D, 2.0f, AR, AG, AB);               // الواجهة حول الباب
	TBox(AN_DW, 0, D - T, W, H, D, 2.0f, AR, AG, AB);
	TBox(-AN_DW, AN_DH, D - T, AN_DW, H, D, 2.0f, AR, AG, AB);
	TaperBox(0, H, 0, W + 0.15f, D + 0.15f, 0, H + 1.5f, 0, 1.15f, 1.0f, 2.0f, AR * 0.92f, AG * 0.92f, AB * 0.92f);     // كتف المرساة
	TaperBox(0, H + 1.5f, 0, 1.0f, 0.85f, 0, H + 6.8f, 0, 0.62f, 0.55f, 2.0f, AR, AG, AB);                               // الساق
	TBox(-W - 0.08f, 0, -D - 0.08f, W + 0.08f, 0.35f, -D + 0.02f, 2.0f, AR * 0.7f, AG * 0.7f, AB * 0.7f);               // شريط سفلي خلفي
	TBox(-1.5f, 0, D, 1.5f, 0.05f, D + 1.7f, 2.0f, 0.8f, 0.8f, 0.85f);                                                   // عتبة
	for (int s = -1; s <= 1; s += 2)                                                       // الذراعان المنحنيان بطرف مدبب
	{
		static const float px[6] = {3.7f, 4.8f, 5.6f, 6.1f, 6.35f, 6.45f}, py[6] = {0.9f, 1.15f, 1.9f, 2.9f, 4.0f, 5.0f};
		TexGenOn(0.5f, 0, 0.5f, 0, 0.5f, 0);
		for (int k = 0; k < 5; k++)
		{
			float r0 = 0.80f - 0.07f * k, r1 = 0.80f - 0.07f * (k + 1);
			Tube(px[k] * s, py[k], 0, px[k + 1] * s, py[k + 1], 0, r0, r1, AR, AG, AB);
			Ball(px[k + 1] * s, py[k + 1], 0, r1, AR, AG, AB);
		}
		TexGenOff();
		TaperBox(6.0f * s, 4.6f, 0, 1.05f, 0.42f, 6.55f * s, 6.9f, 0, 0.05f, 0.05f, 2.0f, AR * 1.1f, AG * 1.1f, AB * 1.1f);     // رأس السهم
	}
	NoTex();
	Tube(-3.2f, H + 5.6f, 0, 3.2f, H + 5.6f, 0, 0.32f, 0.32f, 0.48f, 0.32f, 0.18f);        // العارضة الخشبية
	for (int s = -1; s <= 1; s += 2) Ball(3.2f * s, H + 5.6f, 0, 0.45f, AR * 0.8f, AG * 0.8f, AB * 0.8f);
	glPushMatrix(); glTranslatef(0, H + 7.6f, 0); Torus(0.85f, 0.17f, 28, 8, AR * 0.9f, AG * 0.9f, AB * 0.9f, AR * 0.9f, AG * 0.9f, AB * 0.9f); glPopMatrix();   // الحلقة
	for (int s = -1; s <= 1; s += 2) Porthole(2.6f * s, 2.3f, D + 0.02f, 0.55f);           // نوافذ
	Porthole(0, H + 3.0f, 0.86f, 0.38f);
	BoxMM(-AN_DW - 0.2f, 0, D - T - 0.06f, -AN_DW, AN_DH + 0.2f, D + 0.08f, 0.35f, 0.22f, 0.12f);    // إطار الباب
	BoxMM(AN_DW, 0, D - T - 0.06f, AN_DW + 0.2f, AN_DH + 0.2f, D + 0.08f, 0.35f, 0.22f, 0.12f);
	BoxMM(-AN_DW, AN_DH, D - T - 0.06f, AN_DW, AN_DH + 0.2f, D + 0.08f, 0.35f, 0.22f, 0.12f);
	anchor.End();
}

void KrabsAnchorUnit::BuildRoom()
{
	const float W = AN_HW - AN_T, D = AN_HD - AN_T, H = AN_H - 0.1f, r = 0.98f, g = 0.80f, b = 0.95f, e = 0.03f;
	room.Begin();
	Matte();
	UseTex(Tex("wallpaper.bmp"));                                     // بطانة وردية
	TBox(-W, 0, -D, W, H, -D + e, 2.0f, r, g, b);
	TBox(-W, 0, -D, -W + e, H, D, 2.0f, r, g, b);
	TBox(W - e, 0, -D, W, H, D, 2.0f, r, g, b);
	TBox(-W, 0, D - e, -AN_DW - 0.2f, H, D, 2.0f, r, g, b);
	TBox(AN_DW + 0.2f, 0, D - e, W, H, D, 2.0f, r, g, b);
	TBox(-AN_DW - 0.2f, AN_DH + 0.2f, D - e, AN_DW + 0.2f, H, D, 2.0f, r, g, b);
	TFloor(-W, -D, W, D, H, false, 2.0f, 0.9f, 0.88f, 0.92f);
	UseTex(Tex("wood_floor.bmp"));
	TFloor(-W, -D, W, AN_HD, 0.05f, true, 2.0f, 0.95f, 0.88f, 0.85f);
	NoTex();
	FlatDisc(0.3f, 0.07f, 0.4f, 1.4f, 0.95f, 0.55f, 0.72f);
	FlatDisc(0.3f, 0.08f, 0.4f, 1.0f, 0.99f, 0.86f, 0.92f);
	room.End();
}

KrabsAnchorUnit::KrabsAnchorUnit() : door(AN_DW, AN_DH, 3.20f) {}

void KrabsAnchorUnit::Build()
{
	door.Build("wood_wall.bmp", 1.0f, 0.80f, 0.65f);
	BuildAnchor();
	BuildRoom();
	furniture.Build();
	pearl.Place(0.35f, 0.06f, -1.35f, 180.0f);
	pearl.Bake();

	PlaceLight(lamp.light, 0, 3.2f, 0.3f);
	lamp.light.SetColor(1.0f, 0.88f, 0.80f);
	lamp.light.attConst = 1.0f; lamp.light.attLinear = 0.10f; lamp.light.attQuad = 0.03f;
	lamp.Build(LampItem::PENDANT, 0.68f);  lamp.Place(0, AN_H - 0.1f - 0.68f, 0.3f, 0);
	curtain.Build(1.6f, 1.7f, 0.92f, 0.35f, 0.58f, true, false);  curtain.Place(-2.55f, 3.1f, AN_HD - AN_T - 0.16f, 180.0f);      // الواجهة من الداخل
	radio.Build(0.92f, 0.72f, 0.25f);  radio.Place(1.3f, 0.05f, -2.45f, 0);
}

void KrabsAnchorUnit::Update(float dt)
{
	UpdateItems(dt);
	door.Update(dt);
	pearl.Update(dt, visitorX, visitorZ);
}

void KrabsAnchorUnit::RegisterColliders(World& world)
{
	const float W = AN_HW, D = AN_HD, H = AN_H + 1.0f, T = AN_T;
	Wall(world, -W, 0, -D, W, H, -D + T);
	Wall(world, -W, 0, -D, -W + T, H, D);
	Wall(world, W - T, 0, -D, W, H, D);
	Wall(world, -W, 0, D - T, -AN_DW, H, D);
	Wall(world, AN_DW, 0, D - T, W, H, D);
	Wall(world, -AN_DW, AN_DH, D - T, AN_DW, H, D);
	Wall(world, -W, AN_H - 0.1f, -D, W, H, D);                        // السقف (للكاميرا)
	Wall(world, -1.0f, H, -0.9f, 1.0f, AN_H + 6.8f, 0.9f);            // الساق
	for (int s = -1; s <= 1; s += 2) Wall(world, 5.4f * s - 1.5f, 0, -0.8f, 5.4f * s + 1.5f, 6.5f, 0.8f);      // الذراعان
	door.Register(*this, world);
	furniture.RegisterColliders(*this, world);
	RegisterItems(world);
	pearl.RegisterCollider(*this, world, 0.6f);
}

bool KrabsAnchorUnit::ContainsLocal(float lx, float lz) const { return fabsf(lx) < AN_HW - AN_T && fabsf(lz) < AN_HD - AN_T; }

void KrabsAnchorUnit::DrawOpaque() const
{
	anchor.Call(); room.Call();
	door.Draw();
	furniture.Draw();
	DrawItems();
	pearl.Draw();
}

void KrabsAnchorUnit::DrawTransparent() const
{
	SoftRect(-AN_HW, -AN_HD, AN_HW, AN_HD, 0.06f, 1.5f, 0.40f);
	pearl.DrawTransparent();
	glDisable(GL_LIGHTING);
	glColor4f(0.55f, 0.85f, 1.0f, 0.35f);                             // زجاج النوافذ
	for (int s = -1; s <= 1; s += 2) { glPushMatrix(); glTranslatef(2.6f * s, 2.3f, AN_HD + 0.06f); FillDisc(0.53f, 24); glPopMatrix(); }
	glEnable(GL_LIGHTING);
}

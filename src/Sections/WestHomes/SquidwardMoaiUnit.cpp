#include "Common.h"
#include "Sections/WestHomes/SquidwardMoaiUnit.h"
#include "Core/DrawUtils.h"

static const float MO_HW = 4.2f, MO_HD = 3.8f, MO_H = 9.6f;          // نصف العرض والعمق عند القاعدة ، والارتفاع
static const float MO_IW = 3.7f, MO_ID = 3.3f, MO_CEIL = 4.0f;       // الغرفة الداخلية
static const float MO_DW = 1.2f, MO_DH = 3.0f;                       // نصف عرض الباب وارتفاعه
static const float MR = 0.70f, MG = 0.80f, MB = 0.88f;               // صبغة الحجر المزرقّ

// ============================================================
//  الأثاث
// ============================================================
void SquidwardFurniture::Clarinet()                                  // قائم على حامله، قاعدته عند نقطة الأصل
{
	Cyl(0, 0, 0, 0.28f, 0.05f, 0.25f, 0.16f, 0.08f);
	Tube(0, 0.05f, 0, 0, 0.35f, 0, 0.13f, 0.06f, 0.10f, 0.10f, 0.11f);                    // الجرس
	Tube(0, 0.35f, 0, 0, 1.35f, 0, 0.05f, 0.045f, 0.10f, 0.10f, 0.11f);
	Tube(0, 1.35f, 0, 0, 1.52f, 0, 0.045f, 0.015f, 0.10f, 0.10f, 0.11f);                  // المبسم
	for (int k = 0; k < 6; k++) Ball(0, 0.50f + 0.13f * k, 0.05f, 0.022f, 0.85f, 0.85f, 0.88f);
	for (int k = 0; k < 3; k++) Cyl(0, 0.36f + 0.48f * k, 0, 0.06f, 0.035f, 0.85f, 0.85f, 0.88f);
}

void SquidwardFurniture::Build()
{
	list.Begin();
	Matte();
	UseTex(Tex("wood_floor.bmp"));
	TBox(-3.6f, 0, -3.2f, -1.7f, 0.45f, -0.5f, 1.2f, 0.62f, 0.50f, 0.45f);                 // هيكل السرير
	TBox(-3.6f, 0, -3.28f, -1.7f, 1.4f, -3.16f, 1.2f, 0.55f, 0.42f, 0.38f);                // رأسية السرير
	TBox(3.25f, 0, -1.4f, 3.7f, 2.6f, 0.8f, 1.2f, 0.60f, 0.45f, 0.38f);                    // المكتبة
	TBox(-3.2f, 0.62f, 1.3f, -2.0f, 0.70f, 2.5f, 1.2f, 0.75f, 0.58f, 0.45f);               // طاولة الشاي
	NoTex();
	Box(-2.65f, 0.55f, -1.80f, 1.8f, 0.22f, 2.5f, 0.92f, 0.92f, 0.95f);                    // الفراش والبطانية والوسادة
	Box(-2.65f, 0.60f, -1.25f, 1.86f, 0.20f, 1.5f, 0.32f, 0.55f, 0.62f);
	Box(-2.65f, 0.74f, -2.75f, 1.3f, 0.18f, 0.5f, 1, 1, 1);
	for (int s = 0; s < 3; s++)                                                            // رفوف وكتب
	{
		Box(3.22f, 0.45f + 0.75f * s, -0.3f, 0.10f, 0.06f, 2.1f, 0.35f, 0.24f, 0.18f);
		for (int k = 0; k < 9; k++)
		{
			float h = 0.36f + 0.14f * Rand01(s * 31 + k), c = Rand01(s * 17 + k * 5);
			Box(3.20f, 0.48f + 0.75f * s + h / 2, -1.18f + 0.22f * k, 0.12f, h, 0.15f, 0.30f + 0.5f * c, 0.25f + 0.4f * Rand01(k * 3 + s), 0.35f + 0.4f * (1 - c));
		}
	}
	Cyl(-2.6f, 0, 1.9f, 0.09f, 0.62f, 0.35f, 0.24f, 0.18f);                                // ساق الطاولة ، إبريق شاي وفنجان
	Ellipsoid(-2.7f, 0.84f, 1.9f, 0.17f, 0.14f, 0.17f, 0.90f, 0.92f, 0.95f);
	Tube(-2.55f, 0.82f, 1.9f, -2.38f, 0.94f, 1.9f, 0.035f, 0.025f, 0.90f, 0.92f, 0.95f);
	Cyl(-2.3f, 0.70f, 2.2f, 0.07f, 0.09f, 0.90f, 0.92f, 0.95f);
	Box(2.6f, 0.30f, 2.2f, 1.2f, 0.40f, 1.1f, 0.45f, 0.30f, 0.50f);                        // كرسي وثير
	Box(3.12f, 0.80f, 2.2f, 0.22f, 1.0f, 1.1f, 0.45f, 0.30f, 0.50f);
	for (int s = -1; s <= 1; s += 2) Box(2.6f, 0.55f, 2.2f + 0.52f * s, 1.2f, 0.32f, 0.18f, 0.40f, 0.26f, 0.45f);
	// حامل اللوحات: ثلاث أرجل ولوحة شخصية
	glPushMatrix();
		glTranslatef(2.2f, 0, -2.45f); glRotatef(-28, 0, 1, 0);
		Tube(-0.45f, 0, 0.18f, -0.08f, 2.3f, -0.08f, 0.04f, 0.03f, 0.55f, 0.38f, 0.22f);
		Tube(0.45f, 0, 0.18f, 0.08f, 2.3f, -0.08f, 0.04f, 0.03f, 0.55f, 0.38f, 0.22f);
		Tube(0, 0, -0.45f, 0, 2.3f, -0.08f, 0.04f, 0.03f, 0.55f, 0.38f, 0.22f);
		Box(0, 0.85f, 0.12f, 1.0f, 0.06f, 0.16f, 0.55f, 0.38f, 0.22f);
		glTranslatef(0, 1.5f, 0.08f); glRotatef(-6, 1, 0, 0); Picture(TexClamp("paint_squid.bmp"), 0.95f, 1.15f);
	glPopMatrix();
	glPushMatrix(); glTranslatef(0.9f, 0.02f, -2.8f); Clarinet(); glPopMatrix();
	glPushMatrix(); glTranslatef(-0.5f, 2.45f, -3.24f); Picture(TexClamp("paint_squid.bmp"), 1.1f, 1.35f); glPopMatrix();      // صور على الجدران
	glPushMatrix(); glTranslatef(-3.64f, 2.4f, 0.6f); glRotatef(90, 0, 1, 0); Picture(TexClamp("paint_squid.bmp"), 0.9f, 1.1f); glPopMatrix();
	glPushMatrix(); glTranslatef(-3.64f, 2.4f, 2.0f); glRotatef(90, 0, 1, 0); Picture(TexClamp("paint_jelly.bmp"), 1.0f, 0.75f); glPopMatrix();
	list.End();
}

void SquidwardFurniture::RegisterColliders(const HomeUnitBase& home, World& world) const
{
	home.Wall(world, -3.6f, 0, -3.2f, -1.7f, 1.5f, -0.5f);            // السرير
	home.Wall(world, 3.1f, 0, -1.4f, 3.7f, 2.6f, 0.8f);               // المكتبة
	home.Wall(world, -3.2f, 0, 1.3f, -2.0f, 1.5f, 2.5f);              // الطاولة
	home.Wall(world, 2.0f, 0, 1.6f, 3.3f, 1.5f, 2.8f);                // الكرسي
	home.Wall(world, 1.7f, 0, -2.9f, 2.7f, 2.2f, -2.1f);              // حامل اللوحات
	home.Wall(world, 0.7f, 0, -3.0f, 1.1f, 1.5f, -2.6f);              // الكلارينيت
}

// ============================================================
//  البيت
// ============================================================
float SquidwardMoaiUnit::Taper(float y) { return 1.0f - 0.18f * y / MO_H; }

void SquidwardMoaiUnit::ShellVertex(int side, float u, float y)
{
	float t = Taper(y), px, pz, tu;
	switch (side)
	{
	case 0:  px = u * MO_HW * t;  pz = MO_HD * t;       tu = px; break;      // الأمام
	case 1:  px = MO_HW * t;      pz = -u * MO_HD * t;  tu = pz; break;      // اليمين
	case 2:  px = -u * MO_HW * t; pz = -MO_HD * t;      tu = px; break;      // الخلف
	default: px = -MO_HW * t;     pz = u * MO_HD * t;   tu = pz; break;      // اليسار
	}
	glTexCoord2f(tu / 3.0f, y / 3.0f);
	glVertex3f(px, y, pz);
}

void SquidwardMoaiUnit::BuildShell()
{
	const float us[6] = {-1.0f, -0.64f, -MO_DW / MO_HW, MO_DW / MO_HW, 0.64f, 1.0f};
	const float ys[7] = {0, 1.5f, MO_DH, 4.6f, 6.2f, 7.9f, MO_H};
	const float nx[4] = {0, 1, 0, -1}, nz[4] = {1, 0, -1, 0};
	shell.Begin();
	{ Material m(1, 1, 1, 1, 0.05f, 8.0f); m.Apply(); }
	UseTex(Tex("moai.bmp"));
	glColor3f(MR, MG, MB);
	glBegin(GL_QUADS);
	for (int side = 0; side < 4; side++)
	{
		glNormal3f(nx[side], 0.075f, nz[side]);
		for (int j = 0; j < 6; j++)
			for (int i = 0; i < 5; i++)
			{
				if (side == 0 && i == 2 && j < 2) continue;               // فتحة الباب
				ShellVertex(side, us[i], ys[j]); ShellVertex(side, us[i + 1], ys[j]); ShellVertex(side, us[i + 1], ys[j + 1]); ShellVertex(side, us[i], ys[j + 1]);
			}
	}
	glEnd();
	float t = Taper(MO_H);
	TaperBox(0, MO_H, 0, MO_HW * t, MO_HD * t, 0, MO_H + 0.5f, 0, MO_HW * t * 0.86f, MO_HD * t * 0.86f, 3.0f, MR, MG, MB);   // قمة الرأس
	// ملامح الوجه
	TaperBox(0, 6.45f, 3.55f, 3.45f, 0.75f, 0, 7.60f, 3.28f, 3.30f, 0.30f, 3.0f, MR * 1.35f, MG * 1.35f, MB * 1.35f);        // الحاجب
	TaperBox(0, 3.80f, 4.05f, 0.90f, 0.70f, 0, 6.75f, 3.70f, 0.48f, 0.45f, 3.0f, MR * 1.45f, MG * 1.45f, MB * 1.45f);        // الأنف
	TaperBox(0, 3.32f, 3.75f, 1.90f, 0.32f, 0, 3.80f, 3.70f, 1.70f, 0.25f, 3.0f, MR * 1.2f, MG * 1.2f, MB * 1.2f);        // الشفة فوق الباب
	for (int s = -1; s <= 1; s += 2) TaperBox(4.0f * s, 4.0f, 0, 0.35f, 0.80f, 3.78f * s, 7.2f, 0, 0.40f, 1.0f, 3.0f, MR * 0.92f, MG * 0.92f, MB * 0.92f);   // الأذنان
	// إطار الباب والعتبة
	TBox(-MO_DW - 0.28f, 0, 3.24f, -MO_DW, MO_DH + 0.28f, 3.95f, 2.0f, MR * 0.75f, MG * 0.75f, MB * 0.75f);
	TBox(MO_DW, 0, 3.24f, MO_DW + 0.28f, MO_DH + 0.28f, 3.95f, 2.0f, MR * 0.75f, MG * 0.75f, MB * 0.75f);
	TBox(-MO_DW, MO_DH, 3.24f, MO_DW, MO_DH + 0.28f, 3.95f, 2.0f, MR * 0.75f, MG * 0.75f, MB * 0.75f);
	TBox(-1.6f, 0, 3.95f, 1.6f, 0.05f, 5.6f, 2.0f, 0.85f, 0.85f, 0.85f);
	NoTex();
	Matte();
	for (int s = -1; s <= 1; s += 2) Porthole(1.80f * s, 5.55f, MO_HD * Taper(5.55f) + 0.07f, 0.60f);      // العينان
	shell.End();
}

void SquidwardMoaiUnit::BuildRoom()
{
	const float W = MO_IW, D = MO_ID, H = MO_CEIL, r = 0.62f, g = 0.86f, b = 0.90f, e = 0.05f;
	room.Begin();
	Matte();
	UseTex(Tex("wallpaper.bmp"));
	TBox(-W, 0, -D - e, W, H, -D, 2.0f, r, g, b);
	TBox(-W - e, 0, -D, -W, H, D, 2.0f, r, g, b);
	TBox(W, 0, -D, W + e, H, D, 2.0f, r, g, b);
	TBox(-W, 0, D, -MO_DW, H, D + e, 2.0f, r, g, b);                  // الأمامي حول الباب
	TBox(MO_DW, 0, D, W, H, D + e, 2.0f, r, g, b);
	TBox(-MO_DW, MO_DH, D, MO_DW, H, D + e, 2.0f, r, g, b);
	TFloor(-W, -D, W, D, H, false, 2.0f, 0.85f, 0.88f, 0.9f);
	UseTex(Tex("wood_floor.bmp"));
	TFloor(-W, -D, W, 3.95f, 0.05f, true, 2.0f, 0.85f, 0.80f, 0.80f);
	NoTex();
	FlatDisc(0.2f, 0.07f, 0.3f, 1.5f, 0.40f, 0.30f, 0.55f);           // سجادة
	FlatDisc(0.2f, 0.08f, 0.3f, 1.1f, 0.70f, 0.62f, 0.82f);
	room.End();
}

SquidwardMoaiUnit::SquidwardMoaiUnit() : door(MO_DW, MO_DH, 3.88f) {}

void SquidwardMoaiUnit::Build()
{
	door.Build("wood_wall.bmp", 0.75f, 0.70f, 0.95f);
	BuildShell();
	BuildRoom();
	furniture.Build();
	squidward.Place(0.5f, 0.06f, -1.2f, 180.0f);
	squidward.Bake();

	PlaceLight(lamp.light, 0, 3.1f, 0.4f);
	lamp.light.SetColor(0.95f, 0.90f, 0.75f);
	lamp.light.attConst = 1.0f; lamp.light.attLinear = 0.10f; lamp.light.attQuad = 0.03f;
	lamp.Build(LampItem::PENDANT, 0.72f);  lamp.Place(0, MO_CEIL - 0.72f, 0.4f, 0);
	curtain.Build(1.8f, 1.9f, 0.45f, 0.32f, 0.62f, true, false);  curtain.Place(MO_IW - 0.14f, 3.2f, 2.0f, -90.0f);      // الجدار الأيمن فوق الكرسي
	radio.Build(0.30f, 0.55f, 0.50f);  radio.Place(-1.15f, 0.05f, -2.85f, 0);
}

void SquidwardMoaiUnit::Update(float dt)
{
	UpdateItems(dt);
	door.Update(dt);
	squidward.Update(dt, visitorX, visitorZ);
}

void SquidwardMoaiUnit::RegisterColliders(World& world)
{
	const float top = MO_H;
	Wall(world, -MO_HW, 0, -MO_HD, MO_HW, top, -MO_ID);               // الخلفي والجانبيان
	Wall(world, -MO_HW, 0, -MO_HD, -MO_IW, top, MO_HD);
	Wall(world, MO_IW, 0, -MO_HD, MO_HW, top, MO_HD);
	Wall(world, -MO_HW, 0, MO_ID, -MO_DW, top, MO_HD);                // الأمامي حول الباب
	Wall(world, MO_DW, 0, MO_ID, MO_HW, top, MO_HD);
	Wall(world, -MO_DW, MO_DH, MO_ID, MO_DW, top, MO_HD);
	Wall(world, -MO_IW, MO_CEIL, -MO_ID, MO_IW, MO_CEIL + 0.5f, MO_ID);   // السقف (للكاميرا)
	door.Register(*this, world);
	furniture.RegisterColliders(*this, world);
	RegisterItems(world);
	squidward.RegisterCollider(*this, world);
}

bool SquidwardMoaiUnit::ContainsLocal(float lx, float lz) const { return fabsf(lx) < MO_IW && fabsf(lz) < MO_ID; }

void SquidwardMoaiUnit::DrawOpaque() const
{
	shell.Call(); room.Call();
	door.Draw();
	furniture.Draw();
	DrawItems();
	squidward.Draw();
}

void SquidwardMoaiUnit::DrawTransparent() const
{
	SoftRect(-MO_HW, -MO_HD, MO_HW, MO_HD, 0.06f, 1.6f, 0.40f);
	squidward.DrawTransparent();
	glDisable(GL_LIGHTING);
	glColor4f(0.55f, 0.85f, 1.0f, 0.35f);                             // زجاج العينين
	for (int s = -1; s <= 1; s += 2) { glPushMatrix(); glTranslatef(1.80f * s, 5.55f, MO_HD * Taper(5.55f) + 0.12f); FillDisc(0.58f, 24); glPopMatrix(); }
	glEnable(GL_LIGHTING);
}

#include "Common.h"
#include "Core/UnitDoor.h"
#include "Core/DrawUtils.h"

UnitDoor::UnitDoor(float halfWidth, float height, float z_) : hw(halfWidth), h(height), z(z_) {}

void UnitDoor::Build(const char* texture, float r, float g, float b, bool wheel)
{
	const float w = 2 * hw, t = 0.07f, y0 = 0.07f, py = h * 0.68f;     // اللوح من المفصلة (x = 0) حتى w
	panel.Begin();
	Matte();
	UseTex(Tex(texture));
	TBox(0, y0, -t, w, h, t, 1.5f, r, g, b);
	NoTex();
	for (int s = -1; s <= 1; s += 2)                                 // الوجهان: ألواح بارزة وكوّة ومقبض
	{
		glPushMatrix();
		glTranslatef(hw, 0, 0); if (s < 0) glRotatef(180, 0, 1, 0);
		Box(0, h * 0.25f, t + 0.01f, w * 0.72f, h * 0.30f, 0.03f, r * 0.75f, g * 0.75f, b * 0.75f);
		Porthole(0, py, t + 0.02f, 0.38f);
		if (wheel)
		{
			glPushMatrix(); glTranslatef(0, h * 0.40f, t + 0.16f); Torus(0.30f, 0.04f, 20, 6, 0.85f, 0.15f, 0.12f, 0.85f, 0.15f, 0.12f);
			Box(0, 0, 0, 0.56f, 0.05f, 0.04f, 0.85f, 0.15f, 0.12f); Box(0, 0, 0, 0.05f, 0.56f, 0.04f, 0.85f, 0.15f, 0.12f); glPopMatrix();
			Tube(0, h * 0.40f, t, 0, h * 0.40f, t + 0.16f, 0.05f, 0.05f, 0.4f, 0.4f, 0.45f);
		}
		else Ball((hw - 0.22f) * s, h * 0.45f, t + 0.08f, 0.09f, 0.92f, 0.76f, 0.22f);
		glPopMatrix();
	}
	panel.End();
}

void UnitDoor::Register(const HomeUnitBase& home, World& world)
{
	door.Init(world, home.ToWorldBox(-hw, 0, z - 0.15f, hw, h, z + 0.15f), -100.0f);      // يُفتح إلى الخارج
}

void UnitDoor::Draw() const
{
	glPushMatrix();
	glTranslatef(-hw, 0, z);
	glRotatef(door.angle, 0, 1, 0);
	panel.Call();
	glPopMatrix();
}

bool UnitDoor::Near(float lx, float lz) const { float dz = lz - (z + 1.2f); return lx * lx + dz * dz < 3.0f * 3.0f; }
bool UnitDoor::Interact(float lx, float lz)
{
	if (!Near(lx, lz)) return false;
	door.Toggle();
	return true;
}
const char* UnitDoor::Prompt(float lx, float lz) const
{
	if (!Near(lx, lz)) return NULL;
	return door.IsOpen() ? "close the door" : "open the door";
}

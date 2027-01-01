#include "Common.h"
#include "Core/HouseUnitBase.h"

bool HouseUnitBase::PressKeyLocal(char key, float lx, float lz)
{
	if (!RoomLocal(lx, lz)) return false;
	for (int i = 0; i < ITEMS; i++) if (items[i]->Key() == key) { items[i]->Toggle(); return true; }
	return false;
}

const char* HouseUnitBase::KeyPromptLocal(char key, float lx, float lz) const
{
	if (!RoomLocal(lx, lz)) return NULL;
	for (int i = 0; i < ITEMS; i++) if (items[i]->Key() == key) return items[i]->Prompt();
	return NULL;
}

void HouseUnitBase::UpdateItems(float dt)
{
	radio.SetListener(Dist(visitorX, visitorZ, radio.X(), radio.Z()));
	for (int i = 0; i < ITEMS; i++) items[i]->Update(dt);
}
void HouseUnitBase::DrawItems() const { for (int i = 0; i < ITEMS; i++) items[i]->Draw(); }
void HouseUnitBase::RegisterItems(World& world) const { Wall(world, radio.X() - 0.4f, 0, radio.Z() - 0.4f, radio.X() + 0.4f, 1.6f, radio.Z() + 0.4f); }

// HarborKioskUnit.h : كشك الميناء: برميل خشبي واقف بمظلة مخططة ، وداخله مكتب القبطان بخريطة وبوصلة
#pragma once
#include "Core/HomeUnitBase.h"
#include "Core/UnitDoor.h"
#include "Graphics.h"

class HarborKioskUnit : public HomeUnitBase
{
public:
	HarborKioskUnit();
	virtual void RegisterColliders(World& world);
	virtual void Update(float dt) { door.Update(dt); }
	virtual Light* GetLight() { return &light; }
	virtual float Extent() const { return 10.0f; }

protected:
	virtual void Build();
	virtual void DrawOpaque() const;
	virtual void DrawTransparent() const;
	virtual bool InteractLocal(float lx, float lz) { return door.Interact(lx, lz); }
	virtual const char* PromptLocal(float lx, float lz) const { return door.Prompt(lx, lz); }
	virtual bool ContainsLocal(float lx, float lz) const { return Dist(lx, lz, 0, 0) < 3.1f; }

private:
	DisplayList barrel, furniture;
	UnitDoor door;
	Light light;

	static void Staves(bool inside);                             // جدار البرميل من ألواح بفتحة باب
	void BuildBarrel();
	void BuildFurniture();
};

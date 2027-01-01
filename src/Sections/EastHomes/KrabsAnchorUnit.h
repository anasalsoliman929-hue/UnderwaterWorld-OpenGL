// KrabsAnchorUnit.h : بيت المرساة = مرساة عملاقة قاعدتها غرفة + KrabsAnchorFurniture (الأثاث) + Pearl (الشخصية)
#pragma once
#include "Core/HouseUnitBase.h"
#include "Core/UnitDoor.h"
#include "Graphics.h"
#include "Sections/EastHomes/Pearl.h"

// أثاث البيت: سرير لؤلؤة الوردي وطاولة الزينة ، وخزنة السيد سلطع وأكوام النقود وصندوق الكنز
class KrabsAnchorFurniture
{
public:
	void Build();
	void Draw() const { list.Call(); }
	void RegisterColliders(const HomeUnitBase& home, World& world) const;
private:
	DisplayList list;
	static void CoinPile(float x, float z, float r, int seed);
};

// ============================================================
//  المرساة: القاعدة (التاج) هي الغرفة ، منها ذراعان منحنيان بطرفين مدببين ، وفوقها الساق والعارضة والحلقة.
// ============================================================
class KrabsAnchorUnit : public HouseUnitBase
{
public:
	KrabsAnchorUnit();
	virtual void RegisterColliders(World& world);
	virtual void Update(float dt);
	virtual float Extent() const { return 15.0f; }

protected:
	virtual void Build();
	virtual void DrawOpaque() const;
	virtual void DrawTransparent() const;
	virtual bool InteractLocal(float lx, float lz) { return door.Interact(lx, lz); }
	virtual const char* PromptLocal(float lx, float lz) const { return door.Prompt(lx, lz); }
	virtual const char* ZoneLocal(float lx, float lz) const { return (fabsf(lx) < 7.0f && fabsf(lz) < 6.6f) ? "Mr. Krabs' Anchor" : NULL; }
	virtual bool ContainsLocal(float lx, float lz) const;

private:
	DisplayList anchor, room;
	KrabsAnchorFurniture furniture;
	Pearl pearl;
	UnitDoor door;

	void BuildAnchor();
	void BuildRoom();
};

// ChumBucketUnit.h : دلو الطعوم (Chum Bucket) = الدلو المعدني + ChumBucketFurniture (المختبر) + Plankton و Karen
#pragma once
#include "Core/HomeUnitBase.h"
#include "Core/UnitDoor.h"
#include "Graphics.h"
#include "Sections/Restaurants/Plankton.h"
#include "Sections/Restaurants/Karen.h"

// داخل الدلو: كاونتر ولوحة تحكم وخزانا اختبار متوهجان وطاولة زبائن وأنابيب
class ChumBucketFurniture
{
public:
	void Build();
	void Draw() const { list.Call(); }
	void DrawGlass() const;                                      // زجاج الخزانين
	void RegisterColliders(const HomeUnitBase& home, World& world) const;
private:
	DisplayList list;
	static float TankZ(int i) { return i == 0 ? 0.2f : 1.7f; }
};

// ============================================================
//  الدلو: سطح دوران يتسع نحو الأعلى، تُحذف منه خلايا الباب ، بحافة ومقبض مائل ولافتة.
// ============================================================
class ChumBucketUnit : public HomeUnitBase
{
public:
	ChumBucketUnit();
	virtual void RegisterColliders(World& world);
	virtual void Update(float dt);
	virtual Light* GetLight() { return &lamp; }
	virtual float Extent() const { return 15.0f; }

protected:
	virtual void Build();
	virtual void DrawOpaque() const;
	virtual void DrawTransparent() const;
	virtual bool InteractLocal(float lx, float lz) { return door.Interact(lx, lz); }
	virtual const char* PromptLocal(float lx, float lz) const { return door.Prompt(lx, lz); }
	virtual const char* ZoneLocal(float lx, float lz) const { return Dist(lx, lz, 0, 0) < 7.2f ? "Chum Bucket" : NULL; }
	virtual bool ContainsLocal(float lx, float lz) const { return Dist(lx, lz, 0, 0) < 4.1f; }
	virtual bool WoodLocal(float lx, float lz) const { return false; }

private:
	DisplayList bucket, room;
	ChumBucketFurniture furniture;
	Plankton plankton;
	Karen karen;
	UnitDoor door;
	Light lamp;

	static float RadiusAt(float y);
	static void BucketWall(float inset, float yTop, float ts, float r, float g, float b);     // جدار الدلو (inset = إزاحة للداخل للبطانة)
	void BuildBucket();
	void BuildRoom();
};

// SandyTreedomeUnit.h : قبة ساندي = قبة زجاجية ومدخل معزول + SandyFurniture (الشجرة والأثاث) + Sandy (الشخصية)
#pragma once
#include "Core/HouseUnitBase.h"
#include "Core/UnitDoor.h"
#include "Graphics.h"
#include "Sections/EastHomes/Sandy.h"

// داخل القبة: شجرة البلوط الكبيرة وطاولة نزهة وعجلة ركض وأثقال وحوض طيور وأزهار
class SandyFurniture
{
public:
	void Build();
	void Draw() const { list.Call(); }
	void RegisterColliders(const HomeUnitBase& home, World& world) const;
private:
	DisplayList list;
	static void Tree();
	static void PicnicTable();
	static void Gym();
	static void Garden();
};

// ============================================================
//  القبة: نصف كرة زجاجية شفافة (R = 9) على حلقة خرسانية ، بأضلاع معدنية ، وأمامها ممر دخول (Airlock) بباب معدني.
// ============================================================
class SandyTreedomeUnit : public HouseUnitBase
{
public:
	SandyTreedomeUnit();
	virtual void RegisterColliders(World& world);
	virtual void Update(float dt);
	virtual float Extent() const { return 17.0f; }

protected:
	virtual void Build();
	virtual void DrawOpaque() const;
	virtual void DrawTransparent() const;
	virtual bool InteractLocal(float lx, float lz) { return door.Interact(lx, lz); }
	virtual const char* PromptLocal(float lx, float lz) const { return door.Prompt(lx, lz); }
	virtual bool RoomLocal(float lx, float lz) const { return Dist(lx, lz, 0, 0) < 8.8f; }      // لا سقف يحجب الشمس: ليست ContainsLocal
	virtual const char* ZoneLocal(float lx, float lz) const { return (Dist(lx, lz, 0, 0) < 10.5f || (fabsf(lx) < 3.0f && lz > 0 && lz < 14.0f)) ? "Sandy's Treedome" : NULL; }

private:
	DisplayList frame, glass;
	SandyFurniture furniture;
	Sandy sandy;
	UnitDoor door;

	void BuildFrame();                                           // الحلقة والأضلاع والممر
	void BuildGlass();
};

// SquidwardMoaiUnit.h : بيت شفيق = رأس حجري (Moai) مجوّف + SquidwardFurniture (الأثاث) + Squidward (الشخصية)
#pragma once
#include "Core/HouseUnitBase.h"
#include "Core/UnitDoor.h"
#include "Graphics.h"
#include "Sections/WestHomes/Squidward.h"

// أثاث فنّان: سرير وكرسي وحامل لوحات وكلارينيت على حامل ومكتبة وصور شخصية وطاولة شاي
class SquidwardFurniture
{
public:
	void Build();
	void Draw() const { list.Call(); }
	void RegisterColliders(const HomeUnitBase& home, World& world) const;
private:
	DisplayList list;
	static void Clarinet();
};

// ============================================================
//  الرأس الحجري: 4 أوجه تضيق نحو الأعلى، على الواجهة حاجب بارز وأنف طويل وعينان (نافذتان) والباب تحت الأنف.
//  الواجهة شبكة خلايا تُحذف منها خلايا الباب. الداخل غرفة واحدة بورق جدران وأرضية خشب.
// ============================================================
class SquidwardMoaiUnit : public HouseUnitBase
{
public:
	SquidwardMoaiUnit();
	virtual void RegisterColliders(World& world);
	virtual void Update(float dt);
	virtual float Extent() const { return 13.0f; }

protected:
	virtual void Build();
	virtual void DrawOpaque() const;
	virtual void DrawTransparent() const;
	virtual bool InteractLocal(float lx, float lz) { return door.Interact(lx, lz); }
	virtual const char* PromptLocal(float lx, float lz) const { return door.Prompt(lx, lz); }
	virtual const char* ZoneLocal(float lx, float lz) const { return (fabsf(lx) < 6.0f && fabsf(lz) < 6.8f) ? "Squidward's House" : NULL; }
	virtual bool ContainsLocal(float lx, float lz) const;

private:
	DisplayList shell, room;
	SquidwardFurniture furniture;
	Squidward squidward;
	UnitDoor door;

	static float Taper(float y);                                 // نسبة عرض الرأس عند الارتفاع y
	static void ShellVertex(int side, float u, float y);         // نقطة على أحد الأوجه (u من -1 إلى 1)
	void BuildShell();
	void BuildRoom();
};

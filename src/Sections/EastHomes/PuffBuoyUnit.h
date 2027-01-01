// PuffBuoyUnit.h : عوّامة مدام نفيخة (مدرسة القوارب) = العوّامة + PuffBuoyFurniture (الصف) + MrsPuff (الشخصية)
#pragma once
#include "Core/HouseUnitBase.h"
#include "Core/UnitDoor.h"
#include "Graphics.h"
#include "Sections/EastHomes/MrsPuff.h"

// صف تعليم القيادة: سبورة ومكتب المعلمة ومقاعد الطلاب ورف كؤوس وكتب ومجسم قارب وإشارة مرور ولافتة توقف وأقماع
class PuffBuoyFurniture
{
public:
	void Build();
	void Draw() const { list.Call(); }
	void RegisterColliders(const HomeUnitBase& home, World& world) const;
private:
	DisplayList list;
	static void TeacherDesk();
	static void StudentDesk(float x, float z);
	static void Shelf();
	static void RoadSigns();
};

// ساحة التدريب بجانب المدرسة: خط بداية وأقماع متعرجة وعلمان (لا تصادم للأقماع حتى يمرّ عليها المتدربون)
class DrivingCourse
{
public:
	void Build();
	void Draw() const { list.Call(); }
	void RegisterColliders(const HomeUnitBase& home, World& world) const;
private:
	DisplayList list;
};

// ============================================================
//  العوّامة: أسطوانة حمراء وبيضاء تُحذف منها خلايا الباب ، حولها طوق نجاة ، وفوقها برج مخروطي بفانوس ولافتة المدرسة.
// ============================================================
class PuffBuoyUnit : public HouseUnitBase
{
public:
	PuffBuoyUnit();
	virtual void RegisterColliders(World& world);
	virtual void Update(float dt);
	virtual float Extent() const { return 32.0f; }

protected:
	virtual void Build();
	virtual void DrawOpaque() const;
	virtual void DrawTransparent() const;
	virtual bool InteractLocal(float lx, float lz) { return door.Interact(lx, lz); }
	virtual const char* PromptLocal(float lx, float lz) const { return door.Prompt(lx, lz); }
	virtual const char* ZoneLocal(float lx, float lz) const { return Dist(lx, lz, 0, 0) < 7.0f ? "Mrs. Puff's Boating School" : NULL; }
	virtual bool ContainsLocal(float lx, float lz) const { return Dist(lx, lz, 0, 0) < 4.0f; }

private:
	DisplayList buoy, room;
	PuffBuoyFurniture furniture;
	DrivingCourse course;
	MrsPuff mrsPuff;
	UnitDoor door;
	float time;

	static void Drum(float radius, float yTop, bool inside);     // جدار أسطواني بفتحة الباب
	void BuildBuoy();
	void BuildTower();
	void BuildRoom();
};

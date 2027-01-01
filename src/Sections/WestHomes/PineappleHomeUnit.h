// PineappleHomeUnit.h : بيت الأناناس = الهيكل + PineappleFurniture (الأثاث) + SpongeBob (الشخصية)
#pragma once
#include "Core/HouseUnitBase.h"
#include "Core/Door.h"
#include "Graphics.h"
#include "Sections/WestHomes/SpongeBob.h"

// أثاث البيت: سرير وكومودينو وطاولة وكراسٍ وثلاجة ولوحات
class PineappleFurniture
{
public:
	void Build();
	void Draw() const { list.Call(); }
	void RegisterColliders(const HomeUnitBase& home, World& world) const;
private:
	DisplayList list;
};

// ============================================================
//  بيت الأناناس التفاعلي
//  الجسم سطح دوران: r(t) = R*sqrt(1 - w^10) ، w = 2t-1 ، t = y/H  (جوانب شبه مستقيمة وأعلى/أسفل مدورين)
//  قشرة خارجية بنسيج معينات + بطانة داخلية بورق جدران (سطح دوران أصغر بـ 0.15) + أرضية خشب وسقف وأثاث ولوحات.
//  الباب مستطيل بمفصلة وأمامه منحدر. الجدار الدائري تصادمه 29 صندوقاً (مع فتحة للباب).
//  F قرب الباب = فتح/إغلاق ، وداخله Z المصباح و X الستارة و C المسجّل
// ============================================================
struct PineWindow { float ang, y, rad; };

class PineappleHomeUnit : public HouseUnitBase
{
public:
	PineappleHomeUnit() : chAmb(-1) {}
	virtual void RegisterColliders(World& world);
	virtual void Update(float dt) { door.Update(dt); spongeBob.Update(dt, visitorX, visitorZ); UpdateItems(dt); }

	static float RadiusAt(float y);                              // نصف قطر القشرة عند الارتفاع y
	static float LiningR(float y);                               // نصف قطر الجدار الداخلي
	virtual float Extent() const { return 18.0f; }

protected:
	virtual void Build();
	virtual void DrawOpaque() const;
	virtual void DrawTransparent() const;
	virtual bool InteractLocal(float lx, float lz);
	virtual const char* PromptLocal(float lx, float lz) const;
	virtual const char* ZoneLocal(float lx, float lz) const { return Dist(lx, lz, 0, 0) < 9.0f ? "Pineapple House" : NULL; }
	virtual bool ContainsLocal(float lx, float lz) const { return lx * lx + lz * lz < 3.9f * 3.9f; }
	virtual bool WoodLocal(float lx, float lz) const { return ContainsLocal(lx, lz) || (fabsf(lx) < 1.4f && lz > 3.5f && lz < 7.5f); }
	virtual float FloorLocal(float lx, float lz) const;
	virtual void SoundsLocal(float lx, float lz, float dt);

private:
	DisplayList body, lining, details, room;
	PineappleFurniture furniture;
	SpongeBob spongeBob;
	Door door;
	int chAmb;
	enum { SL = 24, ST = 24, JLO = 5, JHI = 10, JCEIL = 15 };    // شبكة الجسم ، صفوف فتحة الباب (JLO..JHI) ، صف السقف

	static const PineWindow& Win(int i);
	static float StackY(int j);                                  // كثافة أكبر عند الطرفين
	static float CeilY() { return StackY(JCEIL); }
	static void PineVertex(int j, int i, float off, float us, float vs, bool skin);
	void BuildBody();
	void BuildLining();
	void BuildDetails();
	void BuildRoom();
};

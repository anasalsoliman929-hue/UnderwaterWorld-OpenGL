// AmusementParkUnit.h : مدينة الألعاب = السور الخشبي والقوس والصالة وقناديل البحر + Carousel + FerrisWheel + ArcadeFurniture
#pragma once
#include "Core/HomeUnitBase.h"
#include "Core/Door.h"
#include "Graphics.h"
#include "Sections/AmusementPark/Rides.h"

// داخل صالة الأركيد: آلات الألعاب وآلة المخلب ورفوف الجوائز والكاونتر
class ArcadeFurniture
{
public:
	ArcadeFurniture() : time(0) {}
	void Build();
	void Update(float dt) { time += dt; }
	void Draw() const;
	void DrawGlass() const;                                      // زجاج آلة المخلب
	void RegisterColliders(const HomeUnitBase& home, World& world) const;
private:
	DisplayList list;
	float time;
};

// ============================================================
//  مدينة الألعاب (المنطقة 3) "Jellyfish Fields": قوس مرجاني بلافتة ، دوّامة بأحصنة بحر تدور وتصعد وتهبط ، دولاب هواء
//  بـ12 مقصورة تبقى معتدلة ، قنديل بحر عائم (شفاف) ينبض وتتمايل مجساته ، وصالة ألعاب "Arcade" بداخلها كامل:
//  بلاط ملون ، 5 آلات ألعاب بشاشات ، آلة مخلب بمخلب متحرك وزجاج شفاف ، رفوف جوائز ، وكاونتر وكاشير.
//  F قرب باب الصالة = فتح/إغلاق ، F قرب الدوّامة أو الدولاب = إيقاف/تشغيل
// ============================================================
class AmusementParkUnit : public HomeUnitBase
{
public:
	AmusementParkUnit() : time(0), chCar(-1), chWheel(-1), chArcade(-1), fxTimer(6.0f), fxN(0) {}
	virtual void RegisterColliders(World& world);
	virtual void Update(float dt);
	virtual Light* GetLight() { return &light; }

protected:
	virtual void Build();
	virtual void DrawOpaque() const;
	virtual void DrawTransparent() const;
	virtual bool InteractLocal(float lx, float lz);
	virtual const char* PromptLocal(float lx, float lz) const;
	virtual const char* ZoneLocal(float lx, float lz) const { return (fabsf(lx) < 30.0f && lz > -24.0f && lz < 24.0f) ? "Jellyfish Fields" : NULL; }
	virtual bool ContainsLocal(float lx, float lz) const { return lx > -7.6f && lx < 3.6f && lz > -18.1f && lz < -9.9f; }
	virtual void SoundsLocal(float lx, float lz, float dt);

private:
	DisplayList arch, hall, fence;
	Carousel carousel;
	FerrisWheel wheel;
	ArcadeFurniture furniture;
	Door door;
	Light light;
	float time;
	int chCar, chWheel, chArcade;
	float fxTimer;
	int fxN;

	static bool FenceRun(int k, float& x0, float& z0, float& x1, float& z1);     // أضلاع السور (مدخل واحد عند القوس)
	void BuildFence();
	void BuildArch();                                            // القوس المرجاني واللافتة
	void BuildHall();                                            // جدران الصالة وسقف الخيمة والبلاط
	void Jelly(float x, float y, float z, float ph) const;       // قنديل بحر عائم
	static void Pyramid(float x0, float z0, float x1, float z1, float y0, float ax, float ay, float az, int n);
};

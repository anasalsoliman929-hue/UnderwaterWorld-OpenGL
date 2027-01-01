// PatrickRockUnit.h : بيت الصخرة = الصخرة المتحركة + PatrickFurniture (الأثاث) + Patrick (الشخصية)
#pragma once
#include "Core/HouseUnitBase.h"
#include "Graphics.h"
#include "Sections/WestHomes/Patrick.h"

// الغرفة تحت الصخرة: أرض رملية وسجادة وتلفاز وسرير وطاولة حجرية ومصباح
class PatrickFurniture
{
public:
	void Build();
	void Draw(float glow) const;                                 // glow: توهج الشاشة 0..1
	void RegisterColliders(const HomeUnitBase& home, World& world) const;
private:
	DisplayList list;
};

// ============================================================
//  بيت باتريك: صخرة بنية ضخمة كما في المسلسل (وليست قبة رمادية بباب).
//  F قربها = ترتفع الصخرة 3.8 متر فتكشف غرفة تحتها (أرض رملية ، تلفاز بشاشة ، سرير ، طاولة حجرية ، مصباح)
//  و F مرة ثانية = تنزل (لا تنزل وأنت تحتها). وهي سطح دوران بتشويه وأوجه مسطحة وخامة صخر بني (tools/make_textures.py)
// ============================================================
class PatrickRockUnit : public HouseUnitBase
{
public:
	PatrickRockUnit();
	virtual void RegisterColliders(World& w);
	virtual void Update(float dt);
	virtual float Extent() const { return 18.0f; }

protected:
	virtual void Build();
	virtual void DrawOpaque() const;
	virtual void DrawTransparent() const;
	virtual bool InteractLocal(float lx, float lz);
	virtual const char* PromptLocal(float lx, float lz) const;
	virtual const char* ZoneLocal(float lx, float lz) const { return Dist(lx, lz, 0, 0) < 10.0f ? "Patrick's Rock" : NULL; }
	virtual bool ContainsLocal(float lx, float lz) const;
	virtual bool WoodLocal(float lx, float lz) const { return false; }      // أرض رملية

private:
	DisplayList rock, pebbles;
	PatrickFurniture furniture;
	Patrick patrick;
	float p, target;                                             // p: ارتفاع الصخرة 0..1 ، target: الهدف
	bool landing;
	World* world;
	int down[3], up[3];                                          // صناديق الصخرة وهي منزلة / مرفوعة
};

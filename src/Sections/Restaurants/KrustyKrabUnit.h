// KrustyKrabUnit.h : مطعم مقرمش سلطع = الهيكل والواجهة + KrustyKrabFurniture (الأثاث) + MrKrabs (الشخصية)
#pragma once
#include "Core/HomeUnitBase.h"
#include "Core/Door.h"
#include "Graphics.h"
#include "Sections/Restaurants/MrKrabs.h"

// أثاث المطعم: الكاونتر والكاشير والمطبخ والطاولات واللوحات في الداخل ، والمظلات والبراميل والمرساة على الرصيف
class KrustyKrabFurniture
{
public:
	void Build();
	void Draw() const { inside.Call(); props.Call(); }
	void RegisterColliders(const HomeUnitBase& home, World& world) const;
private:
	DisplayList inside, props;
	static float TX(int t);                                      // مواضع الطاولات الداخلية
	static float TZ(int t);
	void BuildInside();
	void BuildProps();
};

// ============================================================
//  مطعم السلطع (Krusty Krab): مبنى خشبي بحجم 16 × 12 وسقف مقوّس كالسفينة المقلوبة
//  الخارج: ألواح خشب ، نافذتان دائريتان (بورثول) بحلقات معدنية وزجاج شفاف ، لافتة السلطع الحمراء ، أطواق نجاة ،
//          فوانيس ، رايات ملونة ، رصيف خشبي أمامه بطاولات ومظلات وبراميل ومرساة ، ورمح علم فوق السقف.
//  الداخل: أرضية خشب ، كاونتر وكاشير ، مطبخ (شواية وقلاية وثلاجة ورف) ، لوحة القائمة ، عجلة سفينة ، لوحات مؤطرة
//          (منها أول دولار) ، طاولات بكراسي حمراء وزجاجات كاتشب وخردل ، ومصباحان معلقان.
//  الجدار الأمامي شبكة خلايا 25 سم تُحذف منها الخلايا داخل الباب والنافذتين فتُرى الداخلية فعلاً من الخارج.
//  F قرب الباب = فتح/إغلاق ، F قرب الكاشير = تشغيل/إطفاء الإضاءة
// ============================================================
class KrustyKrabUnit : public HomeUnitBase
{
public:
	KrustyKrabUnit() : lightOn(true), chAmb(-1) {}
	virtual void RegisterColliders(World& world);
	virtual void Update(float dt) { door.Update(dt); mrKrabs.Update(dt, visitorX, visitorZ); }
	virtual Light* GetLight() { return &light; }
	virtual float Extent() const { return 26.0f; }

protected:
	virtual void Build();
	virtual void DrawOpaque() const;
	virtual void DrawTransparent() const;
	virtual bool InteractLocal(float lx, float lz);
	virtual const char* PromptLocal(float lx, float lz) const;
	virtual const char* ZoneLocal(float lx, float lz) const { return (fabsf(lx) < 12.0f && lz > -9.0f && lz < 15.0f) ? "Krusty Krab" : NULL; }
	virtual bool ContainsLocal(float lx, float lz) const { return fabsf(lx) < 8.0f && fabsf(lz) < 6.0f; }
	virtual bool WoodLocal(float lx, float lz) const { return ContainsLocal(lx, lz) || (fabsf(lx) < 8.5f && lz > 6.2f && lz < 12.5f); }
	virtual void SoundsLocal(float lx, float lz, float dt);

private:
	DisplayList shell, front, floor;
	KrustyKrabFurniture furniture;
	MrKrabs mrKrabs;
	Door door;
	Light light;
	bool lightOn;
	int chAmb;

	static bool InHole(float x, float y);                        // هل مركز الخلية داخل فتحة؟ (الباب أو إحدى النافذتين)
	void BuildShell();
	void BuildFront();
	void BuildFloor();
};

// HouseUnitBase.h : أب البيوت الستة. كل بيت يرث منه ثلاث قطع تفاعلية بالضبط (غير الباب) بالمفاتيح نفسها:
//   Z المصباح ، X الستارة ، C المسجّل. البيت يحدد أماكنها وألوانها فقط ، والمفاتيح تعمل داخل البيت
#pragma once
#include "Core/HomeUnitBase.h"
#include "Core/HouseItems.h"

class HouseUnitBase : public HomeUnitBase
{
public:
	enum { ITEMS = 3 };
	HouseUnitBase() { items[0] = &lamp; items[1] = &curtain; items[2] = &radio; }
	virtual Light* GetLight() { return &lamp.light; }

protected:
	LampItem lamp;
	CurtainItem curtain;
	RadioItem radio;

	virtual bool RoomLocal(float lx, float lz) const { return ContainsLocal(lx, lz); }      // أين تعمل المفاتيح الثلاثة
	virtual bool PressKeyLocal(char key, float lx, float lz);
	virtual const char* KeyPromptLocal(char key, float lx, float lz) const;
	void UpdateItems(float dt);
	void DrawItems() const;
	void RegisterItems(World& world) const;                      // تصادم طاولة المسجّل

private:
	HouseItem* items[ITEMS];
};

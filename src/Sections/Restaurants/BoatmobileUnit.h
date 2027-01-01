// BoatmobileUnit.h : المركبة البرية: السيارة القاربية الزرقاء. يقودها اللاعب ، وعند الخروج تبقى حيث توقفت ويظهر بجانبها
#pragma once
#include "Sections/Restaurants/BoatCarUnit.h"

class BoatmobileUnit : public BoatCarUnit
{
public:
	BoatmobileUnit() {}
	virtual bool Park(float px, float pz, float heading) { MoveTo(px, y, pz, -heading); speed = 0; return true; }      // نقل سريع مع السائق (مفاتيح 1..9)
	virtual void Leave(float& px, float& pz, float& heading);    // أول مكان خالٍ بجانبها

protected:
	virtual void Build();
	virtual void Settle(float dt);                               // تتبع الأرض
	virtual void DrawOpaque() const { DrawHull(); }
	virtual void DrawTransparent() const { DrawGlass(); }
	virtual const char* BoardText() const { return "drive the boatmobile"; }
};

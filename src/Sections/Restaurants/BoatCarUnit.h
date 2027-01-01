// BoatCarUnit.h : هيكل سيارة قاربية: قارب بعجلات تدور ومقود ومروحة وزجاج أمامي (الابن يعطيه لوناً وسلوكاً)
//   المقدمة نحو -z محلياً. العجلات عند y = 0
#pragma once
#include "Vehicles/DrivableUnit.h"

class BoatCarUnit : public DrivableUnit
{
public:
	BoatCarUnit() : DrivableUnit(1.0f, 2.4f, 1.8f, 1.5f, 11.0f), wheelAng(0), propAng(0) {}
	virtual float Extent() const { return 4.0f; }

protected:
	void BuildHull(float r, float g, float b);                   // لون الهيكل
	void DrawHull() const;                                       // الهيكل + العجلات والمقود والمروحة
	void DrawGlass() const;                                      // الظل والزجاج الأمامي
	void Roll(float dt);                                         // دوران العجلات والمروحة حسب السرعة

private:
	DisplayList hull, wheel;
	float wheelAng, propAng;
	static void Tri(const float* a, const float* b, const float* c);
};

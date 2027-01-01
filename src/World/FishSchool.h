// FishSchool.h : مجموعات الأسماك
#pragma once
#include "Common.h"

// ============================================================
//  أسماك تسبح في دوائر (4 مجموعات × 6 أسماك): جسم مضغوط + ذيل يتمايل + زعنفة وعينان
// ============================================================
class FishSchool
{
public:
	FishSchool() : time(0) {}
	void Update(float dt) { time += dt; }
	void Render(float cx, float cz) const;
private:
	float time;
	static float SX(int s) { static const float v[4] = {-8, 24, 50, -35}; return v[s]; }
	static float SY(int s) { static const float v[4] = {9, 11, 7, 10}; return v[s]; }
	static float SZ(int s) { static const float v[4] = {-4, -30, -38, 18}; return v[s]; }
	static const float* Col(int s);
};

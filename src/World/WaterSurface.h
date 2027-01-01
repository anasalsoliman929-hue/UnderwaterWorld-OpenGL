// WaterSurface.h : سطح الماء
#pragma once
#include "Common.h"

// ============================================================
//  سطح الماء (يُرى من الأسفل): شبكة تتبع الكاميرا وتتموج بجمع جيوب، شبه شفافة
// ============================================================
class WaterSurface
{
public:
	WaterSurface() : time(0) {}
	void Update(float dt) { time += dt; }

	void Render(float cx, float cz) const;

private:
	float time;
	float Wave(float x, float z) const;
};

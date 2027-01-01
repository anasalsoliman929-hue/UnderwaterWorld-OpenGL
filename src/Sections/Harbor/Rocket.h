// Rocket.h : الصاروخ ومساره (Sine Wave)
#pragma once
#include "Common.h"

// ============================================================
//  الصاروخ: منصة إطلاق + عدّ تنازلي 3 ثوانٍ + إقلاع يتسارع على مسار Sine Wave
//    الارتفاع  y(t) = 4t + 3t²        الانحراف  x(y) = A sin(2π y / λ)     (A = 5 ، λ = 22)
//    يميل جسمه مع مماس المسار ، وخلفه لهب ومسار فقاعات. بعد تجاوز سطح الماء (y>62) يختفي 4 ثوانٍ ثم يعود للمنصة.
// ============================================================
class Rocket
{
public:
	Rocket() : state(0), t(0), trailTimer(0) {}
	bool Idle() const { return state == 0; }
	bool Flying() const { return state == 1 || state == 2; }
	int  State() const { return state; }                 // 0 منصة ، 1 عدّ تنازلي ، 2 يطير ، 3 اختفى
	void Pos(float& x, float& y) const { x = X(); y = Y(); }
	void Launch() { if (state == 0) { state = 1; t = 0; trail.clear(); } }

	void Update(float dt);

	float Y() const { return 4.0f * t + 3.0f * t * t; }
	float X() const { return 5.0f * sinf(2.0f * PI * Y() / 22.0f); }
	float Tilt() const { return -atanf(5.0f * 2.0f * PI / 22.0f * cosf(2.0f * PI * Y() / 22.0f)) * RAD2DEG; }   // ميل المماس

	void DrawBody() const;                                // يُستدعى بعد الانتقال إلى مركز المنصة

	void DrawEffects(float time) const;                   // في المرحلة الشفافة: لهب + مسار فقاعات (مزج بالجمع)

private:
	int state;                      // 0 على المنصة ، 1 عدّ تنازلي ، 2 يطير ، 3 اختفى
	float t, trailTimer;
	std::vector<float> trail;
};

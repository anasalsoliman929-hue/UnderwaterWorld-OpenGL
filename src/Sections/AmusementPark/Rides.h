// Rides.h : ألعاب مدينة الألعاب (الدوّامة ودولاب الهواء) - كل لعبة صنف مستقل مركزه نقطة الأصل
#pragma once
#include "Common.h"
#include "Graphics.h"

// الدوّامة: منصة تدور + مظلة مخططة + 8 أحصنة بحر تصعد وتهبط
class Carousel
{
public:
	Carousel() : time(0), carAng(0), on(true) {}
	void Update(float dt) { if (on) { time += dt; carAng += 28.0f * dt; } }      // الإيقاف يجمّد الدوران والصعود معاً ، والتشغيل يكمل من الموضع نفسه
	void Toggle() { on = !on; }
	bool On() const { return on; }
	void Draw() const;
private:
	float time, carAng;                                          // زمن الصعود والهبوط ، وزاوية الدوران
	bool on;
};

// دولاب الهواء: حلقتان وأذرع تدور ، والمقصورات تتدلى معتدلة
class FerrisWheel
{
public:
	FerrisWheel() : wheelAng(0), on(true) {}
	void Build();                                                // الأرجل الثابتة
	void Update(float dt) { if (on) wheelAng += 9.0f * dt; }
	void Toggle() { on = !on; }
	bool On() const { return on; }
	void Draw() const;
private:
	DisplayList legs;
	float wheelAng;
	bool on;
};

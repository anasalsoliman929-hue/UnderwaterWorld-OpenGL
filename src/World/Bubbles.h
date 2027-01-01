// Bubbles.h : الفقاعات الصاعدة
#pragma once
#include "Common.h"

// ============================================================
//  فقاعات صاعدة: مواضعها ثابتة في العالم وتتكرر كل 80 وحدة (فلا تتحرك مع الكاميرا) ، ارتفاعها يتغير بالزمن
// ============================================================
class Bubbles
{
public:
	Bubbles() : time(0) {}
	void Update(float dt) { time += dt; }
	void Render(float cx, float cz) const;
private:
	float time;
	static float Wrap(float v, float c) { return v - 80.0f * floorf((v - c) / 80.0f + 0.5f); }       // أقرب نسخة من v إلى c
};

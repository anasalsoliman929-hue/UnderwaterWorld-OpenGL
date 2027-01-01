#include "Common.h"
#include "Core/Door.h"
#include "Sound.h"

void Door::Toggle()
{
	target = (target == 0.0f) ? openAngle : 0.0f;
	if (target != 0.0f) { closing = false; Sound::PlayEffect(sndOpen, 0.9f); if (sndExtra) Sound::PlayEffect(sndExtra, 0.7f); }     // صوت الفتح فوراً
	else closing = true;                                                                        // ارتطام الإغلاق عند الوصول
}

void Door::Update(float dt)
{
	float step = 140.0f * dt, d = target - angle;
	if (fabsf(d) <= step) angle = target; else angle += (d > 0 ? step : -step);
	if (world) world->SetBoxEnabled(box, fabsf(angle) < 30.0f);     // الممر يصير حراً بعد 30 درجة
	if (closing && angle == 0.0f) { closing = false; Sound::PlayEffect(sndClose, 0.9f); if (sndExtra) Sound::PlayEffect(sndExtra, 0.5f); }
}

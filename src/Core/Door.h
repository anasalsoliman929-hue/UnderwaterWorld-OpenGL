// Door.h : باب بمفصلة (أنيميشن + تصادم يُعطَّل عند الفتح)
#pragma once
#include "Common.h"
#include "Collision.h"

// ============================================================
//  الباب: زاوية 0 = مغلق ، openAngle = مفتوح. صندوق تصادمه يُعطَّل حين ينفتح بما يكفي.
//  المبنى يرسم لوح الباب بنفسه:  glTranslatef(المفصلة); glRotatef(door.angle, 0,1,0); ...
// ============================================================
class Door
{
public:
	float angle;
	Door() : angle(0), target(0), openAngle(-100), world(NULL), box(-1), closing(false), sndOpen("fx_door_open.wav"), sndClose("fx_door_close.wav"), sndExtra(NULL) {}
	void SetSounds(const char* open, const char* close, const char* extra = NULL) { sndOpen = open; sndClose = close; sndExtra = extra; }   // extra: جرس المحل مثلاً
	void Init(World& w, const AABB& closedBox, float openAng) { world = &w; box = w.AddBox(closedBox); openAngle = openAng; }
	void Toggle();
	bool IsOpen() const { return target != 0.0f; }
	void Update(float dt);
private:
	float target, openAngle;
	World* world;
	int box;
	bool closing;
	const char *sndOpen, *sndClose, *sndExtra;
};

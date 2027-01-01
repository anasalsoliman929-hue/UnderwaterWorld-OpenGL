// UnitDoor.h : باب كامل لمبنى = Door (الحركة والصوت والتصادم) + لوح مرسوم + نص زر F ، وكل مواضعه محلية بالنسبة للمبنى
#pragma once
#include "Core/Door.h"
#include "Core/HomeUnitBase.h"
#include "Graphics.h"

class UnitDoor
{
public:
	UnitDoor(float halfWidth, float height, float z);            // الباب في الواجهة (+z) عند العمق z ، ومفصلته على الجانب الأيسر
	void Build(const char* texture, float r, float g, float b, bool wheel = false);     // wheel: عجلة غواصة بدل المقبض
	void SetSounds(const char* open, const char* close, const char* extra = NULL) { door.SetSounds(open, close, extra); }
	void Register(const HomeUnitBase& home, World& world);
	void Update(float dt) { door.Update(dt); }
	void Draw() const;

	bool Interact(float lx, float lz);                           // F قرب الباب = فتح/إغلاق
	const char* Prompt(float lx, float lz) const;
	bool IsOpen() const { return door.IsOpen(); }

private:
	float hw, h, z;
	Door door;
	DisplayList panel;

	bool Near(float lx, float lz) const;
};

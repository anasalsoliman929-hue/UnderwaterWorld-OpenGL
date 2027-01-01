// HarborUnit.h : شاطئ الميناء (المنطقة 4): ممشى ورصيف خشبي فوق البحيرة بمراسٍ للمركبات ، ورافعة وصناديق وعوّامات ،
//   والفنار بشعاعه الدوار ، ومنصة إطلاق الصاروخ. (البحيرة نفسها في World/Lake ، والكشك HarborKioskUnit ، والمركبات WaterCraftUnit)
//   F قرب المنصة = إطلاق الصاروخ (عدّ تنازلي ثم Sine Wave)
#pragma once
#include "Core/HomeUnitBase.h"
#include "Graphics.h"
#include "Sections/Harbor/Rocket.h"

class HarborUnit : public HomeUnitBase
{
public:
	HarborUnit();
	virtual void RegisterColliders(World& world);
	virtual void Update(float dt);
	virtual Light* GetLight() { return &lantern; }
	virtual Light* GetLight2() { return &beam; }

protected:
	virtual void Build();
	virtual void DrawOpaque() const;
	virtual void DrawTransparent() const;
	virtual bool InteractLocal(float lx, float lz);
	virtual const char* PromptLocal(float lx, float lz) const { return NearPad(lx, lz) ? "launch the rocket" : NULL; }
	virtual const char* ZoneLocal(float lx, float lz) const { return (fabsf(lx) < 28.0f && lz > -12.0f && lz < 46.0f) ? "Harbor" : NULL; }
	virtual bool WoodLocal(float lx, float lz) const { return OnDeck(lx, lz) || (fabsf(lx) < 2.6f && lz > -10.0f && lz < 6.6f); }
	virtual float FloorLocal(float lx, float lz) const;          // سطح الرصيف فوق الماء
	virtual void SoundsLocal(float lx, float lz, float dt);

private:
	DisplayList pier, props, launchPad, lighthouse;
	Light lantern, beam;                                         // فانوس الرصيف ، وضوء الفنار البقعي
	Rocket rocket;
	float time;
	int chAmb, chRocket;
	float hornTimer;
	int prevState;

	static bool OnDeck(float lx, float lz);
	bool NearPad(float lx, float lz) const { return rocket.Idle() && Dist(lx, lz, 8.0f, -1.0f) < 5.5f; }
	void AimBeam();                                              // الضوء البقعي يتبع دوران الشعاع المرسوم
	void BuildPier();                                            // الممشى والرصيف وأعمدته وحباله
	void BuildProps();                                           // اللافتة والرافعة والصناديق والبراميل والمرجان
	void BuildLaunchPad();
	void BuildLighthouse();
	void Buoy(float x, float z, float phase, bool red) const;    // عوّامة بعلم تتمايل على سطح الماء
	static void Crate(float x, float y, float z, float s, float yaw);
	static void Barrel(float x, float y, float z);
};

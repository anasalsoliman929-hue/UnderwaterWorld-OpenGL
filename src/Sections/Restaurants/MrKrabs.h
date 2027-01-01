// MrKrabs.h : شخصية السيد سلطع (سلطعون أحمر بمخلبين كبيرين وعينين على ساقين طويلتين)
#pragma once
#include "Characters/CharacterBase.h"

class MrKrabs : public CharacterBase
{
protected:
	virtual void DrawBody() const;
	virtual void DrawArm() const { OneArm(1); }
	virtual ArmPose Arm() const { ArmPose a = {0.55f, 1.25f, 0, 22.0f, 14.0f}; return a; }
private:
	static void OneArm(int s);                                   // s = 1 الذراع الملوّحة ، -1 الأخرى
	static void Claw(float side);                                // المخلب عند نقطة الأصل، يفتح للأعلى
};

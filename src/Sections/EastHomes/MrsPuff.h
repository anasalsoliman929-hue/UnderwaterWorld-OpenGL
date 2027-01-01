// MrsPuff.h : شخصية مدام نفيخة (سمكة منتفخة بقبعة بحّار وفستان أزرق ، تنتفخ قليلاً كل بضع ثوانٍ)
#pragma once
#include "Characters/CharacterBase.h"

class MrsPuff : public CharacterBase
{
protected:
	virtual void DrawBody() const;
	virtual void DrawArm() const { OneArm(1); }
	virtual ArmPose Arm() const { ArmPose a = {0.60f, 1.28f, 0, 80.0f, 16.0f}; return a; }
	virtual float Puff(float t) const;
private:
	static void OneArm(int s);                                   // s = 1 الذراع الملوّحة ، -1 الأخرى
};

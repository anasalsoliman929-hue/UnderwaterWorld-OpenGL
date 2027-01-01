// Patrick.h : شخصية باتريك (نجم بحر وردي بسروال أخضر مزهّر)
#pragma once
#include "Characters/CharacterBase.h"

class Patrick : public CharacterBase
{
protected:
	virtual void DrawBody() const;
	virtual void DrawArm() const { OneArm(1); }
	virtual ArmPose Arm() const { ArmPose a = {0.45f, 1.38f, 0, 85.0f, 16.0f}; return a; }
private:
	static void OneArm(int s);                                   // s = 1 الذراع الملوّحة ، -1 الأخرى
};

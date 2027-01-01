// Pearl.h : شخصية لؤلؤة (حوت رمادي بشعر أشقر وزي التشجيع الوردي)
#pragma once
#include "Characters/CharacterBase.h"

class Pearl : public CharacterBase
{
protected:
	virtual void DrawBody() const;
	virtual void DrawArm() const { OneArm(1); }
	virtual ArmPose Arm() const { ArmPose a = {0.45f, 1.12f, 0, 32.0f, 16.0f}; return a; }
private:
	static void OneArm(int s);                                   // s = 1 الذراع الملوّحة ، -1 الأخرى
};

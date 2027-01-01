// Sandy.h : شخصية ساندي (سنجاب ببدلة غوص بيضاء وخوذة زجاجية شفافة)
#pragma once
#include "Characters/CharacterBase.h"

class Sandy : public CharacterBase
{
protected:
	virtual void DrawBody() const;
	virtual void DrawArm() const { OneArm(1); }
	virtual ArmPose Arm() const { ArmPose a = {0.34f, 1.38f, 0, 28.0f, 14.0f}; return a; }
	virtual void DrawGlass() const;                              // الخوذة
private:
	static void OneArm(int s);                                   // s = 1 الذراع الملوّحة ، -1 الأخرى
};

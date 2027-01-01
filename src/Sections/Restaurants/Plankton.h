// Plankton.h : شخصية شمشون (كائن أخضر صغير بعين واحدة وقرني استشعار)
#pragma once
#include "Characters/CharacterBase.h"

class Plankton : public CharacterBase
{
protected:
	virtual void DrawBody() const;
	virtual void DrawArm() const { OneArm(1); }
	virtual ArmPose Arm() const { ArmPose a = {0.15f, 0.38f, 0, 100.0f, 18.0f}; return a; }
private:
	static void OneArm(int s);                                   // s = 1 الذراع الملوّحة ، -1 الأخرى
};

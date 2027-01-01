// Squidward.h : شخصية شفيق (رأس كبير وأنف متدلٍّ وست مجسات وقميص بني)
#pragma once
#include "Characters/CharacterBase.h"

class Squidward : public CharacterBase
{
protected:
	virtual void DrawBody() const;
	virtual void DrawArm() const { OneArm(1); }
	virtual ArmPose Arm() const { ArmPose a = {0.18f, 1.42f, 0, 100.0f, 9.0f}; return a; }
private:
	static void OneArm(int s);                                   // s = 1 الذراع الملوّحة ، -1 الأخرى
};

// Karen.h : كارين (حاسوب متحرك على عجلات، على شاشته موجة خضراء)
#pragma once
#include "Characters/CharacterBase.h"

class Karen : public CharacterBase
{
protected:
	virtual void DrawBody() const;
	virtual void DrawArm() const;                                // لا ذراع لها: الهوائيان يهتزان بدل التلويح
	virtual ArmPose Arm() const { ArmPose a = {0, 2.12f, 0.05f, 0, 11.0f}; return a; }
};

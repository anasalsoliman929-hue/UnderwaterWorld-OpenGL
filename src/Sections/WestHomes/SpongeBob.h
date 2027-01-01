// SpongeBob.h : شخصية سبونج بوب (جسم اللاعب، وساكن بيت الأناناس)
#pragma once
#include "Characters/CharacterBase.h"

class SpongeBob : public CharacterBase
{
public:
	SpongeBob() : phase(0) {}
	void SetWalkPhase(float p) { phase = p; }                    // الأطراف تتأرجح بجيب هذه الزاوية (0 = واقف)
protected:
	virtual void DrawBody() const;
	virtual void DrawArm() const { OneArm(1); }
	virtual ArmPose Arm() const { ArmPose a = {0.62f, 1.55f, 0, 145.0f, 16.0f}; return a; }
private:
	float phase;
	void OneArm(int s) const;                                    // s = 1 الذراع الملوّحة ، -1 الأخرى
};

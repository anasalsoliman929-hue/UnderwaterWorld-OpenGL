// Diver.h : جسم اللاعب: غواص بشري بمفاصل (ورك ، ركبة ، كاحل ، كتف ، كوع ، خصر ، رقبة)
//   كل قطعة من الجسم Display List واحدة مرسومة حول مفصلها ، والحركة = زوايا المفاصل فقط (Hierarchical Modeling)
//   القدمان عند y = 0 والوجه نحو -z ، والطول 1.85 م
#pragma once
#include "Common.h"
#include "Graphics.h"

// وضعية: زاوية كل مفصل بالدرجات. (0 = وقوف مستقيم)
struct DiverPose
{
	enum Joint { LEAN, TWIST, NOD, LOOK, HIP_L, HIP_R, KNEE_L, KNEE_R, ANKLE_L, ANKLE_R, SHOULDER_L, SHOULDER_R, ELBOW_L, ELBOW_R, SPREAD, COUNT };
	float a[COUNT];
	DiverPose() { for (int i = 0; i < COUNT; i++) a[i] = 0; }
	void Blend(const DiverPose& to, float k) { for (int i = 0; i < COUNT; i++) a[i] += (to.a[i] - a[i]) * k; }     // نقترب من وضعية أخرى

	// الوضعيات (phase = زاوية دورة المشي: دورة كاملة = خطوتان)
	static DiverPose Stand(float time);
	static DiverPose Stride(float phase, float run);             // run: من 0 مشي إلى 1 جري
	static DiverPose Jump(float vy);                             // صعود ثم نزول حسب السرعة الشاقولية
	static DiverPose Land();
	static DiverPose Climb(float t);                             // ركوب المركبة ، t من 0 إلى 1
	static DiverPose Sit(float time);                            // جالس ويداه على ركبتيه
	static DiverPose Steer(float turn);                          // جالس ويداه على المقود (turn من -1 إلى 1)
};

class Diver
{
public:
	Diver() {}
	void Build();                                                // تجهيز القطع مرة واحدة
	void Shutdown();
	void Draw(const DiverPose& p, bool seated, bool head = true) const;     // seated: الأصل عند المقعد بدل القدمين ، head = false من منظور السائق

	static float HipHeight(const DiverPose& p);                  // ارتفاع الحوض بحيث تلمس أخفض قدم الأرض

private:
	DisplayList pelvis, chest, headPart, upperArm, foreArm, thigh, shin, foot;
	void Leg(float side, float hip, float knee, float ankle) const;
	void ArmPart(float side, float shoulder, float elbow, float spread) const;
};

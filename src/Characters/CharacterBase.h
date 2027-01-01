// CharacterBase.h : الصنف الأساسي لكل شخصية: موضعها واتجاهها (محلياً بالنسبة لمبناها) ورسم جسمها وحركاتها الهادئة
//   كل شخصية ترسم جسمها حول نقطة الأصل: القدمان عند y = 0 والوجه نحو -z
//   الحركة: تنفّس (تمدد خفيف) + تمايل + تلويح بالذراع حين يقترب الزائر.
//   الجسم والذراع الملوّحة كل منهما Display List ، والحركة مصفوفات فوقهما فقط (سريعة)
#pragma once
#include "Common.h"
#include "Graphics.h"
#include "Core/HomeUnitBase.h"

class CharacterBase
{
public:
	CharacterBase() : x(0), y(0), z(0), yawDeg(0), time(0), greet(0), greetTimer(0) {}
	virtual ~CharacterBase() {}

	void Place(float px, float py, float pz, float yaw) { x = px; y = py; z = pz; yawDeg = yaw; }
	void Bake();                                                 // يخزّن الجسم والذراع في Display Lists ويفعّل الحركة (لساكن المبنى)
	void Update(float dt, float visitorX, float visitorZ);       // موضع الزائر محلي: يلوّح له إن اقترب
	void Draw() const;                                           // المعتم
	void DrawTransparent() const;                                // ظل التلامس + الأجزاء الشفافة (مثل خوذة ساندي)
	void RegisterCollider(const HomeUnitBase& home, World& world, float radius = 0.45f, float height = 2.2f) const;

protected:
	// مفصل الكتف وزاوية رفع الذراع (بالدرجات) وسعة التلويح
	struct ArmPose { float px, py, pz, raise, swing; };

	virtual void DrawBody() const = 0;                           // كل الجسم ما عدا الذراع الملوّحة
	virtual void DrawArm() const {}                              // الذراع الملوّحة (جهة +x) في وضع الراحة
	virtual ArmPose Arm() const { ArmPose a = {0, 0, 0, 0, 0}; return a; }
	virtual void DrawGlass() const {}
	virtual float Puff(float t) const { return 1.0f; }           // انتفاخ إضافي (مدام نفيخة)
	static void Eye(float cx, float cy, float cz, float rx, float ry, float pr, float pg, float pb);      // عين بيضاء وبؤبؤ ملوّن تنظر نحو -z

private:
	float x, y, z, yawDeg;
	float time, greet, greetTimer;                               // greet: ارتفاع الذراع 0..1
	DisplayList baked, bakedArm;                                 // فارغة = يُرسم الجسم مباشرة كل إطار بلا حركات هادئة (اللاعب)

	void ApplyPose() const;                                      // الموضع + التنفس + التمايل
};

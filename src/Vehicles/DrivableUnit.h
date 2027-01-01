// DrivableUnit.h : أب كل مركبة يقودها اللاعب (السيارة الزرقاء والمركبات المائية الثلاث)
//   F قربها = ركوب ، W/S تسارع ورجوع ، A/D انعطاف ، F = خروج. المقدمة نحو -z محلياً: yawDeg = -heading
//   الابن يحدد: كيف يستقر ارتفاعها (Settle) ، وماذا يحدث عند الخروج (Leave) ، وشكلها
#pragma once
#include "Core/HomeUnitBase.h"
#include "Input.h"
#include "Graphics.h"

class DrivableUnit : public HomeUnitBase
{
public:
	DrivableUnit(float halfWidth, float front, float back, float height, float maxSpeed);
	virtual void RegisterColliders(World& w);

	bool Driven() const { return driven; }
	bool TakeRequest() { bool r = request; request = false; return r; }     // هل ضغط اللاعب F قرب المركبة؟
	void Board();                                                // يبدأ الركوب: يُعطَّل صندوقها لأن اللاعب يحركها
	void Drive(float dt, const Input& in);                       // كل إطار أثناء القيادة
	virtual void Leave(float& px, float& pz, float& heading) = 0;       // الخروج: يدخل بموضع اللاعب قبل الركوب ، ويرجع أين يقف الآن

	virtual bool Park(float px, float pz, float heading) { return false; }     // نقل سريع مع السائق (مفاتيح 1..9) لمن يدعمه

	void Seat(float& sx, float& sy, float& sz) const;            // حوض السائق بالعالم (تستعمله الكاميرا وجسم اللاعب)
	float Heading() const { return -yawDeg; }
	float Speed() const { return speed; }
	float Turn() const { return steer / 28.0f; }                 // دوران المقود من -1 إلى 1

protected:
	float speed, steer;                                          // السرعة (م/ث) وزاوية المقود
	float seatX, seatY, seatZ;                                   // المقعد محلياً (المقود أمامه بـ 0.52 وأعلى منه بـ 0.36)
	bool driven;
	World* world;

	virtual void Settle(float dt) = 0;                           // ارتفاع المركبة: أرض أو سطح ماء
	virtual const char* BoardText() const = 0;                   // نص زر F
	virtual bool InteractLocal(float lx, float lz);
	virtual const char* PromptLocal(float lx, float lz) const { return !driven && Near(lx, lz) ? BoardText() : NULL; }
	void Stop();                                                 // تتوقف ويعود تصادمها في مكانها الجديد
	void MoveBox();
	void StartEngine(const char* loop) ;                         // قناة صوت المحرك (في Build)
	virtual void SoundsLocal(float lx, float lz, float dt);
	void SteeringWheel(float tilt) const;                        // المقود أمام المقعد ، يدور مع الانعطاف

private:
	float hw, front, back, height, maxSpeed;                     // أبعاد صندوق التصادم والسرعة القصوى
	bool request;
	int box, chEngine;
	bool Near(float lx, float lz) const { return fabsf(lx) < hw + 2.2f && lz > -front - 1.5f && lz < back + 1.5f; }
};

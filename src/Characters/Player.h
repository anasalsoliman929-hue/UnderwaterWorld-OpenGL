// Player.h : اللاعب: حركة وقفز وتصادم وخطوات ، وجسمه كائن Diver
//   W/S مشي ، A/D دوران ، Shift جري ، Space قفز. وفي المركبة يجلس ويقود
#pragma once
#include "Common.h"
#include "Input.h"
#include "Collision.h"
#include "Characters/Diver.h"

// مصدر ارتفاع الأرض (يطبّقه Scene): الشخصية تسأله عن الأرض تحتها
class GroundSource
{
public:
	virtual ~GroundSource() {}
	virtual float GroundAt(float x, float z) const = 0;
};

class Player
{
public:
	enum State { IDLE, WALK, RUN, JUMP, LAND, BOARD, SIT, DRIVE };

	Player() : state(IDLE), x(0), y(0), z(6), heading(0), speed(0), vy(0), phase(0), time(0), timer(0), stepped(false), fromX(0), fromY(0), fromZ(0), fromH(0) {}

	void Init() { body.Build(); }
	void Shutdown() { body.Shutdown(); }
	void Update(float dt, const Input& in, const World& world, const GroundSource& ground);     // على الأقدام
	void Animate(float dt);                                      // الجسم فقط (كاميرا حرة: لا مفاتيح للاعب)
	void Draw(bool head = true) const;
	void Teleport(float px, float pz, float headingDeg);

	// ---- المركبة ----
	void StartBoarding();                                        // يبدأ حركة الركوب من مكانه الحالي
	void Ride(float dt, float sx, float sy, float sz, float h, float turn, bool driving);       // كل إطار داخل المركبة: موضع المقعد واتجاهه
	bool Boarding() const { return state == BOARD; }
	bool InVehicle() const { return state == BOARD || state == SIT || state == DRIVE; }

	State GetState() const { return state; }
	float X() const { return x; }
	float Y() const { return y; }                                // عند القدمين (أو المقعد في المركبة)
	float Z() const { return z; }
	float Heading() const { return heading; }                    // بالدرجات (0 = نحو -z)
	bool Stepped() const { return stepped; }                     // صحيح في الإطار الذي تلمس فيه قدم الأرض (لصوت الخطوة)

private:
	State state;
	float x, y, z, heading, speed, vy;                           // vy: السرعة الشاقولية أثناء القفز
	float phase, time, timer;                                    // دورة المشي ، زمن عام ، زمن الحالة الحالية
	bool stepped;
	float fromX, fromY, fromZ, fromH;                            // مكان بداية الركوب
	Diver body;
	DiverPose pose;                                              // الوضعية المعروضة: تقترب بنعومة من وضعية الحالة

	void Go(State s) { state = s; timer = 0; }
	float Run() const;                                           // 0 مشي ، 1 جري (حسب السرعة)
};

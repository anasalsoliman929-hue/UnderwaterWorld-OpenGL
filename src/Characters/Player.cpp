#include "Common.h"
#include "Characters/Player.h"
#include "Core/DrawUtils.h"

static const float WALK_SPEED = 3.0f, RUN_SPEED = 10.0f, BACK_SPEED = 2.0f;      // م/ث
static const float JUMP_SPEED = 5.0f, GRAVITY = 12.0f;                          // ارتفاع القفزة = v²/2g ≈ 1.04 م
static const float LAND_TIME = 0.28f, BOARD_TIME = 1.1f;

float Player::Run() const { return Clamp((fabsf(speed) - WALK_SPEED) / (RUN_SPEED - WALK_SPEED), 0.0f, 1.0f); }

void Player::Update(float dt, const Input& in, const World& world, const GroundSource& ground)
{
	if (InVehicle()) return;
	float turn = (in.key['D'] ? 1.0f : 0.0f) - (in.key['A'] ? 1.0f : 0.0f);
	heading += 120.0f * turn * dt;
	float target = 0;
	if (in.key['W']) target = in.key[KEY_SHIFT] ? RUN_SPEED : WALK_SPEED;
	else if (in.key['S']) target = -BACK_SPEED;
	if (state == LAND) target *= 0.4f;                        // يبطئ لحظة الهبوط
	speed += (target - speed) * Clamp((state == JUMP ? 2.0f : 9.0f) * dt, 0, 1);

	// ---- الحركة الأفقية والتصادم ----
	float ox = x, oz = z, oldG = ground.GroundAt(x, z);
	x += sinf(heading * DEG2RAD) * speed * dt;
	z -= cosf(heading * DEG2RAD) * speed * dt;
	float step = sqrtf((x - ox) * (x - ox) + (z - oz) * (z - oz));
	if (step > 1e-5f && (ground.GroundAt(x, z) - oldG) / step > 1.2f) { x = ox; z = oz; speed = 0; }   // منحدر شديد جداً: لا نصعده
	float cy = ground.GroundAt(x, z) + 0.9f;                  // كرة عند الصدر محسوبة من الأرض: القفز لا يتخطى الحواجز
	world.ResolveSphere(x, cy, z, 0.6f);                      // نأخذ x و z فقط
	x = Clamp(x, -140, 140); z = Clamp(z, -140, 140);         // حدود العالم

	// ---- الحركة الشاقولية: قفز وهبوط ----
	float g = ground.GroundAt(x, z);
	timer += dt;
	if (state == JUMP)
	{
		vy -= GRAVITY * dt; y += vy * dt;
		if (vy < 0 && y <= g) { y = g; Go(LAND); }
	}
	else if (in.pressed[KEY_SPACE]) { vy = JUMP_SPEED; Go(JUMP); }
	else if (y > g + 0.6f) { vy = 0; Go(JUMP); }              // حافة: يسقط
	else y += (g - y) * Clamp(12.0f * dt, 0, 1);              // الصعود التدريجي على المنحدرات

	if (state == LAND && timer > LAND_TIME) Go(IDLE);
	if (state != JUMP && state != LAND) { State s = fabsf(speed) < 0.35f ? IDLE : (Run() > 0.35f ? RUN : WALK); if (s != state) Go(s); }

	// ---- دورة المشي: طولها يتبع السرعة فلا تنزلق القدم ----
	float oldPhase = phase, cycle = 1.55f + 1.65f * Run(), v = (state == IDLE && turn != 0) ? 0.8f : speed;      // دوران في المكان = خطوات صغيرة
	if (state != JUMP) phase += v / cycle * 2.0f * PI * dt;
	stepped = floorf(oldPhase / PI) != floorf(phase / PI) && fabsf(speed) > 0.5f && state != JUMP;
	if (state == LAND && timer == 0) stepped = true;          // صوت ملامسة الأرض

	Animate(dt);
	if (state == IDLE && turn != 0) pose.Blend(DiverPose::Stride(phase, 0), 0.25f);
}

void Player::Animate(float dt)
{
	time += dt;
	DiverPose p;
	float rate = 12.0f;
	switch (state)
	{
	case WALK: case RUN: p = DiverPose::Stride(phase, Run()); rate = 18.0f; break;
	case JUMP:  p = DiverPose::Jump(vy); break;
	case LAND:  p = DiverPose::Land(); p.Blend(DiverPose::Stand(time), Smooth01(timer / LAND_TIME)); rate = 26.0f; break;
	case BOARD: p = DiverPose::Climb(timer / BOARD_TIME); p.Blend(DiverPose::Sit(time), Smooth01((timer / BOARD_TIME - 0.7f) / 0.3f)); rate = 14.0f; break;
	case SIT:   p = DiverPose::Sit(time); rate = 8.0f; break;
	case DRIVE: p = pose; break;                              // تُحسب في Ride
	default:    p = DiverPose::Stand(time); rate = 9.0f; break;
	}
	pose.Blend(p, Clamp(rate * dt, 0.0f, 1.0f));
}

void Player::StartBoarding()
{
	fromX = x; fromY = y; fromZ = z; fromH = heading;
	speed = 0; stepped = false;
	Go(BOARD);
}

void Player::Ride(float dt, float sx, float sy, float sz, float h, float turn, bool driving)
{
	if (state == BOARD)
	{
		timer += dt;
		float t = Smooth01(timer / BOARD_TIME), dh = fmodf(h - fromH + 180.0f + 7200.0f, 360.0f) - 180.0f;      // أقصر دوران نحو اتجاه المركبة
		float standY = fromY + Diver::HipHeight(pose);          // نقطة الأصل تنتقل من القدمين إلى الحوض
		x = fromX + (sx - fromX) * t; z = fromZ + (sz - fromZ) * t;
		y = standY + (sy - standY) * t + 0.45f * sinf(PI * t);  // قوس فوق حافة المركبة
		heading = fromH + dh * t;
		if (timer >= BOARD_TIME) Go(SIT);
		Animate(dt);
		return;
	}
	x = sx; y = sy; z = sz; heading = h;
	timer += dt;                                              // الزمن منذ آخر حركة قيادة
	if (driving) Go(DRIVE);
	else if (state == DRIVE && timer > 1.5f) Go(SIT);         // المركبة واقفة: يريح يديه
	if (state == DRIVE) pose.Blend(DiverPose::Steer(turn), Clamp(10.0f * dt, 0.0f, 1.0f));
	Animate(dt);
}

void Player::Draw(bool head) const
{
	glPushMatrix();
	glTranslatef(x, y, z); glRotatef(-heading, 0, 1, 0);
	body.Draw(pose, InVehicle(), head);
	glPopMatrix();
}

void Player::Teleport(float px, float pz, float headingDeg)
{
	x = px; z = pz; heading = headingDeg; speed = 0; vy = 0;
	Go(IDLE);
}

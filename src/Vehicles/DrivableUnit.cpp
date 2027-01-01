#include "Common.h"
#include "Vehicles/DrivableUnit.h"
#include "Core/DrawUtils.h"
#include "Sound.h"

DrivableUnit::DrivableUnit(float halfWidth, float f, float b, float h, float top)
	: speed(0), steer(0), seatX(0), seatY(0.7f), seatZ(0), driven(false), world(NULL), hw(halfWidth), front(f), back(b), height(h), maxSpeed(top), request(false), box(-1), chEngine(-1) {}

void DrivableUnit::RegisterColliders(World& w) { world = &w; box = Wall(w, -hw, -0.6f, -front, hw, height, back); }
void DrivableUnit::MoveBox() { if (world) world->SetBox(box, ToWorldBox(-hw, -0.6f, -front, hw, height, back)); }

bool DrivableUnit::InteractLocal(float lx, float lz)
{
	if (driven || !Near(lx, lz)) return false;
	request = true;
	return true;
}

void DrivableUnit::Board()
{
	driven = true; request = false; speed = 0;
	world->SetBoxEnabled(box, false);
	Sound::PlayEffect("fx_machine_on.wav", 0.8f);
}

void DrivableUnit::Stop()
{
	driven = false; request = false; speed = 0; steer = 0;
	MoveBox();
	world->SetBoxEnabled(box, true);
	Sound::PlayEffect("fx_machine_off.wav", 0.8f);
}

void DrivableUnit::Seat(float& sx, float& sy, float& sz) const
{
	float c = cosf(yawDeg * DEG2RAD), n = sinf(yawDeg * DEG2RAD);
	sx = x + seatX * c + seatZ * n; sy = y + seatY; sz = z + seatZ * c - seatX * n;
}

// الفيزياء: تسارع واحتكاك وانعطاف يتناسب مع السرعة ، ثم ثلاث كرات تصادم (الوسط والمقدمة والمؤخرة)
void DrivableUnit::Drive(float dt, const Input& in)
{
	if (in.key['W']) speed += 7.0f * dt;
	else if (in.key['S']) speed -= 7.0f * dt;
	else speed -= speed * 1.4f * dt;
	speed = Clamp(speed, -0.4f * maxSpeed, maxSpeed);

	float turn = (in.key['D'] ? 1.0f : 0.0f) - (in.key['A'] ? 1.0f : 0.0f);
	steer += (28.0f * turn - steer) * Clamp(8.0f * dt, 0.0f, 1.0f);
	float heading = -yawDeg + 75.0f * turn * Clamp(speed / 3.0f, -1.0f, 1.0f) * dt;
	float nx = x + sinf(heading * DEG2RAD) * speed * dt, nz = z - cosf(heading * DEG2RAD) * speed * dt;

	const float r = hw, y1 = y + 1.0f;                               // كرة بنصف عرض المركبة
	bool hit = false;
	for (int s = -1; s <= 1; s++)                                    // المؤخرة والوسط والمقدمة
	{
		float reach = s < 0 ? r - back : (s > 0 ? front - r : 0.0f);
		float px = nx + sinf(heading * DEG2RAD) * reach, pz = nz - cosf(heading * DEG2RAD) * reach, qx = px, qz = pz;
		float py = MaxF(y1, world->GroundHeight(px, pz) + r);
		world->ResolveSphere(px, py, pz, r);
		if (fabsf(px - qx) + fabsf(pz - qz) > 1e-4f) { nx += px - qx; nz += pz - qz; hit = true; }
	}
	if (hit) speed *= 1.0f - Clamp(6.0f * dt, 0.0f, 0.6f);           // اصطدام: تباطؤ
	MoveTo(Clamp(nx, -140, 140), y, Clamp(nz, -140, 140), -heading);
	Settle(dt);
	MoveBox();
}

void DrivableUnit::SteeringWheel(float tilt) const
{
	glPushMatrix();
	glTranslatef(seatX, seatY + 0.36f, seatZ - 0.54f); glRotatef(tilt, 1, 0, 0); glRotatef(-steer * 3.0f, 0, 0, 1);
	Torus(0.19f, 0.020f, 20, 6, 0.12f, 0.10f, 0.10f, 0.12f, 0.10f, 0.10f);
	Box(0, 0, 0, 0.36f, 0.035f, 0.02f, 0.75f, 0.75f, 0.78f); Box(0, -0.09f, 0, 0.035f, 0.18f, 0.02f, 0.75f, 0.75f, 0.78f);
	glPopMatrix();
}

void DrivableUnit::StartEngine(const char* loop) { chEngine = Sound::StartLoop(loop, 0.0f); }
void DrivableUnit::SoundsLocal(float lx, float lz, float dt)                      // أعلى مع السرعة ويخفت مع البعد
{
	float d = Dist(lx, lz, 0, 0), k = driven ? 0.35f + 0.65f * Clamp(fabsf(speed) / 6.0f, 0.0f, 1.0f) : 0.0f;
	Sound::SetLoopVolume(chEngine, 0.45f * k * Clamp(1.0f - (d - 3.0f) / 22.0f, 0.0f, 1.0f));
}

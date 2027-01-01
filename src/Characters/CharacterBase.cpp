#include "Common.h"
#include "Characters/CharacterBase.h"
#include "Core/DrawUtils.h"

void CharacterBase::Bake()
{
	baked.Begin();    DrawBody(); baked.End();
	bakedArm.Begin(); DrawArm();  bakedArm.End();
	time = 10.0f * Rand01((int)(x * 31 + z * 57));               // حتى لا تتحرك الشخصيات معاً بالإيقاع نفسه
}

void CharacterBase::Update(float dt, float visitorX, float visitorZ)
{
	time += dt;
	float dx = visitorX - x, dz = visitorZ - z;
	bool nearby = dx * dx + dz * dz < 5.5f * 5.5f;
	greetTimer = nearby ? greetTimer + dt : 0.0f;
	bool wave = nearby && fmodf(greetTimer, 7.0f) < 3.2f;        // يلوّح 3 ثوانٍ ثم يستريح
	float step = 2.5f * dt, d = (wave ? 1.0f : 0.0f) - greet;
	greet += Clamp(d, -step, step);
}

void CharacterBase::ApplyPose() const
{
	glTranslatef(x, y, z);
	glRotatef(yawDeg, 0, 1, 0);
	if (!baked.Valid()) return;
	float breath = sinf(time * 1.7f), k = Puff(time);
	glRotatef(1.8f * sinf(time * 0.8f), 0, 0, 1);                // تمايل حول القدمين
	glRotatef(4.0f * sinf(time * 0.37f), 0, 1, 0);
	glScalef(k * (1.0f - 0.005f * breath), (0.6f + 0.4f * k) * (1.0f + 0.014f * breath), k * (1.0f + 0.010f * breath));
}

void CharacterBase::Draw() const
{
	glPushMatrix();
	ApplyPose();
	Matte();
	if (!baked.Valid()) { DrawBody(); DrawArm(); }
	else
	{
		baked.Call();
		ArmPose a = Arm();
		float g = Smooth01(greet);
		glTranslatef(a.px, a.py, a.pz);                           // الذراع تدور حول الكتف
		glRotatef(g * (a.raise + a.swing * sinf(time * 7.0f)), 0, 0, 1);
		glTranslatef(-a.px, -a.py, -a.pz);
		bakedArm.Call();
	}
	glPopMatrix();
}

void CharacterBase::DrawTransparent() const
{
	SoftDisc(x, y + 0.08f, z, 0.35f, 0.95f, 0.45f);
	glPushMatrix();
	ApplyPose();
	DrawGlass();
	glPopMatrix();
}

void CharacterBase::RegisterCollider(const HomeUnitBase& home, World& world, float radius, float height) const
{
	home.Wall(world, x - radius, y, z - radius, x + radius, y + height, z + radius);
}

void CharacterBase::Eye(float cx, float cy, float cz, float rx, float ry, float pr, float pg, float pb)
{
	Ellipsoid(cx, cy, cz, rx, ry, rx * 0.7f, 0.98f, 0.98f, 0.95f);
	Ellipsoid(cx, cy, cz - rx * 0.52f, rx * 0.5f, ry * 0.45f, rx * 0.3f, pr, pg, pb);
	Ellipsoid(cx, cy, cz - rx * 0.72f, rx * 0.25f, ry * 0.22f, rx * 0.15f, 0.03f, 0.03f, 0.05f);
}

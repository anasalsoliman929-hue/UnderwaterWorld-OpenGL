#include "Common.h"
#include "Core/HomeUnitBase.h"
#include "Core/DrawUtils.h"

void HomeUnitBase::Init(float px, float py, float pz, float yaw)
{
	MoveTo(px, py, pz, yaw);
	Build();
}
void HomeUnitBase::MoveTo(float px, float py, float pz, float yaw)
{
	x = px; y = py; z = pz; yawDeg = yaw;
	cosYaw = cosf(yaw * DEG2RAD); sinYaw = sinf(yaw * DEG2RAD);
}

void HomeUnitBase::Render() const            { glPushMatrix(); glTranslatef(x, y, z); glRotatef(yawDeg, 0, 1, 0); DrawOpaque(); glPopMatrix(); }
void HomeUnitBase::RenderTransparent() const { glPushMatrix(); glTranslatef(x, y, z); glRotatef(yawDeg, 0, 1, 0); DrawTransparent(); glPopMatrix(); }

// ---------------- استعلامات: عالمي -> محلي ----------------
bool HomeUnitBase::Interact(float wx, float wz)            { float lx, lz; ToLocal(wx, wz, lx, lz); return InteractLocal(lx, lz); }
const char* HomeUnitBase::Prompt(float wx, float wz) const { float lx, lz; ToLocal(wx, wz, lx, lz); return PromptLocal(lx, lz); }
bool HomeUnitBase::PressKey(char key, float wx, float wz)  { float lx, lz; ToLocal(wx, wz, lx, lz); return PressKeyLocal(key, lx, lz); }
const char* HomeUnitBase::KeyPrompt(char key, float wx, float wz) const { float lx, lz; ToLocal(wx, wz, lx, lz); return KeyPromptLocal(key, lx, lz); }
const char* HomeUnitBase::ZoneAt(float wx, float wz) const { float lx, lz; ToLocal(wx, wz, lx, lz); return ZoneLocal(lx, lz); }
bool HomeUnitBase::Contains(float wx, float wz) const      { float lx, lz; ToLocal(wx, wz, lx, lz); return ContainsLocal(lx, lz); }
bool HomeUnitBase::OnWood(float wx, float wz) const        { float lx, lz; ToLocal(wx, wz, lx, lz); return WoodLocal(lx, lz); }
void HomeUnitBase::UpdateSounds(float wx, float wz, float dt) { float lx, lz; ToLocal(wx, wz, lx, lz); SoundsLocal(lx, lz, dt); }
float HomeUnitBase::FloorAt(float wx, float wz) const
{
	float lx, lz; ToLocal(wx, wz, lx, lz);
	float f = FloorLocal(lx, lz);
	return f <= -1000.0f ? f : y + f;
}

// ---------------- التصادم: محلي -> عالمي ----------------
AABB HomeUnitBase::ToWorldBox(float x0, float y0, float z0, float x1, float y1, float z1) const
{
	const float cx[4] = {x0, x1, x0, x1}, cz[4] = {z0, z0, z1, z1};
	AABB b(0, y + y0, 0, 0, y + y1, 0);
	for (int k = 0; k < 4; k++)                                    // الصندوق المحيط بالزوايا الأربع بعد الدوران
	{
		float wx, wz; ToWorld(cx[k], cz[k], wx, wz);
		if (k == 0) { b.minx = b.maxx = wx; b.minz = b.maxz = wz; }
		b.minx = MinF(b.minx, wx); b.maxx = MaxF(b.maxx, wx); b.minz = MinF(b.minz, wz); b.maxz = MaxF(b.maxz, wz);
	}
	return b;
}
int HomeUnitBase::Wall(World& w, float x0, float y0, float z0, float x1, float y1, float z1) const { return w.AddBox(ToWorldBox(x0, y0, z0, x1, y1, z1)); }

void HomeUnitBase::RoundWall(World& w, float cx, float cz, float R, float y0, float y1, int* ids) const
{
	const float hx[3] = {0.93f, 0.38f, 0.70f}, hz[3] = {0.38f, 0.93f, 0.70f};      // 3 صناديق متراكبة تشبه مثمناً
	for (int i = 0; i < 3; i++)
	{
		int id = Wall(w, cx - R * hx[i], y0, cz - R * hz[i], cx + R * hx[i], y1, cz + R * hz[i]);
		if (ids) ids[i] = id;
	}
}

void HomeUnitBase::RingWall(World& w, float rIn, float rOut, int n, float y0, float y1) const
{
	for (int k = 2; k < n - 1; k++)                                // نترك 3 قطع أمام الباب (k = -1, 0, 1)
	{
		float a0 = 2 * PI * (k - 0.5f) / n, a1 = 2 * PI * (k + 0.5f) / n;
		float xs[4] = {rIn * sinf(a0), rIn * sinf(a1), rOut * sinf(a0), rOut * sinf(a1)};
		float zs[4] = {rIn * cosf(a0), rIn * cosf(a1), rOut * cosf(a0), rOut * cosf(a1)};
		float x0 = xs[0], x1 = xs[0], z0 = zs[0], z1 = zs[0];
		for (int i = 1; i < 4; i++) { x0 = MinF(x0, xs[i]); x1 = MaxF(x1, xs[i]); z0 = MinF(z0, zs[i]); z1 = MaxF(z1, zs[i]); }
		Wall(w, x0, y0, z0, x1, y1, z1);
	}
}

// ---------------- الأضواء ----------------
void HomeUnitBase::PlaceLight(Light& l, float lx, float ly, float lz) const
{
	float wx, wz; ToWorld(lx, lz, wx, wz);
	l.SetPoint(wx, y + ly, wz);
}
void HomeUnitBase::PlaceSpot(Light& l, float lx, float ly, float lz, float dx, float dy, float dz, float cutoff, float exponent) const
{
	float wx, wz; ToWorld(lx, lz, wx, wz);
	l.SetSpot(wx, y + ly, wz, dx * cosYaw + dz * sinYaw, dy, dz * cosYaw - dx * sinYaw, cutoff, exponent);
}

#include "Common.h"
#include "Camera.h"

Camera::Camera()
	: moveSpeed(8.0f), radius(0.5f), mode(CAM_THIRD), x(0), y(3), z(20), lx(0), ly(3), lz(19), yaw(0), pitch(0),
	  tx(0), ty(2), tz(0), dist(20), oyaw(30), opitch(20), fx(0), fy(1.6f), fz(6), fheading(0), fdist(6), headYaw(0), headPitch(0), tYaw(0), tPitch(18), camDist(6)
{
}

const char* Camera::ModeName() const
{
	switch (mode)
	{
	case CAM_ROAM:   return "Roam Free";
	case CAM_ORBIT:  return "Orbit";
	case CAM_DRIVER: return "Driver's Seat";
	case CAM_FIRST:  return "First Person";
	default:         return "Third Person";
	}
}

void Camera::Direction(float yawDeg, float pitchDeg, float& dx, float& dy, float& dz)
{
	float cy = cosf(pitchDeg * DEG2RAD);
	dx = sinf(yawDeg * DEG2RAD) * cy;
	dy = sinf(pitchDeg * DEG2RAD);
	dz = -cosf(yawDeg * DEG2RAD) * cy;
}

void Camera::SetFollow(float ex, float ey, float ez, float heading, float distance) { fx = ex; fy = ey; fz = ez; fheading = heading; fdist = distance; }

void Camera::NextMode(bool driving)
{
	if (driving) { SetMode(mode == CAM_DRIVER ? CAM_THIRD : CAM_DRIVER); return; }      // أثناء القيادة: الأول والثالث فقط
	switch (mode)
	{
	case CAM_THIRD: SetMode(CAM_FIRST); break;
	case CAM_FIRST: SetMode(CAM_ROAM); break;
	case CAM_ROAM:  SetMode(CAM_ORBIT); break;
	default:        SetMode(CAM_THIRD); break;
	}
}

void Camera::SetMode(CameraMode m)
{
	if (m == mode) return;
	mode = m;
	if (mode == CAM_ROAM)                                            // نبدأ من المكان والاتجاه الحاليين
	{
		float vx = lx - x, vy = ly - y, vz = lz - z, len = sqrtf(vx * vx + vy * vy + vz * vz);
		if (len > 0.001f) { yaw = atan2f(vx, -vz) * RAD2DEG; pitch = asinf(Clamp(vy / len, -1, 1)) * RAD2DEG; }
	}
	if (mode == CAM_ORBIT)
	{
		float vx = x - tx, vy = y - ty, vz = z - tz;
		dist = sqrtf(vx * vx + vy * vy + vz * vz);
		opitch = asinf(Clamp(vy / (dist > 0.01f ? dist : 0.01f), -1, 1)) * RAD2DEG;
		oyaw = atan2f(vx, vz) * RAD2DEG;
		if (dist < 5) dist = 5;
	}
	if (mode == CAM_FIRST || mode == CAM_DRIVER) headYaw = headPitch = 0;
}

void Camera::Update(float dt, const Input& in, const World& world)
{
	if (mode == CAM_ROAM) UpdateRoam(dt, in, world);
	else if (mode == CAM_ORBIT) UpdateOrbit(dt, in);
	else if (mode == CAM_THIRD) UpdateThird(dt, in, world);
	else UpdateEyes(dt, in);
}

void Camera::UpdateRoam(float dt, const Input& in, const World& world)
{
	if (in.lbtn || in.rbtn) { yaw += in.dx * 0.15f; pitch = Clamp(pitch - in.dy * 0.15f, -89, 89); }
	float dx, dy, dz;
	Direction(yaw, pitch, dx, dy, dz);
	float rx = cosf(yaw * DEG2RAD), rz = sinf(yaw * DEG2RAD);          // اتجاه اليمين
	float sp = moveSpeed * (in.key[KEY_SHIFT] ? 3.0f : 1.0f) * dt;
	if (in.key['W']) { x += dx * sp; y += dy * sp; z += dz * sp; }
	if (in.key['S']) { x -= dx * sp; y -= dy * sp; z -= dz * sp; }
	if (in.key['D']) { x += rx * sp; z += rz * sp; }
	if (in.key['A']) { x -= rx * sp; z -= rz * sp; }
	if (in.key['E'] || in.key[KEY_SPACE]) y += sp;
	if (in.key['Q']) y -= sp;
	world.ResolveSphere(x, y, z, radius);
	lx = x + dx; ly = y + dy; lz = z + dz;
}

void Camera::UpdateOrbit(float dt, const Input& in)
{
	if (in.lbtn) { oyaw -= in.dx * 0.3f; opitch = Clamp(opitch + in.dy * 0.3f, -85, 85); }
	dist -= in.wheel * 1.5f;
	if (in.key['W']) dist -= 10 * dt;
	if (in.key['S']) dist += 10 * dt;
	dist = Clamp(dist, 2, 200);
	float c = cosf(opitch * DEG2RAD);
	x = tx + dist * sinf(oyaw * DEG2RAD) * c;
	y = ty + dist * sinf(opitch * DEG2RAD);
	z = tz + dist * cosf(oyaw * DEG2RAD) * c;
	lx = tx; ly = ty; lz = tz;
}

void Camera::UpdateThird(float dt, const Input& in, const World& world)
{
	if (in.lbtn || in.rbtn) { tYaw -= in.dx * 0.3f; tPitch += in.dy * 0.2f; }
	else tYaw -= tYaw * 3.0f * dt;                                // ترجع الكاميرا خلف الشخصية
	tPitch = Clamp(tPitch, 5, 70);
	camDist += (fdist - camDist) * Clamp(3.0f * dt, 0, 1);        // تبتعد بنعومة عند الركوب
	float h = (fheading + tYaw) * DEG2RAD, p = tPitch * DEG2RAD;
	float ux = -sinf(h) * cosf(p), uy = sinf(p), uz = cosf(h) * cosf(p);   // من الرأس إلى الكاميرا
	float d = camDist;
	for (float t = 0.5f; t <= camDist; t += 0.25f)                // نقرّب الكاميرا إذا اعترض جدار
		if (world.Hits(fx + ux * t, fy + uy * t, fz + uz * t, 0.3f)) { d = t - 0.25f; break; }
	if (d < 0.4f) d = 0.4f;                                       // حتى 0.4 فقط (لا نُدخلها في جدار)
	x = fx + ux * d; y = fy + uy * d; z = fz + uz * d;
	lx = fx; ly = fy; lz = fz;
}

void Camera::UpdateEyes(float dt, const Input& in)               // FIRST و DRIVER
{
	if (in.lbtn || in.rbtn) { headYaw += in.dx * 0.2f; headPitch -= in.dy * 0.2f; }
	else { float k = Clamp(4.0f * dt, 0, 1); headYaw -= headYaw * k; headPitch -= headPitch * k; }      // يعود الرأس للأمام
	headYaw = Clamp(headYaw, -100, 100); headPitch = Clamp(headPitch, -60, 60);
	x = fx; y = fy; z = fz;
	float dx, dy, dz;
	Direction(fheading + headYaw, headPitch - (mode == CAM_DRIVER ? 12.0f : 0.0f), dx, dy, dz);      // السائق ينظر قليلاً نحو المقود
	lx = x + dx; ly = y + dy; lz = z + dz;
}

void Camera::Apply()
{
	gluLookAt(x, y, z, lx, ly, lz, 0, 1, 0);
}

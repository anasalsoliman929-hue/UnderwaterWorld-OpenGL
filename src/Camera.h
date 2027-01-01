// Camera.h : أنماط الكاميرا (Tab للتبديل)
//   على الأقدام: THIRD خلف الشخصية ، FIRST بعيني اللاعب ، ROAM تجوّل حر ، ORBIT دوران حول اللاعب
//   أثناء القيادة: THIRD خلف المركبة ، و DRIVER من مقعد السائق ، فقط
//   سحب الماوس = نظر. والحركة نفسها (مشي وقيادة) في Player و DrivableUnit ، والكاميرا تتبعها
#pragma once
#include "Common.h"
#include "Input.h"
#include "Collision.h"

enum CameraMode { CAM_ROAM, CAM_ORBIT, CAM_DRIVER, CAM_THIRD, CAM_FIRST };

class Camera
{
public:
	Camera();
	void Update(float dt, const Input& in, const World& world);
	void Apply();                       // gluLookAt (استدعِها بعد glLoadIdentity)

	void SetMode(CameraMode m);
	void NextMode(bool driving);
	CameraMode Mode() const { return mode; }
	const char* ModeName() const;

	void GetPosition(float& px, float& py, float& pz) const { px = x; py = y; pz = z; }
	void SetFollow(float ex, float ey, float ez, float heading, float distance);      // العينان واتجاههما ، وبعد الكاميرا في THIRD
	void SetOrbitTarget(float px, float py, float pz) { tx = px; ty = py; tz = pz; }

	float moveSpeed;                    // سرعة التجوّل
	float radius;                       // نصف قطر تصادم الكاميرا

private:
	CameraMode mode;
	float x, y, z;                      // موضع العين
	float lx, ly, lz;                   // نقطة النظر المحسوبة
	float yaw, pitch;                   // ROAM: اتجاه النظر
	float tx, ty, tz, dist, oyaw, opitch;   // ORBIT
	float fx, fy, fz, fheading, fdist;  // THIRD و FIRST و DRIVER: عينا اللاعب واتجاهه
	float headYaw, headPitch;           // FIRST و DRIVER: التفات الرأس
	float tYaw, tPitch, camDist;        // THIRD: دوران الكاميرا حول اللاعب وبعدها الحالي
	static void Direction(float yawDeg, float pitchDeg, float& dx, float& dy, float& dz);
	void UpdateRoam(float dt, const Input& in, const World& world);
	void UpdateOrbit(float dt, const Input& in);
	void UpdateThird(float dt, const Input& in, const World& world);
	void UpdateEyes(float dt, const Input& in);
};

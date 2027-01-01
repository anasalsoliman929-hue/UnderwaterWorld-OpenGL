// Resident.h : سكان القرية: صنف أب Resident وثلاثة أبناء بتصاميم أصلية: سمكة ، حصان بحر ، حلزون
//   كل ساكن يُنشأ بإحداثياته (x, z, yaw) ولونه في دالة تسجيل قسمه ، ويلتفت نحو اللاعب إذا اقترب
//   الجسم الثابت Display List ، والأجزاء المتحركة (الذيل والزعانف والعينان) تُرسم فوقه بزوايا تتغير مع الزمن
#pragma once
#include "Common.h"
#include "Collision.h"
#include "Graphics.h"

class Resident
{
public:
	Resident(float px, float pz, float yaw, float cr, float cg, float cb) : x(px), y(0), z(pz), r(cr), g(cg), b(cb), time(px * 1.3f + pz), homeYaw(yaw), yawDeg(yaw) {}
	virtual ~Resident() {}

	void Init(World& world, float ground);                       // يبني الجسم ويسجّل تصادمه
	void Update(float dt, float visitorX, float visitorZ);
	void Render() const;
	void RenderShadow() const;                                   // في المرحلة الشفافة
	float X() const { return x; }
	float Z() const { return z; }

protected:
	float x, y, z;
	float r, g, b;                                               // لون الجسم
	float time;

	virtual void DrawBody() const = 0;                           // الثابت: القاعدة عند y = 0 والوجه نحو -z
	virtual void DrawMoving() const = 0;                         // المتحرك
	virtual float Hover() const { return 0; }                    // ارتفاعه عن الأرض (يسبح)
	virtual float Radius() const { return 0.5f; }
	static void EyeBall(float cx, float cy, float cz, float rad);        // عين تنظر نحو -z

private:
	float homeYaw, yawDeg;
	DisplayList body;
	Resident(const Resident&);
	Resident& operator=(const Resident&);
};

class FishResident : public Resident                             // سمكة بقبعة قش وسترة
{
public:
	FishResident(float px, float pz, float yaw, float cr, float cg, float cb) : Resident(px, pz, yaw, cr, cg, cb) {}
protected:
	virtual void DrawBody() const;
	virtual void DrawMoving() const;
	virtual float Hover() const { return 0.42f + 0.07f * sinf(time * 1.7f); }
};

class SeahorseResident : public Resident                         // حصان بحر بتاج شوكي ووشاح وذيل ملتف
{
public:
	SeahorseResident(float px, float pz, float yaw, float cr, float cg, float cb) : Resident(px, pz, yaw, cr, cg, cb) {}
protected:
	virtual void DrawBody() const;
	virtual void DrawMoving() const;
	virtual float Hover() const { return 0.25f + 0.10f * sinf(time * 1.3f); }
};

class SnailResident : public Resident                            // حلزون بصدفة حلزونية ملونة ونظارة
{
public:
	SnailResident(float px, float pz, float yaw, float cr, float cg, float cb) : Resident(px, pz, yaw, cr, cg, cb) {}
protected:
	virtual void DrawBody() const;
	virtual void DrawMoving() const;
	virtual float Radius() const { return 0.65f; }
};

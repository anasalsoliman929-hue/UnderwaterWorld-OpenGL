// WaterCraftUnit.h : المركبات المائية: أب WaterCraftUnit وثلاثة أبناء (غواصة ، قاطرة ، طوف)
//   تطفو على سطح البحيرة ولا تغوص. لكل منها مرسى = موضعها في Harbor.cpp
//   عند الخروج تعود المركبة إلى مرساها ، ويعود اللاعب إلى المكان الذي ركب منه
#pragma once
#include "Vehicles/DrivableUnit.h"

class WaterCraftUnit : public DrivableUnit
{
public:
	WaterCraftUnit(float halfWidth, float front, float back, float maxSpeed);
	virtual void Update(float dt);
	virtual void Leave(float& px, float& pz, float& heading);    // المركبة إلى المرسى ، ومكان اللاعب يبقى كما كان
	virtual float Extent() const { return 7.0f; }

protected:
	DisplayList hull;                                            // الجسم الثابت
	float time, prop;                                            // زمن الطفو وزاوية المروحة

	virtual void Build();
	virtual void BuildHull() = 0;                                // يملأ hull
	virtual void DrawMoving() const = 0;                         // المروحة والعلم والمقود
	virtual void DrawGlass() const {}
	virtual void Settle(float dt);                               // يطفو على مستوى الماء
	virtual void DrawOpaque() const;
	virtual void DrawTransparent() const;                        // الزجاج + أثر الماء خلف المركبة
	void Propeller(float y, float z, float r) const;

private:
	float homeX, homeZ, homeYaw, wake;                           // المرسى ، وشدة أثر الماء
};

class SubmarineUnit : public WaterCraftUnit
{
public:
	SubmarineUnit() : WaterCraftUnit(1.15f, 3.1f, 3.2f, 8.0f) {}
protected:
	virtual void BuildHull();
	virtual void DrawMoving() const;
	virtual void DrawGlass() const;
	virtual const char* BoardText() const { return "drive the submarine"; }
};

class TugboatUnit : public WaterCraftUnit
{
public:
	TugboatUnit() : WaterCraftUnit(1.15f, 2.9f, 2.4f, 7.0f) {}
protected:
	virtual void BuildHull();
	virtual void DrawMoving() const;
	virtual void DrawGlass() const;
	virtual const char* BoardText() const { return "drive the tugboat"; }
};

class RaftUnit : public WaterCraftUnit
{
public:
	RaftUnit() : WaterCraftUnit(1.05f, 1.9f, 1.9f, 5.0f) {}
protected:
	virtual void BuildHull();
	virtual void DrawMoving() const;
	virtual const char* BoardText() const { return "drive the raft"; }
};

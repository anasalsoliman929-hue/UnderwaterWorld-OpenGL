// Light.h : أنواع الإضاءة: اتجاهية (Directional) ، نقطية (Point) ، بقعية (Spot)  - حتى 8 أضواء
//   Light l; l.SetPoint(0, x,y,z); l.SetColor(r,g,b); l.enabled = true;
// استدعِ Apply(id) بعد وضع الكاميرا (gluLookAt) حتى تثبت مواضع الأضواء في العالم
#pragma once
#include "Common.h"

class Light
{
public:
	enum Type { DIRECTIONAL, POINT, SPOT };
	Type  type;
	bool  enabled;
	float pos[3], dir[3];
	float ambient[3], diffuse[3], specular[3];
	float cutoff, exponent;                 // للـ Spot
	float attConst, attLinear, attQuad;     // التخافت مع المسافة

	Light();
	void SetDirectional(float dx, float dy, float dz) { type = DIRECTIONAL; dir[0] = dx; dir[1] = dy; dir[2] = dz; }
	void SetPoint(float x, float y, float z) { type = POINT; pos[0] = x; pos[1] = y; pos[2] = z; }
	void SetSpot(float x, float y, float z, float dx, float dy, float dz, float cutoffDeg, float exp = 20.0f)
	{ type = SPOT; pos[0] = x; pos[1] = y; pos[2] = z; dir[0] = dx; dir[1] = dy; dir[2] = dz; cutoff = cutoffDeg; exponent = exp; }
	void SetColor(float r, float g, float b) { diffuse[0] = specular[0] = r; diffuse[1] = specular[1] = g; diffuse[2] = specular[2] = b; }
	void Apply(int id) const;               // id من 0 إلى 7
};

// Reflector.h : سطح مستوٍ يعكس المشهد فعلياً باستخدام Stencil Buffer. أبناؤه: المرآة (Mirror) وسطح البحيرة (Lake)
//   الخطوات:  Begin() : 1) نكتب 1 في الـ Stencil حيث يظهر السطح  2) نمسح العمق داخله  3) نضرب بمصفوفة الانعكاس حول المستوى
//                       ونقصّ بـ Clip Plane كل ما هو خلف السطح
//             ثم يُرسم المشهد مرة ثانية (يظهر داخل السطح فقط)
//             End()   : نعيد المصفوفة ، ونكتب عمق السطح ، ونصفّر الـ Stencil
#pragma once
#include "Common.h"

class Reflector
{
public:
	Reflector() : px(0), py(0), pz(0), nx(0), ny(1), nz(0) {}
	virtual ~Reflector() {}

	float Side(float x, float y, float z) const { return (x - px) * nx + (y - py) * ny + (z - pz) * nz; }      // البعد عن المستوى (+ أمامه)
	void Reflect(float& x, float& y, float& z) const { float d = 2.0f * Side(x, y, z); x -= d * nx; y -= d * ny; z -= d * nz; }
	void Begin() const;
	void End() const;

protected:
	void SetPlane(float x, float y, float z, float a, float b, float c) { px = x; py = y; pz = z; nx = a; ny = b; nz = c; }      // نقطة و Normal طوله 1
	virtual void DrawShape() const = 0;                          // شكل السطح (مضلعات في المستوى)

private:
	float px, py, pz, nx, ny, nz;
};

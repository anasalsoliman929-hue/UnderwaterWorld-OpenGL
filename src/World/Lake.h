// Lake.h : بحيرة الميناء المغلقة: شكلها وعمقها وضفافها الصخرية وسطحها العاكس
//   Edge(x, z): 0 في المركز ، 1 على خط الشاطئ. منها يُحسب قاع الحوض (Terrain) والضفة والتصادم وسطح الماء
#pragma once
#include "Common.h"
#include "Collision.h"
#include "Graphics.h"
#include "World/Reflector.h"

class Lake : public Reflector
{
public:
	static const float CX, CZ, LEVEL;                            // مركز البحيرة وارتفاع سطح الماء
	static const float PIER_HW;                                  // نصف عرض فتحة الرصيف في الضفة الشمالية

	Lake() : gateOpen(false), time(0) {}
	void OpenGate() { gateOpen = true; }                         // قبل Init: قسم الميناء يفتح المدخل الشمالي لرصيفه. من دونه يبقى مغلقاً بحاجز
	void Init(World& world);
	void Shutdown() { bank.Delete(); gate.Delete(); surface.Delete(); ring.Delete(); }
	void Update(float dt) { time += dt; }
	void RenderBank() const;                                     // المعتم
	void RenderWater(GLuint ripples) const;                      // الشفاف: لون الماء وتموجات فوق الانعكاس

	static float Edge(float x, float z);
	static float Bed(float x, float z);                          // ارتفاع القاع (0 خارج البحيرة)
	static void Shore(float angle, float q, float& x, float& z); // نقطة باتجاه angle عند Edge = q

protected:
	virtual void DrawShape() const { surface.Call(); }           // قناع الانعكاس = سطح الماء

private:
	DisplayList bank, gate, surface, ring;
	bool gateOpen;
	float time;
	static float Wobble(float angle) { return 1.0f + 0.04f * sinf(3.0f * angle + 0.6f) + 0.03f * sinf(5.0f * angle + 1.9f); }
	void BuildBank(World& world);
	void BuildGate(World& world);                                // حاجز خشبي بحبلين في المدخل
};

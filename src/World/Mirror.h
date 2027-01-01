// Mirror.h : مرآة حائط مستطيلة بإطار. الانعكاس من الصنف الأب Reflector (المشهد يُرسم مرة ثانية من خلفها)
#pragma once
#include "World/Reflector.h"
#include "Graphics.h"

class Mirror : public Reflector
{
public:
	Mirror() : cx(0), cy(0), cz(0), yaw(0), w(1), h(1) {}
	void Init(float x, float y, float z, float yawDeg, float width, float height);      // مركزها ، ووجهها نحو +z بعد الدوران
	void Shutdown() { frame.Delete(); glass.Delete(); }
	bool SeenFrom(float x, float y, float z) const;              // الكاميرا أمامها وقريبة؟ (وإلا لا داعي لرسم المشهد مرتين)
	void RenderFrame() const { frame.Call(); }
	void RenderTint() const;                                     // لمسة زرقاء خفيفة ولمعة فوق الانعكاس

protected:
	virtual void DrawShape() const { glass.Call(); }

private:
	float cx, cy, cz, yaw, w, h;
	DisplayList frame, glass;
};

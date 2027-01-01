// Skybox.h : قبة السماء المائية وأشعة الضوء
#pragma once
#include "Common.h"
#include "Graphics.h"

// ============================================================
//  السماء: قبة متدرجة تتبع الكاميرا + أشعة ضوء
// ============================================================
class Skybox
{
public:
	Skybox() : time(0) {}
	void Update(float dt) { time += dt; }
	void Shutdown() { dome.Delete(); }

	void Init();

	// bright: 1 = ضوء النهار ، يقل كلما غصنا (الإضاءة المحيطة البيضاء بقوة bright تعتّم ألوان القبة)
	void Render(float cx, float cy, float cz, float bright) const;        // أول شيء يُرسم (بلا عمق)

	void RenderRays(float bright) const;                    // آخر شيء يُرسم (توهج إضافي)
private:
	DisplayList dome;
	float time;
};

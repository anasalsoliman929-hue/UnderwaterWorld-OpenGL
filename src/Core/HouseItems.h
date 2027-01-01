// HouseItems.h : القطع التفاعلية داخل البيوت. صنف أب HouseItem وثلاثة أبناء ، ولكل ابن مفتاح ثابت في كل البيوت:
//   Z = المصباح (LampItem)   X = الستارة (CurtainItem)   C = المسجّل (RadioItem)
//   أماكنها محلية بالنسبة للبيت ، والأجزاء الثابتة منها Display Lists
#pragma once
#include "Common.h"
#include "Graphics.h"
#include "Light.h"

class HouseItem
{
public:
	HouseItem(char k, bool startOn) : on(startOn), t(startOn ? 1.0f : 0.0f), time(0), key(k), x(0), y(0), z(0), yawDeg(0) {}
	virtual ~HouseItem() {}

	void Place(float px, float py, float pz, float yaw) { x = px; y = py; z = pz; yawDeg = yaw; }     // الواجهة نحو +z
	void Toggle() { on = !on; OnToggle(); }
	virtual void Update(float dt);                               // t تقترب من 0 أو 1 بنعومة
	void Draw() const;
	char Key() const { return key; }
	bool On() const { return on; }
	float X() const { return x; }
	float Z() const { return z; }
	virtual const char* Prompt() const = 0;                      // ماذا يفعل المفتاح الآن؟

protected:
	bool on;
	float t, time;
	DisplayList fixed;                                           // الجزء الثابت
	virtual void DrawItem() const = 0;
	virtual void OnToggle() {}

private:
	char key;
	float x, y, z, yawDeg;
};

// ---------------- Z : المصباح ----------------
class LampItem : public HouseItem
{
public:
	enum Shape { PENDANT, TABLE, FLOOR };                        // معلق من السقف ، على طاولة ، أرضي
	Light light;
	LampItem() : HouseItem('Z', true), shape(PENDANT) {}
	void Build(Shape s, float length);                           // length: طول السلك أو العمود
	virtual const char* Prompt() const { return on ? "turn the lamp off" : "turn the lamp on"; }
protected:
	virtual void DrawItem() const;
	virtual void OnToggle();
private:
	Shape shape;
};

// ---------------- X : الستارة ----------------
class CurtainItem : public HouseItem
{
public:
	CurtainItem() : HouseItem('X', true), w(1), h(1), r(1), g(0), b(0) {}
	// عرض وارتفاع القماش ولونه. window: نافذة مضيئة خلفها ، poles: قضيب على عمودين (بلا جدار)
	void Build(float width, float height, float cr, float cg, float cb, bool window, bool poles);
	virtual const char* Prompt() const { return on ? "close the curtain" : "open the curtain"; }
protected:
	virtual void DrawItem() const;
	virtual void OnToggle();
private:
	float w, h, r, g, b;
};

// ---------------- C : المسجّل ----------------
class RadioItem : public HouseItem
{
public:
	RadioItem() : HouseItem('C', false), channel(-1), distance(100) {}
	void Build(float r, float g, float b);
	void SetListener(float d) { distance = d; }                  // بُعد اللاعب: الموسيقى تخفت مع البعد
	virtual void Update(float dt);
	virtual const char* Prompt() const { return on ? "stop the music" : "play music"; }
protected:
	virtual void DrawItem() const;
	virtual void OnToggle();
private:
	int channel;
	float distance;
};

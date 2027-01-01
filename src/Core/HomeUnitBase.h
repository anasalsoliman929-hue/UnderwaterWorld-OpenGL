// HomeUnitBase.h : الصنف الأساسي لكل وحدة مكانية (بيت، مطعم، ميناء...)
//   الوحدة تملك هيكلها وأثاثها وشخصيتها، وكل مواضعها "محلية" حول مركزها (الواجهة والباب نحو +z).
//   لنقل المبنى أو تدويره يكفي تغيير x, y, z, yawDeg في Init: الرسم والتصادم والأضواء والتفاعل تتبعه.
//   (التصادم صناديق AABB موازية للمحاور: مطابق تماماً لزوايا 0/90/180/270، ولغيرها يُؤخذ الصندوق المحيط)
#pragma once
#include "Common.h"
#include "Collision.h"
#include "Light.h"

class HomeUnitBase
{
public:
	HomeUnitBase() : x(0), y(0), z(0), yawDeg(0), visitorX(1000), visitorZ(1000), cosYaw(1), sinYaw(0) {}
	virtual ~HomeUnitBase() {}

	void Init(float px, float py, float pz, float yaw);          // يثبّت الموضع ثم يستدعي Build
	virtual void RegisterColliders(World& world) = 0;            // بعد Init
	virtual void Update(float dt) {}
	void SetVisitor(float wx, float wz) { ToLocal(wx, wz, visitorX, visitorZ); }     // موضع اللاعب (قبل Update)
	void Render() const;                                         // المعتم   (يستدعي DrawOpaque بالإحداثيات المحلية)
	void RenderTransparent() const;                              // الشفاف   (يستدعي DrawTransparent)

	// ---- استعلامات بإحداثيات العالم (تُحوَّل إلى محلية ثم تُمرَّر للدوال المحمية أدناه) ----
	bool Interact(float wx, float wz);                           // زر F: صحيح إن حدث تفاعل
	const char* Prompt(float wx, float wz) const;                // ماذا يفعل زر F الآن؟ (أو NULL)
	bool PressKey(char key, float wx, float wz);                 // مفاتيح القطع التفاعلية في البيوت: Z و X و C
	const char* KeyPrompt(char key, float wx, float wz) const;
	const char* ZoneAt(float wx, float wz) const;                // اسم المنطقة إن كانت النقطة ضمن نطاق الوحدة
	bool Contains(float wx, float wz) const;                     // داخل المبنى؟ (لتعتيم ضوء الشمس والصوت)
	bool OnWood(float wx, float wz) const;                       // على خشب؟ (صوت الخطوات)
	float FloorAt(float wx, float wz) const;                     // ارتفاع الأرضية بالعالم، أو -1000 إن لا يوجد
	void UpdateSounds(float wx, float wz, float dt);             // (wx, wz) موضع المستمع

	virtual float Extent() const { return 0; }                   // نصف قطر كرة تحيط بالوحدة: لا تُرسم وهي خارج مجال الرؤية (0 = تُرسم دائماً)
	void Position(float& px, float& py, float& pz) const { px = x; py = y; pz = z; }

	virtual Light* GetLight() { return NULL; }                   // ضوء الوحدة الداخلي
	virtual Light* GetLight2() { return NULL; }                  // ضوء ثانٍ (مثل الضوء البقعي للفنار)

	// ---- تسجيل التصادم من إحداثيات محلية (تستعملها أصناف الأثاث والشخصيات أيضاً) ----
	AABB ToWorldBox(float x0, float y0, float z0, float x1, float y1, float z1) const;
	int  Wall(World& w, float x0, float y0, float z0, float x1, float y1, float z1) const;      // ترجع رقم الصندوق
	void RoundWall(World& w, float cx, float cz, float R, float y0, float y1, int* ids = NULL) const;   // عائق دائري مصمت (3 صناديق)
	void RingWall(World& w, float rIn, float rOut, int n, float y0, float y1) const;            // جدار دائري مجوف بفتحة باب نحو +z

protected:
	float x, y, z;
	float yawDeg;
	float visitorX, visitorZ;                                    // اللاعب بالإحداثيات المحلية (لتلوّح له الشخصيات)

	virtual void Build() = 0;                                    // Display Lists والأضواء والأصوات (بعد تجهيز OpenGL)
	virtual void DrawOpaque() const = 0;
	virtual void DrawTransparent() const {}

	virtual bool InteractLocal(float lx, float lz) { return false; }
	virtual const char* PromptLocal(float lx, float lz) const { return NULL; }
	virtual bool PressKeyLocal(char key, float lx, float lz) { return false; }
	virtual const char* KeyPromptLocal(char key, float lx, float lz) const { return NULL; }
	virtual const char* ZoneLocal(float lx, float lz) const { return NULL; }
	virtual bool ContainsLocal(float lx, float lz) const { return false; }
	virtual bool WoodLocal(float lx, float lz) const { return ContainsLocal(lx, lz); }
	virtual float FloorLocal(float lx, float lz) const { return -1000.0f; }
	virtual void SoundsLocal(float lx, float lz, float dt) {}

	void MoveTo(float px, float py, float pz, float yaw);        // لوحدة متحركة (مركبة) بعد Init
	void PlaceLight(Light& l, float lx, float ly, float lz) const;      // ضوء نقطي بموضع محلي
	void PlaceSpot(Light& l, float lx, float ly, float lz, float dx, float dy, float dz, float cutoff, float exponent) const;
	static float Dist(float ax, float az, float bx, float bz) { return sqrtf((ax - bx) * (ax - bx) + (az - bz) * (az - bz)); }

private:
	float cosYaw, sinYaw;
	void ToWorld(float lx, float lz, float& wx, float& wz) const { wx = x + (lx * cosYaw + lz * sinYaw); wz = z + (lz * cosYaw - lx * sinYaw); }
	void ToLocal(float wx, float wz, float& lx, float& lz) const { float dx = wx - x, dz = wz - z; lx = dx * cosYaw - dz * sinYaw; lz = dx * sinYaw + dz * cosYaw; }

	HomeUnitBase(const HomeUnitBase&);
	HomeUnitBase& operator=(const HomeUnitBase&);
};

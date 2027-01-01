#include "Common.h"
#include "Characters/Diver.h"
#include "Core/DrawUtils.h"

// أطوال الجسم بالمتر
static const float THIGH = 0.44f, SHIN = 0.42f, FOOT = 0.09f;       // الفخذ والساق وارتفاع الكاحل
static const float UARM = 0.29f, SHOULDER_Y = 0.50f, SHOULDER_X = 0.215f, HIP_X = 0.095f, NECK_Y = 0.60f;
// الألوان: بدلة كحلية بخطوط برتقالية ، قفازات وحذاء سوداء ، بشرة
#define SUIT   0.09f, 0.16f, 0.27f
#define ACCENT 0.96f, 0.45f, 0.10f
#define BLACK  0.07f, 0.07f, 0.09f
#define SKIN   0.86f, 0.64f, 0.50f
#define METAL  0.70f, 0.72f, 0.76f

// ============================================================
//  قطع الجسم: كل قطعة حول مفصلها (الأصل) وتمتد للأسفل
// ============================================================
void Diver::Build()
{
	Material cloth(1, 1, 1, 1, 0.25f, 25.0f);                         // نيوبرين: لمعة خفيفة

	pelvis.Begin(); cloth.Apply();                                    // الحوض وحزام الأثقال
	Ellipsoid(0, 0.02f, 0, 0.165f, 0.13f, 0.115f, SUIT);
	Ellipsoid(0, 0.10f, 0, 0.160f, 0.035f, 0.118f, BLACK);
	for (int s = -1; s <= 1; s += 2) Box(0.10f * s, 0.10f, -0.105f, 0.06f, 0.07f, 0.045f, METAL);
	Box(0, 0.10f, -0.118f, 0.05f, 0.05f, 0.02f, ACCENT);
	pelvis.End();

	chest.Begin(); cloth.Apply();                                     // الجذع: خصر ثم قفص صدري ، سترة الطفو ، الأسطوانة
	glPushMatrix(); glScalef(1.0f, 1.0f, 0.68f);
	Tube(0, 0.05f, 0, 0, 0.24f, 0, 0.145f, 0.165f, SUIT);
	Tube(0, 0.24f, 0, 0, 0.46f, 0, 0.165f, 0.180f, SUIT);
	Ellipsoid(0, 0.45f, 0, 0.200f, 0.10f, 0.185f, SUIT);
	glPopMatrix();
	for (int s = -1; s <= 1; s += 2)
	{
		Tube(0.095f * s, 0.53f, -0.075f, 0.105f * s, 0.16f, -0.115f, 0.028f, 0.030f, ACCENT);          // حمّالتا السترة
		Tube(0.095f * s, 0.53f, -0.075f, 0.095f * s, 0.50f, 0.13f, 0.028f, 0.028f, ACCENT);
		Ellipsoid(0.105f * s, 0.22f, -0.10f, 0.055f, 0.075f, 0.035f, BLACK);                             // جيبان
	}
	Box(0, 0.36f, -0.128f, 0.20f, 0.025f, 0.02f, BLACK);              // رباط الصدر
	Ellipsoid(0, 0.36f, -0.138f, 0.02f, 0.02f, 0.012f, METAL);
	Tube(0, 0.52f, 0.0f, 0, 0.64f, -0.01f, 0.062f, 0.055f, SUIT);     // الرقبة
	Box(0, 0.32f, 0.125f, 0.22f, 0.36f, 0.05f, BLACK);                // ظهر السترة
	{ Material m(1, 1, 1, 1, 0.7f, 50.0f); m.Apply(); }
	Tube(0, 0.06f, 0.225f, 0, 0.52f, 0.225f, 0.085f, 0.085f, 0.95f, 0.78f, 0.12f);                       // أسطوانة الهواء
	Ellipsoid(0, 0.52f, 0.225f, 0.085f, 0.06f, 0.085f, 0.95f, 0.78f, 0.12f);
	Ellipsoid(0, 0.06f, 0.225f, 0.088f, 0.03f, 0.088f, BLACK);
	Tube(0, 0.56f, 0.225f, 0, 0.64f, 0.225f, 0.025f, 0.025f, METAL);
	Tube(-0.05f, 0.62f, 0.225f, 0.05f, 0.62f, 0.225f, 0.018f, 0.018f, BLACK);
	cloth.Apply();
	Tube(0.03f, 0.62f, 0.22f, 0.17f, 0.58f, 0.08f, 0.013f, 0.013f, BLACK);                               // خرطوم المنظّم إلى الصدر
	Tube(0.17f, 0.58f, 0.08f, 0.14f, 0.42f, -0.12f, 0.013f, 0.013f, BLACK);
	Ellipsoid(0.13f, 0.40f, -0.14f, 0.035f, 0.030f, 0.025f, METAL);
	chest.End();

	headPart.Begin();                                                 // الرأس حول قاعدة الرقبة: وجه وغطاء رأس وقناع وأنبوب تنفس
	{ Material m(1, 1, 1, 1, 0.1f, 12.0f); m.Apply(); }
	Ellipsoid(0, 0.135f, -0.012f, 0.082f, 0.115f, 0.092f, SKIN);
	Ellipsoid(0, 0.060f, -0.045f, 0.052f, 0.045f, 0.052f, SKIN);      // الذقن
	Ellipsoid(0, 0.058f, -0.094f, 0.026f, 0.007f, 0.008f, 0.62f, 0.32f, 0.28f);       // الشفتان
	cloth.Apply();
	glPushMatrix(); glTranslatef(0, 0.150f, 0.012f); glRotatef(18, 1, 0, 0);          // غطاء الرأس (مائل فيبقى الوجه ظاهراً)
	Ellipsoid(0, 0.010f, 0.012f, 0.097f, 0.118f, 0.096f, SUIT); glPopMatrix();
	Ellipsoid(0, 0.045f, 0.022f, 0.068f, 0.075f, 0.060f, SUIT);
	Tube(0, 0.263f, -0.055f, 0, 0.250f, 0.085f, 0.014f, 0.014f, ACCENT);
	Ellipsoid(0, 0.152f, -0.082f, 0.080f, 0.046f, 0.038f, BLACK);     // إطار القناع
	{ Material m(1, 1, 1, 1, 0.9f, 80.0f); m.SetEmission(0.05f, 0.12f, 0.15f); m.Apply(); }
	for (int s = -1; s <= 1; s += 2) Ellipsoid(0.036f * s, 0.155f, -0.103f, 0.034f, 0.030f, 0.022f, 0.55f, 0.85f, 0.95f);      // العدستان
	{ Material m(1, 1, 1, 1, 0.3f, 20.0f); m.Apply(); }
	for (int s = -1; s <= 1; s += 2) Ellipsoid(0.034f * s, 0.153f, -0.121f, 0.010f, 0.012f, 0.006f, 0.08f, 0.10f, 0.14f);      // البؤبؤان
	Ellipsoid(0, 0.120f, -0.112f, 0.020f, 0.028f, 0.020f, BLACK);     // غطاء الأنف
	Tube(-0.088f, 0.150f, -0.060f, -0.088f, 0.150f, 0.050f, 0.012f, 0.012f, BLACK);   // الرباط
	Tube(0.088f, 0.150f, -0.060f, 0.088f, 0.150f, 0.050f, 0.012f, 0.012f, BLACK);
	Tube(-0.108f, 0.075f, -0.050f, -0.108f, 0.330f, 0.020f, 0.012f, 0.012f, ACCENT);  // أنبوب التنفس
	Tube(-0.108f, 0.330f, 0.020f, -0.100f, 0.375f, 0.045f, 0.013f, 0.013f, BLACK);
	headPart.End();

	upperArm.Begin(); cloth.Apply();                                  // العضد
	Ball(0, 0, 0, 0.066f, SUIT);
	Tube(0, 0, 0, 0, -UARM, 0, 0.054f, 0.043f, SUIT);
	Tube(0, -0.10f, 0, 0, -0.13f, 0, 0.056f, 0.055f, ACCENT);
	Ball(0, -UARM, 0, 0.044f, SUIT);
	upperArm.End();

	foreArm.Begin(); cloth.Apply();                                   // الساعد والقفاز والأصابع
	Ellipsoid(0, -0.08f, 0, 0.046f, 0.09f, 0.044f, SUIT);
	Tube(0, 0, 0, 0, -0.25f, 0, 0.043f, 0.031f, SUIT);
	Tube(0, -0.215f, 0, 0, -0.245f, 0, 0.037f, 0.037f, ACCENT);
	Ellipsoid(0, -0.300f, 0, 0.022f, 0.050f, 0.040f, BLACK);
	for (int f = 0; f < 4; f++) Tube(0, -0.330f, -0.028f + 0.018f * f, 0, -0.375f, -0.040f + 0.016f * f, 0.010f, 0.008f, BLACK);
	Tube(0, -0.285f, -0.030f, 0, -0.325f, -0.062f, 0.011f, 0.009f, BLACK);
	foreArm.End();

	thigh.Begin(); cloth.Apply();                                     // الفخذ
	Ball(0, 0, 0, 0.092f, SUIT);
	Tube(0, 0, 0, 0, -THIGH, 0, 0.090f, 0.060f, SUIT);
	Tube(0, -0.17f, 0, 0, -0.20f, 0, 0.083f, 0.081f, ACCENT);
	Ball(0, -THIGH, 0, 0.061f, SUIT);
	Ellipsoid(0, -THIGH, -0.035f, 0.042f, 0.060f, 0.035f, BLACK);     // واقي الركبة
	thigh.End();

	shin.Begin(); cloth.Apply();                                      // الساق
	Tube(0, 0, 0, 0, -SHIN, 0, 0.059f, 0.040f, SUIT);
	Ellipsoid(0, -0.13f, 0.018f, 0.054f, 0.11f, 0.054f, SUIT);
	Tube(0, -0.30f, 0, 0, -SHIN, 0, 0.050f, 0.050f, BLACK);           // رقبة الحذاء
	shin.End();

	foot.Begin(); cloth.Apply();                                      // الحذاء حول الكاحل
	Ball(0, 0, 0, 0.051f, BLACK);
	Ellipsoid(0, -0.035f, -0.055f, 0.050f, 0.042f, 0.130f, BLACK);
	Box(0, -0.076f, -0.050f, 0.095f, 0.028f, 0.255f, ACCENT);
	foot.End();
}

void Diver::Shutdown()
{
	pelvis.Delete(); chest.Delete(); headPart.Delete(); upperArm.Delete(); foreArm.Delete(); thigh.Delete(); shin.Delete(); foot.Delete();
}

// ============================================================
//  الوضعيات
// ============================================================
DiverPose DiverPose::Stand(float t)                                   // تنفّس خفيف ونظر هادئ
{
	DiverPose p;
	float b = sinf(t * 1.6f);
	p.a[LEAN] = 1.0f + 0.8f * b; p.a[LOOK] = 8.0f * sinf(t * 0.45f); p.a[NOD] = 1.5f * b;
	p.a[SHOULDER_L] = 2.0f + 1.5f * b; p.a[SHOULDER_R] = 2.0f + 1.5f * b;
	p.a[ELBOW_L] = p.a[ELBOW_R] = 14.0f; p.a[SPREAD] = 9.0f + b;
	p.a[HIP_L] = 3.0f; p.a[KNEE_L] = 5.0f; p.a[ANKLE_L] = 2.0f;       // ثقل الجسم على الرجل اليمنى
	return p;
}

DiverPose DiverPose::Stride(float phase, float run)
{
	DiverPose p;
	float hipSwing = 25.0f + 17.0f * run, hipBase = 3.0f + 9.0f * run, kneeLift = 52.0f + 48.0f * run, armSwing = 24.0f + 24.0f * run;
	for (int s = 0; s < 2; s++)
	{
		float ph = phase + s * PI;                                    // الرجلان متعاكستان
		float hip = hipBase + hipSwing * sinf(ph);
		float swing = MaxF(0.0f, cosf(ph + 0.45f)), push = MaxF(0.0f, -sinf(ph + 0.35f));
		float knee = 6.0f + 8.0f * run + kneeLift * swing * swing;    // تنثني الركبة والقدم في الهواء
		p.a[HIP_L + s] = hip; p.a[KNEE_L + s] = knee;
		p.a[ANKLE_L + s] = -(hip - knee) * (1.0f - 0.8f * swing) - 24.0f * push * push * push;     // القدم مسطحة على الأرض ، ثم دفع بالأصابع
		p.a[SHOULDER_L + s] = -armSwing * sinf(ph) + 4.0f * run;      // كل ذراع عكس رجلها
		p.a[ELBOW_L + s] = 18.0f + 66.0f * run + 10.0f * MaxF(0.0f, -sinf(ph));
	}
	p.a[LEAN] = 3.0f + 9.0f * run; p.a[TWIST] = (5.0f + 4.0f * run) * sinf(phase); p.a[NOD] = -2.0f - 6.0f * run; p.a[SPREAD] = 7.0f + 3.0f * run;
	return p;
}

DiverPose DiverPose::Jump(float vy)
{
	DiverPose p;
	float up = Clamp(vy / 4.0f, -1.0f, 1.0f), t = 0.5f - 0.5f * up;   // 0 صعود ، 1 نزول
	p.a[LEAN] = 6.0f; p.a[NOD] = 10.0f * t - 4.0f;
	p.a[HIP_L] = 48.0f - 22.0f * t; p.a[KNEE_L] = 72.0f - 44.0f * t;  // ركبة مرفوعة عند الصعود ، والرجلان تمتدان للنزول
	p.a[HIP_R] = 4.0f + 14.0f * t;  p.a[KNEE_R] = 28.0f - 4.0f * t;
	p.a[ANKLE_L] = p.a[ANKLE_R] = -22.0f + 22.0f * t;
	p.a[SHOULDER_L] = 80.0f - 50.0f * t; p.a[SHOULDER_R] = 95.0f - 60.0f * t; p.a[ELBOW_L] = p.a[ELBOW_R] = 45.0f - 15.0f * t; p.a[SPREAD] = 16.0f + 34.0f * t;
	return p;
}

DiverPose DiverPose::Land()                                           // قرفصاء تمتص الصدمة
{
	DiverPose p;
	p.a[LEAN] = 24.0f; p.a[NOD] = -10.0f;
	p.a[HIP_L] = p.a[HIP_R] = 58.0f; p.a[KNEE_L] = p.a[KNEE_R] = 92.0f; p.a[ANKLE_L] = p.a[ANKLE_R] = 34.0f;
	p.a[SHOULDER_L] = p.a[SHOULDER_R] = 28.0f; p.a[ELBOW_L] = p.a[ELBOW_R] = 30.0f; p.a[SPREAD] = 32.0f;
	return p;
}

DiverPose DiverPose::Climb(float t)                                   // يرفع رجلاً فوق الحافة ثم الأخرى ، ويداه للأمام
{
	DiverPose p;
	float l = sinf(PI * Clamp(t / 0.6f, 0.0f, 1.0f)), r = sinf(PI * Clamp((t - 0.35f) / 0.65f, 0.0f, 1.0f));
	p.a[LEAN] = 16.0f; p.a[NOD] = 12.0f;
	p.a[HIP_L] = 88.0f * l + 20.0f * t; p.a[KNEE_L] = 96.0f * l + 25.0f * t;
	p.a[HIP_R] = 80.0f * r + 5.0f; p.a[KNEE_R] = 92.0f * r + 8.0f;
	p.a[SHOULDER_L] = 62.0f; p.a[SHOULDER_R] = 50.0f; p.a[ELBOW_L] = 28.0f; p.a[ELBOW_R] = 36.0f; p.a[SPREAD] = 14.0f;
	return p;
}

DiverPose DiverPose::Sit(float t)
{
	DiverPose p;
	float b = sinf(t * 1.6f);
	p.a[LEAN] = 1.0f + 0.8f * b; p.a[LOOK] = 14.0f * sinf(t * 0.5f);
	p.a[HIP_L] = p.a[HIP_R] = 82.0f; p.a[KNEE_L] = p.a[KNEE_R] = 62.0f; p.a[ANKLE_L] = p.a[ANKLE_R] = 0;
	p.a[SHOULDER_L] = p.a[SHOULDER_R] = 24.0f; p.a[ELBOW_L] = p.a[ELBOW_R] = 48.0f; p.a[SPREAD] = 5.0f;
	return p;
}

// اليدان على المقود: المقود أمام الحوض بـ 0.52 م وأعلى منه بـ 0.36 م في كل المركبات.
// زاويتا الكتف والكوع من قانون جيب التمام لمثلث (عضد 0.29 ، ساعد 0.33 ، المسافة إلى المقود 0.54) = 43 و 60 درجة
DiverPose DiverPose::Steer(float turn)
{
	DiverPose p = Sit(0);
	p.a[LEAN] = 2.0f; p.a[LOOK] = 16.0f * turn; p.a[TWIST] = -5.0f * turn;
	p.a[SHOULDER_L] = 63.0f + 9.0f * turn; p.a[SHOULDER_R] = 63.0f - 9.0f * turn;      // يد ترتفع مع دوران المقود والأخرى تنزل
	p.a[ELBOW_L] = p.a[ELBOW_R] = 48.0f; p.a[SPREAD] = 0;
	return p;
}

// ============================================================
//  الرسم الهرمي: الحوض ← (الجذع ← الرأس والذراعان) و (الفخذ ← الساق ← القدم)
//  دوران موجب حول x يرفع الطرف المتدلي للأمام (نحو -z)
// ============================================================
float Diver::HipHeight(const DiverPose& p)
{
	float best = 0;
	for (int s = 0; s < 2; s++)
	{
		float h = p.a[DiverPose::HIP_L + s] * DEG2RAD, k = h - p.a[DiverPose::KNEE_L + s] * DEG2RAD;
		best = MaxF(best, THIGH * cosf(h) + SHIN * cosf(k) + FOOT);
	}
	return best;
}

void Diver::Leg(float side, float hip, float knee, float ankle) const
{
	glPushMatrix();
	glTranslatef(HIP_X * side, 0, 0);  glRotatef(hip, 1, 0, 0);    thigh.Call();
	glTranslatef(0, -THIGH, 0);        glRotatef(-knee, 1, 0, 0);  shin.Call();
	glTranslatef(0, -SHIN, 0);         glRotatef(ankle, 1, 0, 0);  foot.Call();
	glPopMatrix();
}

void Diver::ArmPart(float side, float shoulder, float elbow, float spread) const
{
	glPushMatrix();
	glTranslatef(SHOULDER_X * side, SHOULDER_Y, 0);
	glRotatef(spread * side, 0, 0, 1); glRotatef(shoulder, 1, 0, 0); upperArm.Call();
	glTranslatef(0, -UARM, 0); glRotatef(elbow, 1, 0, 0); foreArm.Call();
	glPopMatrix();
}

void Diver::Draw(const DiverPose& p, bool seated, bool head) const
{
	const float* a = p.a;
	glPushMatrix();
	if (!seated) glTranslatef(0, HipHeight(p), 0);
	pelvis.Call();
	Leg(-1, a[DiverPose::HIP_L], a[DiverPose::KNEE_L], a[DiverPose::ANKLE_L]);
	Leg(1, a[DiverPose::HIP_R], a[DiverPose::KNEE_R], a[DiverPose::ANKLE_R]);
	glRotatef(-a[DiverPose::LEAN], 1, 0, 0); glRotatef(a[DiverPose::TWIST], 0, 1, 0);
	chest.Call();
	ArmPart(-1, a[DiverPose::SHOULDER_L], a[DiverPose::ELBOW_L], a[DiverPose::SPREAD]);
	ArmPart(1, a[DiverPose::SHOULDER_R], a[DiverPose::ELBOW_R], a[DiverPose::SPREAD]);
	if (head)
	{
		glTranslatef(0, NECK_Y, 0);
		glRotatef(-a[DiverPose::LOOK], 0, 1, 0); glRotatef(-a[DiverPose::NOD], 1, 0, 0);
		headPart.Call();
	}
	glPopMatrix();
	Matte();
}

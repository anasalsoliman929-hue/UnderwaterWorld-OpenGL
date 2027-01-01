// DrawUtils.h : أدوات رسم هندسية مشتركة (صناديق، أسطوانات، كرات، لوحات، ظلال) وخامات
#pragma once
#include "Common.h"
#include "Graphics.h"
#include "Texture.h"

inline float MinF(float a, float b) { return a < b ? a : b; }
inline float MaxF(float a, float b) { return a > b ? a : b; }
inline float Rand01(int n) { float h = sinf(n * 12.9898f + 78.233f) * 43758.5453f; return h - floorf(h); }   // عشوائي ثابت 0..1
inline float Smooth01(float t) { t = Clamp(t, 0.0f, 1.0f); return t * t * (3.0f - 2.0f * t); }

// ---------------- المواد ----------------
inline void Matte() { Material m(1, 1, 1, 1, 0.1f, 10.0f); m.Apply(); }     // خامة مطفية (وتلغي أي توهج سابق)
inline void Shiny() { Material m(1, 1, 1, 1, 0.8f, 60.0f); m.Apply(); }     // خامة لامعة

// ---------------- أشكال أساسية (اللون r, g, b) ----------------
GLUquadric* Quad();
void Box(float cx, float cy, float cz, float sx, float sy, float sz, float r, float g, float b);           // بمركزه وأبعاده
void BoxMM(float x0, float y0, float z0, float x1, float y1, float z1, float r, float g, float b);         // بحدّيه الأدنى والأعلى
void Cyl(float cx, float y, float cz, float rad, float h, float r, float g, float b);                      // أسطوانة عمودية قاعدتها عند y
void Ball(float cx, float cy, float cz, float rad, float r, float g, float b);
void Ellipsoid(float cx, float cy, float cz, float rx, float ry, float rz, float r, float g, float b);     // كرة ممطوطة
void Tube(float x0, float y0, float z0, float x1, float y1, float z1, float r0, float r1, float r, float g, float b);   // أنبوب/مخروط بين نقطتين
void FlatDisc(float cx, float y, float cz, float rad, float r, float g, float b);                          // قرص أفقي (أرضية/سجادة)
void FillDisc(float r, int seg);                                                                           // قرص عمودي في المستوى XY
void Torus(float R, float r, int seg, int sides, float r1, float g1, float b1, float r2, float g2, float b2);   // حلقة بلونين في المستوى XY
void ArchFan(float hw, float sh, float z);                                                                 // شكل مقوس (مستطيل + نصف دائرة)
void GlowBall(float x, float y, float z, float rad, float glow);                                           // كرة مصباح دافئة (glow: 0..1)
void Porthole(float x, float y, float z, float rad);                                                       // نافذة دائرية: خلفية داكنة + إطار + براغي (الزجاج منفصل)

// ---------------- الخامات (Textures) ----------------
inline GLuint Tex(const char* name)          // textures/<name> بتكرار
{ char p[160]; sprintf(p, "textures/%s", name); return TextureManager::Load(p, true); }
inline GLuint TexClamp(const char* name)     // للوحات واللافتات (بلا تكرار)
{ char p[160]; sprintf(p, "textures/%s", name); return TextureManager::Load(p, false); }
inline void UseTex(GLuint t) { glEnable(GL_TEXTURE_2D); glBindTexture(GL_TEXTURE_2D, t); }
inline void NoTex() { glDisable(GL_TEXTURE_2D); }
void PreloadTextures();                      // الخامات المشتركة قبل بناء أي Display List. كل قسم يحمّل خاماته الخاصة في دالة تسجيله (لأن التحميل داخل القائمة لا يُنفَّذ فوراً)
void TexGenOn(float sx, float sy, float sz, float tx, float ty, float tz);      // إحداثيات نسيج من الموضع
inline void TexGenOff() { glDisable(GL_TEXTURE_GEN_S); glDisable(GL_TEXTURE_GEN_T); }

// ---------------- أشكال مُخامَّتة (ts = حجم تكرار الخامة بالمتر) ----------------
void TBox(float x0, float y0, float z0, float x1, float y1, float z1, float ts, float r, float g, float b);
void TFloor(float x0, float z0, float x1, float z1, float y, bool up, float ts, float r, float g, float b);     // أرضية/سقف بخلايا صغيرة (لتُضاء جيداً)
// صندوق مستدق بين مستطيلين أفقيين: (مركز x, y, z ونصفا البعدين) للأسفل ثم للأعلى
void TaperBox(float x0, float y0, float z0, float hx0, float hz0, float x1, float y1, float z1, float hx1, float hz1, float ts, float r, float g, float b);
void Picture(GLuint tex, float w, float h);                                     // لوحة مؤطرة في المستوى XY تواجه +z
void SignQuad(GLuint tex, float x0, float y0, float x1, float y1, float z);     // لافتة بقناع ألفا تواجه +z

// ---------------- ظلال التلامس (في المرحلة الشفافة) ----------------
void SoftDisc(float cx, float y, float cz, float r0, float r, float a);
void SoftRect(float x0, float z0, float x1, float z1, float y, float m, float a);

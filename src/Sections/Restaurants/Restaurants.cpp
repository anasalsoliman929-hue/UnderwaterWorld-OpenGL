// Restaurants.cpp : تسجيل قسم المطعمين وساحتهما والسيارة الزرقاء
//   يعتمد على الأصناف العامة (v1) فقط. يُستدعى من سطر واحد في Sections/Sections.cpp
#include "Common.h"
#include "Scene.h"
#include "Sections/Restaurants/KrustyKrabUnit.h"
#include "Sections/Restaurants/ChumBucketUnit.h"
#include "Sections/Restaurants/BoatmobileUnit.h"

void AddRestaurants(Scene& scene)
{
	TexClamp("menu.bmp"); TexClamp("sign_krab.tga"); TexClamp("karen.bmp"); TexClamp("sign_chum.tga");

	scene.AddUnit(new KrustyKrabUnit(), 18, 0, -17.5f, 0, 14);
	scene.AddUnit(new ChumBucketUnit(), 18, 0, 13, 180, 9);
	scene.AddVehicle(new BoatmobileUnit(), 7, 0.04f, 2.2f, -90);      // متوقفة على يمين الشارع (yaw = -heading)

	scene.AddResident(new SnailResident(2.6f, -8.2f, 180, 0.45f, 0.55f, 0.90f));       // في طريقه إلى المطعم

	scene.AddPlace(2, 18, -1.5f, 0);                                  // مطعم السلطع
	scene.AddPlace(7, 18, 1.5f, 180);                                 // Chum Bucket
}

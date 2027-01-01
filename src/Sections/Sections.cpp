// Sections.cpp : سجل الأقسام. إضافة قسم إلى المشهد = سطر واحد هنا ، وحذفه = حذف السطر
//   السطر يصرّح بدالة القسم (المكتوبة في مجلده) ثم يستدعيها ، فلا نحتاج include لأي ملف منه
#include "Common.h"
#include "Sections/Sections.h"

void RegisterSections(Scene& scene)
{
	extern void AddWestHomes(Scene&); AddWestHomes(scene);           // v2: البيوت الغربية: الأناناس وصخرة باتريك وبيت شفيق
	extern void AddEastHomes(Scene&); AddEastHomes(scene);           // v3: البيوت الشرقية: قبة ساندي والمرساة والعوّامة
	extern void AddRestaurants(Scene&); AddRestaurants(scene);       // v4: المطعمان وساحتهما والسيارة الزرقاء
	extern void AddAmusementPark(Scene&); AddAmusementPark(scene);   // v5: مدينة الألعاب والسور والصالة
	extern void AddHarbor(Scene&); AddHarbor(scene);                 // v6: الشاطئ: الرصيف ومكتب الميناء والمنارة والصاروخ والمركبات المائية
}

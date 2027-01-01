UnderwaterWorld - المرحلة 2 : عالم قاع البحر بـ OpenGL (C++ ، OpenGL القديم ، بدون مكتبات خارجية)

تصريح باستخدام الذكاء الاصطناعي (شرط التسليم):
  كُتب قسم كبير من هذا المشروع بمساعدة أداة ذكاء اصطناعي (Claude من Anthropic): الأصناف العامة ، والمباني والشخصيات والمركبات ،
  ومولّدات الخامات والأصوات ، وتقسيم المشروع إلى ست نسخ. لا يوجد أي موديل جاهز ولا مكتبة خارجية.
  على كل طالب مراجعة قسمه وفهمه وتجربته قبل المناقشة ، ونقل هذا التصريح إلى التقرير بالصياغة التي يطلبها مدرس العملي.

النسخ الست (تراكمية: كل نسخة = السابقة + قسم واحد ، ورقم النسخة في VERSION.txt):
  v1  الأساس: كل الأصناف العامة ، الأرضية ، البحيرة ، الشارع وإنارته ، الأعشاب والمرجان ، الفقاعات ، السمك ، السماء ، تدرج العتمة
  v2  WestHomes      الأناناس + صخرة باتريك + بيت شفيق
  v3  EastHomes      قبة ساندي + المرساة + العوّامة
  v4  Restaurants    المطعمان وساحتهما + السيارة الزرقاء
  v5  AmusementPark  مدينة الألعاب والسور والصالة
  v6  Harbor         الرصيف ، مكتب الميناء ، المنارة ، الصاروخ ، المركبات المائية

التشغيل (Visual Studio 2012):
  فك الضغط ، ثم افتح UnderwaterWorld.sln  >  Build > Rebuild Solution  >  Ctrl+F5
  (على Visual Studio أحدث: كليك يمين على الحل > Retarget solution ثم Rebuild)

كيف يُضاف قسم إلى المشهد:
  1) مجلد القسم  src/Sections/<القسم>/  فيه مبانيه وشخصياته ومركباته ، وملف <القسم>.cpp بدالة واحدة Add<القسم>(Scene& scene)
  2) سطر واحد في  src/Sections/Sections.cpp
  3) إضافة ملفات القسم إلى المشروع (vcxproj)
  القسم يعتمد على أصناف v1 فقط ، ولا يستعمل أي ملف من قسم آخر. حذف سطره يزيله من العالم والباقي يعمل.
  الدوال المتاحة له في Scene.h: AddUnit ، AddVehicle ، AddResident ، AddMirror ، AddPlace ، KeepClear ، OpenLakeGate

التحكم على الأقدام:
  W / S مشي    A / D دوران    Shift جري    Space قفز    الماوس + سحب: نظر
  F                الأبواب ، صخرة باتريك ، الألعاب ، الصاروخ ، ركوب المركبات
  Z / X / C        داخل البيوت الستة: Z المصباح ، X الستارة ، C المسجّل
  Tab              الكاميرا: Third Person > First Person > Roam Free > Orbit
  1 .. 9           انتقال سريع. يعمل المفتاح بعد إضافة قسمه: 1 المنازل ، 5 شفيق (v2) ، 6 ساندي ، 8 المرساة ، 9 العوّامة (v3) ،
                   2 مطعم السلطع ، 7 Chum Bucket (v4) ، 3 مدينة الألعاب (v5) ، 4 الميناء (v6)
القيادة:  F ركوب/خروج    W / S تسارع/رجوع    A / D انعطاف    Tab مقعد السائق أو Third Person
عام:      F1 لوحة المفاتيح   F2 Wireframe   F3 ضباب   F4 صناديق التصادم   M كتم الصوت   Esc خروج

الملفات:
  src/            الأساس: main ، Game (الحلقة والركوب) ، Scene (العالم) ، Camera ، Collision ، Sound ، Texture ، Light ، Graphics
  src/Core/       HomeUnitBase (أب المباني والمركبات) ، HouseUnitBase و HouseItems (Z و X و C) ، UnitDoor ، WorldUnitsManager ، Hud ، DrawUtils
  src/Characters/ Player و Diver (اللاعب) ، CharacterBase (أب الشخصيات) ، Resident (سكان القرية)
  src/Vehicles/   DrivableUnit (أب المركبات)
  src/World/      Terrain ، Lake ، Reflector و Mirror (الانعكاس) ، Roads ، Skybox ، WaterSurface ، Bubbles ، FishSchool
  src/Sections/   Sections.cpp (السجل) ومجلد لكل قسم
  textures/ sounds/   تُولَّد بملفات tools/ : make_*.py للمشترك ، و textures_<القسم>.py و sounds_<القسم>.py لكل قسم
  docs/sections/  لكل نسخة: vN_FILES.md (المضاف والمعدّل) و vN_EXPLAIN.md (شرح لصاحب القسم)
  docs/WORK_SPLIT.md  تقاسم العمل

لنقل مبنى أو مرسى أو ساكن: غيّر إحداثياته في دالة تسجيل قسمه ، والرسم والتصادم والأضواء والتفاعل تتبعه.

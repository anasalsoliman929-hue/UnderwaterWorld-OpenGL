// Roads.h : الطرق والأرصفة والإنارة
#pragma once
#include "Common.h"
#include "Collision.h"
#include "Graphics.h"

// ============================================================
//  الطرق: الشارع الرئيسي (Conch Street) أفقي بطول القرية ، وفرعان إلى الميناء ومدينة الألعاب.
//  أسفلت بخامة + خط أصفر متقطع + أرصفة مرتفعة بلاط + مسرب مشاة + أعمدة إنارة + مقاعد وصناديق بريد ولافتة الشارع.
//  تُرسم كلها في Display List واحدة. أعمدة الإنارة والمقاعد لها تصادم. OnRoad() لصوت الخطوات.
// ============================================================
struct RoadRect { float x0, z0, x1, z1; };

class Roads
{
public:
	static const RoadRect& R(int i);

	void Shutdown() { list.Delete(); }

	bool OnRoad(float x, float z) const;                    // على الطريق أو الرصيف (سطح صلب)

	void Render() const { list.Call(); }

	void Init(World& w);

private:
	DisplayList list;
};

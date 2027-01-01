// Input.h : حالة لوحة المفاتيح والماوس (تُملأ من main.cpp)
#pragma once
#include <string.h>

// أكواد مفاتيح (نفس قيم Windows VK) حتى لا يعتمد الملف على windows.h
enum {
	KEY_TAB = 0x09, KEY_ENTER = 0x0D, KEY_SHIFT = 0x10, KEY_CTRL = 0x11, KEY_ESC = 0x1B, KEY_SPACE = 0x20,
	KEY_LEFT = 0x25, KEY_UP = 0x26, KEY_RIGHT = 0x27, KEY_DOWN = 0x28,
	KEY_F1 = 0x70, KEY_F2 = 0x71, KEY_F3 = 0x72, KEY_F4 = 0x73, KEY_F5 = 0x74, KEY_F6 = 0x75
};

struct Input
{
	bool key[256];       // مفتاح مضغوط الآن
	bool pressed[256];   // ضُغط في هذا الإطار فقط (لمرة واحدة)
	int  dx, dy;         // حركة الماوس في هذا الإطار
	int  wheel;          // دوران العجلة (+ للأمام)
	bool lbtn, rbtn;     // زرّا الماوس

	Input() { Clear(); }
	void Clear() { memset(key, 0, sizeof(key)); memset(pressed, 0, sizeof(pressed)); dx = dy = wheel = 0; lbtn = rbtn = false; }
	void EndFrame() { memset(pressed, 0, sizeof(pressed)); dx = dy = wheel = 0; }   // نهاية كل إطار
};

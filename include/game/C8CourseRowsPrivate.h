#ifndef C8_COURSE_ROWS_PRIVATE_H
#define C8_COURSE_ROWS_PRIVATE_H

#include "game/sprite/Sprite.h"
#include "game/CreditHud.h"
struct RowLayout { short a,b,c,pad; float x,y,alternateY; };
struct RowAnimation { int resource; float scale; };
extern "C" {
extern RowLayout g_courseRowLayouts[];
extern RowAnimation g_courseRowAnims[];
}
inline void SetRowScale(Sprite *p, float scale) {
    p->scaleX = scale; p->scaleY = scale;
}
#endif

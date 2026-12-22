#ifndef C8_COURSE_ROWS_PRIVATE_H
#define C8_COURSE_ROWS_PRIVATE_H

#include "game/sprite/Sprite.h"
#include "game/CreditHud.h"
struct CourseRow { Sprite *sprite; int state; };
struct CourseRows { char pad0[0x14]; float x; char pad18[0xC]; CourseRow rows[1]; };
struct RowLayout { short a,b,c,pad; float x,y,alternateY; };
struct RowAnimation { int resource; float scale; };
struct RowSpriteView { int a,b,c; float x,y,scaleX,scaleY; };
extern "C" {
extern RowLayout g_courseRowLayouts[];
extern RowAnimation g_courseRowAnims[];
}
inline void SetRowScale(Sprite *p, float scale) {
    RowSpriteView *v = (RowSpriteView *)p;
    v->scaleX = scale; v->scaleY = scale;
}
#endif

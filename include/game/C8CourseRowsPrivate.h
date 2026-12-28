#ifndef C8_COURSE_ROWS_PRIVATE_H
#define C8_COURSE_ROWS_PRIVATE_H

#include "game/sprite/Sprite.h"
#include "game/CreditHud.h"
/* One course row of the course select: the course's thumbnail, map and
 * name resources, which stand in for Mario Beach's (RES_COURSE_THUMB_,
 * _MAP_ and _NAME_MARIO_BEACH) in the row sprite's animation (SetAnimParam;
 * thumb and thumb + 6 are preloaded), then its position. */
struct RowLayout { short thumb,map,name,pad; float x,y,alternateY; };
struct RowAnimation { int resource; float scale; };
extern "C" {
extern RowLayout g_courseRowLayouts[];
extern RowAnimation g_courseRowAnims[];
}
inline void SetRowScale(Sprite *p, float scale) {
    p->scaleX = scale; p->scaleY = scale;
}
#endif

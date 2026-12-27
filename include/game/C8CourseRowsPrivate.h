#ifndef C8_COURSE_ROWS_PRIVATE_H
#define C8_COURSE_ROWS_PRIVATE_H

#include "game/sprite/Sprite.h"
#include "game/CreditHud.h"
/* One course row of the course select: a, b and c are the resources that
 * stand in for 0x19AC, 0x19B0 and 0x19AE in the row sprite's animation
 * (SetAnimParam; a and a + 6 are preloaded), then its position. */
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

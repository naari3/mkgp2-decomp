#ifndef C8_COURSE_ROWS_PRIVATE_H
#define C8_COURSE_ROWS_PRIVATE_H
#include "game/CreditHud.h"
struct CourseRow { AnimSprite *sprite; int state; };
struct CourseRows { char pad0[0x14]; float x; char pad18[0xC]; CourseRow rows[1]; };
struct RowLayout { short a,b,c,pad; float x,y,alternateY; };
struct RowAnimation { int resource; float scale; };
struct RowSpriteView { int a,b,c; float x,y,scaleX,scaleY; };
extern "C" {
extern RowLayout g_courseRowLayouts[];
extern RowAnimation g_courseRowAnims[];
extern const float lbl_806D9EF0;
unsigned char Sprite_AdvanceAnim(AnimSprite *, float);
void Sprite_SetupAnim(AnimSprite *, int, int, int);
void Sprite_SetAnimParam(AnimSprite *, short, short);
void SpriteAnim_Preload(AnimSprite *);
void SpriteAnim_SetFlag(AnimSprite *, int);
}
inline void SetRowScale(AnimSprite *p, float scale) {
    RowSpriteView *v = (RowSpriteView *)p;
    v->scaleX = scale; v->scaleY = scale;
}
#endif

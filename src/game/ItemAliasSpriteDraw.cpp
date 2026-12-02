#include "game/ItemAliasSprite.h"
static inline void DrawPrimarySprite(ItemAliasSprite *self) {
    SpriteLayer_SetResource(self->handles[0],self->resource);
    SpriteHandle_SetPos(self->handles[0],self->x,self->y);
    SpriteHandle_SetScale(self->handles[0],self->scaleX,self->scaleY);
    unsigned int color=self->color;
    SpriteHandle_SetRGB(self->handles[0],color>>24,(color>>16)&255,(color>>8)&255);
    SpriteHandle_SetCornerAlpha(self->handles[0],color&255);
    SpriteHandle_SetActiveFlag(self->handles[0],self->active);
    SpriteHandle_RecomputeCull(self->handles[0]);
}

/* fakematch (register allocation): drawing a one-element range makes the
 * receiver survive the primary draw in r31. Natural: DrawPrimarySprite(this). */
static inline ItemAliasSprite *DrawPrimarySprites(ItemAliasSprite *sprites, int count) {
    ItemAliasSprite *last = 0;
    while (count-- > 0) {
        last = sprites++;
        DrawPrimarySprite(last);
    }
    return last;
}

void ItemAliasSprite::Draw() {
    ItemAliasSprite *self = DrawPrimarySprites(this, 1);
    unsigned int color;
    unsigned char show=0;
    if (self->alias) {
        int resource;
        float x,y;
        show=1;
        if (self->style==0) {
            resource=0x7C5;
            x=lbl_806DBD8C*self->scaleX+self->x;
            y=lbl_806DBD90*self->scaleY+self->y;
        } else {
            resource=0xB69;
            x=lbl_806DBD94*self->scaleX+self->x;
            y=lbl_806DBD98*self->scaleY+self->y;
        }
        SpriteLayer_SetResource(self->handles[1],resource);
        SpriteHandle_SetPos(self->handles[1],x,y);
        SpriteHandle_SetScale(self->handles[1],self->scaleX,self->scaleY);
        color=self->color;
        SpriteHandle_SetRGB(self->handles[1],color>>24,(color>>16)&255,(color>>8)&255);
        SpriteHandle_SetCornerAlpha(self->handles[1],color&255);
    }
    int on=0;
    if (self->active && show) on=1;
    SpriteHandle_SetActiveFlag(self->handles[1],on);
    SpriteHandle_RecomputeCull(self->handles[1]);
}

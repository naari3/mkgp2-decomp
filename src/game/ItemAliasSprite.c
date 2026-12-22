/* The item tables (descriptor, names, descriptions in both languages, the
 * unlock grid) open the unit's .rodata; their short strings and the
 * floats below make its .sdata2 (-rostr). */
#include "game/types/ItemDescriptor.h"
#include "src/game/ItemAliasSprite_tables.inc"

/* ---- ItemAliasSprite_Render.c ---- */
/* Item-alias sprite render hook, called by ItemSelectChildSprite_Draw before
 * the sprite layer is drawn. It is empty: the sprite handles are drawn by
 * SpriteHandle_DrawSingleLayer. */
void ItemAliasSprite_Render(void) {
}

/* ---- ItemAliasSpriteDraw.cpp ---- */
#pragma push
#pragma exceptions on
#pragma cplusplus on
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
            x=20.0f*self->scaleX+self->x;
            y=-14.0f*self->scaleY+self->y;
        } else {
            resource=0xB69;
            x=19.0f*self->scaleX+self->x;
            y=-13.0f*self->scaleY+self->y;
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
#pragma pop

/* ---- ItemAliasSprite.cpp ---- */
#pragma push
#pragma exceptions on
#pragma cplusplus on
#include "game/ItemAliasSprite.h"
static inline int ResolveItem(int item, signed char *alias) {
    if (alias) *alias=0;
    unsigned int index;
    unsigned char scratch;
    if (item<0 || item>=0x147) index=0x146;
    else {
        int source=ItemAlias_DestToSource((unsigned char)item,&scratch);
        if (alias && item!=0) *alias=scratch;
        index=g_itemIdToIndexTable[source];
    }
    return g_itemDescriptors[index].spriteId;
}
extern "C" void ItemAliasSprite_SetItem(ItemAliasSprite *self,int item) {
    self->item=item;
    if (!((item>0 && item<0x115) || (item>0x115 && item<0x137))) self->item=0;
    if (item>0x115 && item<0x137) {
        self->resource=sAliasSpriteIds[item-0x115];
        self->alias=0;
    } else self->resource=ResolveItem(self->item,&self->alias);
}
ItemAliasSprite::~ItemAliasSprite() {
    for(int i=0;i<2;++i) SpriteHandle_Destroy(handles[i]);
}
ItemAliasSprite::ItemAliasSprite(int style_,int layer_) {
    style=style_; layer=layer_;
    x=0.0f; y=0.0f;
    scaleX=1.0f; scaleY=1.0f;
    color=0xFFFFFFFF; active=1; item=0;
    resource=ResolveItem(0,&alias);
    ResCtrl rc;
    ResCtrl_Clear(&rc);
    rc.resId=0x1422;
    for (int i=0;i<2;++i) {
        handles[i]=SpriteHandle_CreateDefault(&rc,layer);
        SpriteHandle_SetActiveFlag(handles[i],0);
    }
}
#pragma pop

/*
 * KartInfoPanel (types/KartInfoPanel.h): the item info panel of the GP
 * "please" flow. Draw, the setters, ItemInfoPanel_SetItem and the
 * constructor are one class in one unit; the C-named methods keep C linkage.
 *
 * The sprite member is the owning SpritePtr in the whole unit; the C-style
 * methods reach the raw Sprite through .p or operator->.
 */
#include "game/types/SpriteNodeInfo.h"
#include "game/types/Sprite.h"
struct SpritePtr {
    Sprite *p;
    SpritePtr(Sprite *s) : p(s) {}
    ~SpritePtr();
    Sprite *operator->() { return p; }
};
#define KARTINFOPANEL_SPRITE SpritePtr
#include "game/types/KartInfoPanel.h"
#include "game/FlowKartDraw_private.h"

/* The panel kinds (one); the unit's .rodata is this table alone. Defined
 * above its first use, or it would go to .data. */
const KartInfoEntry g_kartInfoPanelEntries[] = {
    { 415, { 6052, 7709, 5049 }, 7885, { 7887, 7889, 7891 } },
};
static inline unsigned int FKColor(unsigned char r,unsigned char g,unsigned char b,unsigned char a) { return (r<<24)|(g<<16)|(b<<8)|a; }
static inline void FKDrawText(KartInfoPanel *self,KartInfoLabel *part,unsigned char r,unsigned char g,unsigned char b) {
    float y=self->y+part->y;
    float x=self->x+part->x;
    const char *s=part->text;
    TextManager t;
    TexMgr_SetTexture(&t,s);
    TexMgr_SetPos(&t,x,y);
    unsigned char a=(int)(lbl_806DA190*self->alpha);
    t.advance=lbl_806DA194;
    t.color=FKColor(r,g,b,a);
    TextRenderer_Draw(TextRenderer_GetInstance(),&t,self->layer);
}
static inline void FKDrawWhiteText(KartInfoPanel *self,KartInfoLabel *part) {
    float y=self->y+part->y;
    float x=self->x+part->x;
    const char *s=part->text;
    TextManager t;
    TexMgr_SetTexture(&t,s);
    TexMgr_SetPos(&t,x,y);
    int a=(int)(lbl_806DA190*self->alpha);
    t.advance=lbl_806DA194;
    t.color=__rlwimi(0xFFFFFF00U,a,0,24,31);
    TextRenderer_Draw(TextRenderer_GetInstance(),&t,self->layer);
}
extern "C" void KartInfoPanel_Draw(KartInfoPanel *self) {
    SpriteAnim_Draw(self->sprite.p);
    if ((unsigned char)(g_kartInfoPanelEntries[self->kind].name >= 0) == 1)
        FKDrawText(self,&self->name,0xE0,0x20,0x20);
    for (int i=0;i<3;++i) {
        if ((unsigned char)(g_kartInfoPanelEntries[self->kind].text[i] >= 0) == 1) {
            FKDrawWhiteText(self,&self->subs[i]);
        }
    }
}

extern "C" {

void KartInfoPanel_SetAlpha(KartInfoPanel *self, float v) {
    self->sprite->alpha = v;
    self->alpha = v;
}

static inline void SetChildPos(Sprite *child, float x, float y) {
    child->x = x;
    child->y = y;
}

void KartInfoPanel_SetPos(KartInfoPanel *self, float x, float y) {
    self->x = x;
    self->y = y;
    SetChildPos(self->sprite.p, self->x, self->y);
}
}

extern "C" {

extern int Item_GetDescriptorField8(int item);
extern int Item_GetDescriptorFieldC(int item);
extern int Item_GetDescriptorField0(int item, int variant);
extern void Sprite_SetAnimParam(Sprite *sprite, short id, short value);
extern const char *Item_GetLocalizedName(int item);
extern const char *Item_GetLocalizedAsset(int id, int variant);

void ItemInfoPanel_SetItem(KartInfoPanel *self, int item, unsigned char loadText)
{
    short v;
    int a;
    int i;

    v = Item_GetDescriptorField8(item);
    if (v >= 0) {
        a = v + 0x17A3;
        Sprite_SetAnimParam(self->sprite.p, self->params[0], a);
        self->params[0] = a;
    }
    v = Item_GetDescriptorFieldC(item);
    if (v >= 0) {
        a = v + 0x1E1D;
        Sprite_SetAnimParam(self->sprite.p, self->params[1], a);
        self->params[1] = a;
    }
    if (Item_GetDescriptorField0(item, 0) >= 0) {
        a = (short)Item_GetDescriptorField0(item, 0);
        Sprite_SetAnimParam(self->sprite.p, self->params[2], a);
        self->params[2] = a;
    }
    if (loadText) {
        self->name.text = Item_GetLocalizedName(item);
        for (i = 0; i < 3; i++) {
            self->subs[i].text = Item_GetLocalizedAsset(item, i);
        }
    }
}
}

extern "C" {

void KartInfoPanel_SetLayer(KartInfoPanel *self, int v) {
    self->layer = v;
}

void KartInfoPanel_SetLayerAndSprite(KartInfoPanel *self, int v) {
    self->layer = v;
    self->sprite->layer = self->layer;
}
}

/* Output of SpriteAnim_Sample; only the leading position is read here. */
extern "C" {
extern const float lbl_806DA198, lbl_806DA19C;
float SpriteAnim_GetTime(Sprite *);
float SpriteAnim_GetLength(Sprite *);
void Sprite_SetAnimTime(Sprite *, float);
unsigned char SpriteAnim_Sample(Sprite *, int, SpriteNodeInfo *);
wchar_t *wmemset(wchar_t *, wchar_t, unsigned long);
}

static unsigned char HasText(short v) { return v >= 0; }


KartInfoPanel::KartInfoPanel(int k) : kind(k), sprite(new Sprite(g_kartInfoPanelEntries[k].res, 1, 0))
{
    int t;
    int i;
    SpriteNodeInfo pos;
    Sprite *spr;

    params[0] = g_kartInfoPanelEntries[kind].v[0];
    params[1] = g_kartInfoPanelEntries[kind].v[1];
    params[2] = g_kartInfoPanelEntries[kind].v[2];
    layer = 7;
    sprite->SetLayer(layer);
    x = lbl_806DA19C;
    y = lbl_806DA19C;
    sprite->SetPos(x, y);
    sprite->SetAlpha(lbl_806DA198);
    alpha = lbl_806DA198;
    t = SpriteAnim_GetTime(sprite.p);
    spr = sprite.p;
    Sprite_SetAnimTime(spr, SpriteAnim_GetLength(spr));
    wmemset(name.buf, 0, 0x21);
    if (HasText(g_kartInfoPanelEntries[kind].name) == 1) {
        if (SpriteAnim_Sample(sprite.p, g_kartInfoPanelEntries[kind].name, &pos) == 1) {
            name.x = pos.x;
            name.y = pos.y;
        }
    }
    for (i = 0; i < 3; i++) {
        wmemset(subs[i].buf, 0, 0x21);
        if (HasText(g_kartInfoPanelEntries[kind].text[i]) == 1) {
            if (SpriteAnim_Sample(sprite.p, g_kartInfoPanelEntries[kind].text[i], &pos) == 1) {
                subs[i].x = pos.x;
                subs[i].y = pos.y;
            }
        }
    }
    Sprite_SetAnimParam(sprite.p, g_kartInfoPanelEntries[kind].name, 0x1ECD);
    for (int j = 0; j < 3; j++) {
        Sprite_SetAnimParam(sprite.p, g_kartInfoPanelEntries[kind].text[j], 0x1ECD);
    }
    Sprite_SetAnimTime(sprite.p, t);
}

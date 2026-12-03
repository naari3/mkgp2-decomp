/* Output of SpriteAnim_Sample; only the leading position is read here. */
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
extern "C" {
extern KartInfoEntry g_kartInfoPanelEntries[];
extern const float lbl_806DA198, lbl_806DA19C;
float SpriteAnim_GetTime(Sprite *);
float SpriteAnim_GetLength(Sprite *);
void Sprite_SetAnimTime(Sprite *, float);
unsigned char SpriteAnim_Sample(Sprite *, int, SpriteNodeInfo *);
void Sprite_SetAnimParam(Sprite *, int, int);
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

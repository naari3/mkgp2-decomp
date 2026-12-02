/*
 * 0x8020AF08..0x8020B4F8: item showcase (spinning item model / shell
 * effect with a sparkle animation set) shown on the item get screen.
 */

#include "game/types/size_t.h"
void *operator new(size_t size);
void operator delete(void *p) throw();

#include "game/types/ShowModel.h"

#include "game/types/ShowShellA.h"

#include "game/types/ShowShellB.h"

#include "game/types/ShowAnim.h"

struct ShowAnimSet {
    char a[0x18C];
    char b[0x4D0 - 0x18C];
    char c[0x6B8 - 0x4D0];
};

#include "game/types/ShowXform.h"

extern "C" {
extern int g_humanPlayerCount;
extern const struct ShowAnimSet lbl_803C2E50;
extern const float lbl_806DAC08;
extern const float lbl_806DAC0C;
extern const float lbl_806DAC10;
extern const float lbl_806DAC14;
extern const float lbl_806DAC18;
extern const float lbl_806DAC1C;
extern const float lbl_806DAC20;
extern const float lbl_806DAC30;
extern const float lbl_806DAC34;
extern const float lbl_806DAC38;
extern const float lbl_806DAC3C;

void SpriteHandle_DrawAllLayersThunk2(void);
void ReleaseResource(int res);
void PreloadResource(int res);
void *ItemRes_LookupByKey_Thunk(int key);
void Draw2D_SpriteScaledAlpha(int a, float x, float y, float sx, float sy, float alpha, int res, int b);
void clCSModel_SetAlpha(ShowModel *m, float alpha);
void clCSModel_SetColor(ShowModel *m, float r, float g, float b, float alpha);
void clCSModel_SetRotation(ShowModel *m, float x, float y, float z);
void clCSModel_SetScale(ShowModel *m, float x, float y, float z);
void clCSModel_SetPos(ShowModel *m, float x, float y, float z);
void clCSModel_SetScreenPos(ShowModel *m, float x, float y);
void clCSModel_SetScreenScale(ShowModel *m, float a, float b);
void PreviewModel_RenderLayer(int layer);
void PreviewModel_RenderAll(void);
void PreviewModel_Queue(ShowModel *m, int layer);
void PreviewModel_FreeLists(void);
void PreviewModel_InitLists(void);
ShowXform *Item_GetDisplayXform(void);
void ItemTrio_SetAlpha(ShowShellA *s, float alpha);
void ItemTrio_Queue(ShowShellA *s);
void ItemTrio_Update(ShowShellA *s);
void PumpPair_SetAlpha(ShowShellB *s, float alpha);
void PumpPair_Queue(ShowShellB *s);
void PumpPair_Update(ShowShellB *s);
void CSAnim_DrawTrack(ShowAnim *a, int layer, int frame);
void clCSAnim_update(ShowAnim *a, float x, float y, float alpha);
void CSAnim_ResetTrack(ShowAnim *a, int frame);
void CSAnim_PlayTrack(ShowAnim *a, int frame);
void CSAnim_Append(ShowAnim *a, ShowAnim *next);
}

#include "game/types/ItemShowcase.h"

ItemShowcase::~ItemShowcase() {
    if (model != 0) {
        delete model;
    }
    if (shellA != 0) {
        delete shellA;
    }
    if (shellB != 0) {
        delete shellB;
    }
    PreviewModel_FreeLists();
    if (loaded) {
        ReleaseResource(0xBFF);
    }
    ReleaseResource(0x96A);
    if (anim != 0) {
        delete anim;
    }
}

void ItemShowcase::Draw() {
    if (timer != 0) {
        if (loaded) {
            SpriteHandle_DrawAllLayersThunk2();
        }
        if (model != 0) {
            PreviewModel_RenderLayer(7);
        }
        if (shellA != 0) {
            ItemTrio_Queue(shellA);
            PreviewModel_RenderLayer(7);
        }
        if (shellB != 0) {
            PumpPair_Queue(shellB);
            PreviewModel_RenderLayer(7);
        }
        PreviewModel_RenderAll();
        if (anim != 0) {
            CSAnim_DrawTrack(anim, 4, -1);
        }
        SpriteHandle_DrawAllLayersThunk2();
    }
}

int ItemShowcase::Update() {
    if (timer == 0) {
        return 1;
    }
    timer--;
    if (timer < 20.0f) {
        CSAnim_ResetTrack(anim, -1);
        glow -= 0.05f;
        if (glow < 0.0f) {
            glow = 0.0f;
        }
        alpha -= 0.05f;
        if (alpha < 0.0f) {
            alpha = 0.0f;
        }
    } else {
        glow += 0.05f;
        if (1.0f < glow) {
            glow = 1.0f;
        }
        alpha += 0.05f;
        if (1.0f < alpha) {
            alpha = 1.0f;
        }
    }
    if (loaded) {
        Draw2D_SpriteScaledAlpha(0, lbl_806DAC18, lbl_806DAC1C, lbl_806DAC20, lbl_806DAC20, glow, 0xBFF, 0);
    }
    if (model != 0) {
        clCSModel_SetAlpha(model, alpha);
        PreviewModel_Queue(model, 7);
    }
    if (shellA != 0) {
        ItemTrio_SetAlpha(shellA, alpha);
        ItemTrio_Update(shellA);
    }
    if (shellB != 0) {
        PumpPair_SetAlpha(shellB, alpha);
        PumpPair_Update(shellB);
    }
    if (anim != 0) {
        clCSAnim_update(anim, 0.0f, 0.0f, alpha);
    }
    return 0;
}

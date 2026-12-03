#pragma cplusplus on
#pragma push
#pragma use_lmw_stmw on
/*
 * 0x8020AF08..0x8020B4F8: item showcase (spinning item model / shell
 * effect with a sparkle animation set) shown on the item get screen.
 */

#include "game/types/size_t.h"
void *operator new(size_t size);
void operator delete(void *p) throw();

#include "game/types/clCSModel.h"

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
void clCSModel_SetAlpha(clCSModel *m, float alpha);
void clCSModel_SetColor(clCSModel *m, float r, float g, float b, float alpha);
void clCSModel_SetRotation(clCSModel *m, float x, float y, float z);
void clCSModel_SetScale(clCSModel *m, float x, float y, float z);
void clCSModel_SetPos(clCSModel *m, float x, float y, float z);
void clCSModel_SetScreenPos(clCSModel *m, float x, float y);
void clCSModel_SetScreenScale(clCSModel *m, float a, float b);
void PreviewModel_RenderLayer(int layer);
void PreviewModel_RenderAll(void);
void PreviewModel_Queue(clCSModel *m, int layer);
void PreviewModel_FreeLists(void);
void PreviewModel_InitLists(void);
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
#pragma pop
#pragma cplusplus reset
#ifdef __MWERKS__
#pragma cplusplus reset
#endif

#pragma cplusplus on
#pragma push
#pragma use_lmw_stmw on
/*
 * 0x8020AF08..0x8020B4F8: item showcase (spinning item model / shell
 * effect with a sparkle animation set) shown on the item get screen.
 */

void *operator new(size_t size);
void operator delete(void *p) throw();

extern "C" {
extern int g_humanPlayerCount;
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
void clCSModel_SetAlpha(clCSModel *m, float alpha);
void clCSModel_SetColor(clCSModel *m, float r, float g, float b, float alpha);
void clCSModel_SetRotation(clCSModel *m, float x, float y, float z);
void clCSModel_SetScale(clCSModel *m, float x, float y, float z);
void clCSModel_SetPos(clCSModel *m, float x, float y, float z);
void clCSModel_SetScreenPos(clCSModel *m, float x, float y);
void clCSModel_SetScreenScale(clCSModel *m, float a, float b);
void PreviewModel_RenderLayer(int layer);
void PreviewModel_RenderAll(void);
void PreviewModel_Queue(clCSModel *m, int layer);
void PreviewModel_FreeLists(void);
void PreviewModel_InitLists(void);
ShowXform *Item_GetDisplayXform(int item);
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

struct ShowAnimCommand {
    int op, frames;
    float x, y, sx, sy, angle, r, g, b, alpha;
};

/* Separate programs share the compiler-generated section base. */
static const ShowAnimCommand sparkleA[9] = {
    {1, 45, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f, 1.0f, 1.0f, 0.0f},
    {2, 10, 241.0f, 156.0f, 0.300000012f, 0.300000012f, -1.57079637f, 1.0f, 1.0f, 1.0f, 0.5f},
    {2, 5, 241.0f, 156.0f, 1.0f, 1.0f, -0.52359879f, 1.0f, 1.0f, 1.0f, 1.0f},
    {2, 15, 241.0f, 156.0f, 1.125f, 1.125f, 0.0f, 1.0f, 1.0f, 1.0f, 0.75f},
    {1, 10, 241.0f, 156.0f, 1.5f, 1.5f, 1.57079637f, 1.0f, 1.0f, 1.0f, 0.0f},
    {2, 10, 368.0f, 166.0f, 0.300000012f, 0.300000012f, -1.57079637f, 1.0f, 1.0f, 1.0f, 0.5f},
    {2, 5, 368.0f, 166.0f, 1.0f, 1.0f, -0.52359879f, 1.0f, 1.0f, 1.0f, 1.0f},
    {2, 15, 368.0f, 166.0f, 1.125f, 1.125f, 0.0f, 1.0f, 1.0f, 1.0f, 0.75f},
    {5, 0, 368.0f, 166.0f, 1.5f, 1.5f, 1.57079637f, 1.0f, 1.0f, 1.0f, 0.0f},
};

static const ShowAnimCommand sparkleB[19] = {
    {1, 55, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f, 1.0f, 1.0f, 0.0f},
    {2, 10, 438.0f, 60.0f, 0.300000012f, 0.300000012f, -1.57079637f, 1.0f, 1.0f, 1.0f, 0.5f},
    {2, 5, 438.0f, 60.0f, 1.0f, 1.0f, -0.52359879f, 1.0f, 1.0f, 1.0f, 1.0f},
    {2, 15, 438.0f, 60.0f, 1.125f, 1.125f, 0.0f, 1.0f, 1.0f, 1.0f, 0.75f},
    {1, 30, 438.0f, 60.0f, 1.5f, 1.5f, 1.57079637f, 1.0f, 1.0f, 1.0f, 0.0f},
    {0, 0, 0.0f, 0.0f, 0.0f, 0.0f, -1.57079637f, 1.0f, 1.0f, 1.0f, 0.5f},
    {2, 10, 350.0f, 100.0f, 0.300000012f, 0.300000012f, -1.57079637f, 1.0f, 1.0f, 1.0f, 0.5f},
    {2, 30, 350.0f, 100.0f, 1.0f, 1.0f, -0.52359879f, 1.0f, 1.0f, 1.0f, 1.0f},
    {1, 20, 350.0f, 100.0f, 2.0f, 2.0f, 1.57079637f, 1.0f, 1.0f, 1.0f, 0.0f},
    {2, 10, 360.0f, 166.0f, 0.300000012f, 0.300000012f, -1.57079637f, 1.0f, 1.0f, 1.0f, 0.5f},
    {2, 10, 360.0f, 166.0f, 1.0f, 1.0f, -0.52359879f, 1.0f, 1.0f, 1.0f, 1.0f},
    {1, 13, 360.0f, 166.0f, 2.0f, 2.0f, 1.57079637f, 1.0f, 1.0f, 1.0f, 0.0f},
    {2, 10, 278.0f, 60.0f, 0.300000012f, 0.300000012f, -1.57079637f, 1.0f, 1.0f, 1.0f, 0.5f},
    {2, 10, 278.0f, 60.0f, 1.0f, 1.0f, -0.52359879f, 1.0f, 1.0f, 1.0f, 1.0f},
    {1, 3, 278.0f, 60.0f, 2.0f, 2.0f, 1.57079637f, 1.0f, 1.0f, 1.0f, 0.0f},
    {2, 10, 368.0f, 166.0f, 0.300000012f, 0.300000012f, -1.57079637f, 1.0f, 1.0f, 1.0f, 0.5f},
    {2, 10, 368.0f, 166.0f, 1.0f, 1.0f, -0.52359879f, 1.0f, 1.0f, 1.0f, 1.0f},
    {1, 4, 368.0f, 166.0f, 2.0f, 2.0f, 1.57079637f, 1.0f, 1.0f, 1.0f, 0.0f},
    {3, 0, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f},
};

static const ShowAnimCommand sparkleC[11] = {
    {1, 65, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f, 1.0f, 1.0f, 0.0f},
    {2, 10, 241.0f, 130.0f, 0.300000012f, 0.300000012f, -1.57079637f, 1.0f, 1.0f, 1.0f, 0.5f},
    {2, 5, 241.0f, 130.0f, 1.0f, 1.0f, -0.52359879f, 1.0f, 1.0f, 1.0f, 1.0f},
    {2, 15, 241.0f, 130.0f, 1.125f, 1.125f, 0.0f, 1.0f, 1.0f, 1.0f, 0.75f},
    {1, 20, 241.0f, 130.0f, 1.5f, 1.5f, 1.57079637f, 1.0f, 1.0f, 1.0f, 0.0f},
    {0, 0, 0.0f, 0.0f, 0.0f, 0.0f, -1.57079637f, 1.0f, 1.0f, 1.0f, 0.5f},
    {1, 15, 241.0f, 130.0f, 1.5f, 1.5f, 1.57079637f, 1.0f, 1.0f, 1.0f, 0.0f},
    {2, 10, 270.0f, 176.0f, 0.300000012f, 0.300000012f, -1.57079637f, 1.0f, 1.0f, 1.0f, 0.5f},
    {2, 30, 270.0f, 176.0f, 1.0f, 1.0f, -0.52359879f, 1.0f, 1.0f, 1.0f, 1.0f},
    {1, 20, 270.0f, 176.0f, 2.0f, 2.0f, 1.57079637f, 1.0f, 1.0f, 1.0f, 0.0f},
    {3, 0, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f},
};

ItemShowcase::ItemShowcase(int t) {
    timer = 0;
    itemId = 0;
    model = 0;
    loaded = false;
    glow = lbl_806DAC10;
    alpha = lbl_806DAC10;
    shellA = 0;
    shellB = 0;
    anim = 0;
    itemId = g_humanPlayerCount;
    if (itemId <= 0) {
        return;
    }
    timer = t;
    glow = lbl_806DAC10;
    PreviewModel_InitLists();
    int id = itemId;
    if (id == 0x9B) {
        shellA = new ShowShellA(7, lbl_806DAC18, lbl_806DAC30, lbl_806DAC34);
        ItemTrio_SetAlpha(shellA, alpha);
    } else if (id == 0x9D) {
        shellB = new ShowShellB(7, lbl_806DAC18, lbl_806DAC30, lbl_806DAC34);
        PumpPair_SetAlpha(shellB, alpha);
    } else {
        ShowXform *xf = Item_GetDisplayXform(id);
        model = new clCSModel(ItemRes_LookupByKey_Thunk(itemId), 1);
        clCSModel_SetScreenScale(model, lbl_806DAC10, lbl_806DAC14);
        clCSModel_SetScreenPos(model, lbl_806DAC18, lbl_806DAC30);
        clCSModel_SetPos(model, lbl_806DAC34 * xf->pos[0], lbl_806DAC34 * xf->pos[1], lbl_806DAC34 * xf->pos[2]);
        clCSModel_SetRotation(model, lbl_806DAC38 * xf->rot[0], lbl_806DAC38 * xf->rot[1], lbl_806DAC38 * xf->rot[2]);
        float s = lbl_806DAC34 * xf->scale;
        clCSModel_SetScale(model, s, s, s);
        if (itemId == 0x81) {
            clCSModel_SetColor(model, lbl_806DAC3C, lbl_806DAC3C, lbl_806DAC3C, alpha);
        } else {
            clCSModel_SetAlpha(model, alpha);
        }
    }
    PreloadResource(0xBFF);
    loaded = true;
    PreloadResource(0x96A);
    anim = new ShowAnim(0x96A, 0, 1, sparkleA, 0);
    CSAnim_Append(anim, new ShowAnim(0x96A, 0, 1, sparkleB, 0));
    CSAnim_Append(anim, new ShowAnim(0x96A, 0, 1, sparkleC, 0));
    CSAnim_PlayTrack(anim, -1);
}
#pragma pop
#pragma cplusplus reset
#ifdef __MWERKS__
#pragma cplusplus reset
#endif


#ifndef GAME_CLMRRFACE_H
#define GAME_CLMRRFACE_H
#include "game/FlowScene.h"

#include "game/types/clFaceEffect.h"
struct RivalPathEntry {
    int field00, id;
    char pad08[0x88];
    KartDriver *kart;
};
struct RivalPath;
struct clMrrFace {
    virtual ~clMrrFace();
    KartDriver *render;
    int layer;
    unsigned char active;
    float x, y, scale;
    unsigned char flip;
    int resource, alias, variant, texture;
    struct clMrrCaution *caution; /* pulsing warning over the face (ItemPanel_DrawCaution) */
    VObject *field34;
    struct clMrrItem *item;       /* the item the rival holds */
    clFaceEffect *mark;
    clMrrFace(KartDriver *, int);
};
struct RivalPosition { float x, y, z; };
#include "game/types/RivalWaypoint.h"
extern "C" {
int Path_GetTotalCount(RivalPath *);
RivalWaypoint *Path_GetWaypointPtr(RivalPath *, int);
int Waypoint_FindNearest(RivalPath *, int, float, float, float, float);
void *GetPlayerCarObject();
float *CarObject_GetTransformMatrix(void *);
KartDriver *CarObject_GetRenderObj(void *);
float *KartDriver_GetKartRootMtx(KartDriver *);
extern const float lbl_806DBE80, lbl_806DBE84, lbl_806DBE88;
extern const float lbl_806DBE8C, lbl_806DBE90, lbl_806DBE98;
extern const float lbl_806DBE9C, lbl_806DBEA0, lbl_806DBEA4;
extern int g_countdownPhase, g_gameMode, g_roundIndex, g_cupId;
extern const float lbl_806DBE60, lbl_806DBE64;
#include "game/types/tween_set_order.h"
void Tween_Set(clCounterInterface *, int, float, float);
float Tween_GetValue(clCounterInterface *);
void ReleaseResource(int);
int Item_GetResourceId(int);
void *GetEnemyParam();
int *AI_GetItemList(void *, int, int, int, int);
}
extern "C" {
RivalPathEntry *PathManager_GetEntrySubStruct(RivalPath *, int);
int GetDisplayBufferIndex();
unsigned char FaceEffect_GetRes(int *, int *, int *, int, int, unsigned char);
unsigned char FaceEffect_GetSlotRes(int *, int *, int *, int, int);
int FaceEffect_GetNameRes(int, int, int);
unsigned char FaceEffect_IsEmblemId__Fi(int);
extern const float lbl_806DBE94;
}
inline clMrrFace::clMrrFace(KartDriver *render_, int layer_) :
    render(render_), layer(layer_), active(0),
    x(lbl_806DBE64), y(lbl_806DBE64), scale(lbl_806DBE94),
    caution(0), field34(0), item(0) {
    mark = new clFaceEffect(render_, layer_);
    variant = render_->slot;
    if (g_gameMode == 0) {
        if (!FaceEffect_GetRes(&alias, &resource, &texture, variant, render_->chara, 0)) {
            resource = FaceEffect_GetNameRes(6, render_->chara, 0);
        }
    } else if (g_gameMode == 2) {
        if (!FaceEffect_GetSlotRes(&alias, &resource, &texture, variant, render_->chara)) {
            resource = FaceEffect_GetNameRes(6, render_->chara, 0);
        }
    }
    flip = FaceEffect_IsEmblemId__Fi(resource);
}
#endif

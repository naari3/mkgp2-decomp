#ifndef GAME_CLMRRFACE_H
#define GAME_CLMRRFACE_H
#include "game/FlowScene.h"

struct RivalRender {
    char pad000[0x1e8];
    int active;
    char pad1ec[8];
    int slot, character;
    char pad1fc[0x40];
    int lap;
};
struct RivalPathEntry {
    int field00, id;
    char pad08[0x88];
    RivalRender *kart;
};
struct RivalPath;
/* The face mark (FaceEffect.cpp), seen whole. */
struct clFaceEffect {
    char opaque[0x60];
    clFaceEffect(RivalRender *, int);
};
struct clMrrFace {
    virtual ~clMrrFace();
    RivalRender *render;
    int layer;
    unsigned char active;
    float x, y, scale;
    unsigned char flip;
    int resource, alias, variant, texture;
    VObject *field30, *field34;
    VObject *item;  /* clMrrItem */
    VObject *mark;  /* clFaceEffect */
    clMrrFace(RivalRender *, int);
};
struct RivalPosition { float x, y, z; };
struct RivalWaypoint { int flags; float x, y, z; };
extern "C" {
int Path_GetTotalCount(RivalPath *);
RivalWaypoint *Path_GetWaypointPtr(RivalPath *, int);
int Waypoint_FindNearest(RivalPath *, int, float, float, float, float);
void *GetPlayerCarObject();
float *CarObject_GetTransformMatrix(void *);
RivalRender *CarObject_GetRenderObj(void *);
float *KartDriver_GetKartRootMtx(RivalRender *);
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
inline clMrrFace::clMrrFace(RivalRender *render_, int layer_) :
    render(render_), layer(layer_), active(0),
    x(lbl_806DBE64), y(lbl_806DBE64), scale(lbl_806DBE94),
    field30(0), field34(0), item(0) {
    mark = (VObject *)new clFaceEffect(render_, layer_);
    variant = render_->slot;
    if (g_gameMode == 0) {
        if (!FaceEffect_GetRes(&alias, &resource, &texture, variant, render_->character, 0)) {
            resource = FaceEffect_GetNameRes(6, render_->character, 0);
        }
    } else if (g_gameMode == 2) {
        if (!FaceEffect_GetSlotRes(&alias, &resource, &texture, variant, render_->character)) {
            resource = FaceEffect_GetNameRes(6, render_->character, 0);
        }
    }
    flip = FaceEffect_IsEmblemId__Fi(resource);
}
#endif

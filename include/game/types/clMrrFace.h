#ifndef GAME_CLMRRFACE_H
#define GAME_CLMRRFACE_H
#include "game/types/VObject.h"
#include "game/FlowScene.h"
#include "game/clEnemyParam.h"
#include "game/GameIds.h"

#include "game/types/clFaceEffect.h"
#include "game/types/PathEntry.h"
struct PathManager;
struct clMrrFace {
    virtual ~clMrrFace();
    KartDriver *render;
    int layer;
    unsigned char active;
    float x, y, scale;
    unsigned char flip;
    int resource, photo, variant, texture;
    struct clMrrCaution *caution; /* pulsing warning over the face (DrawCaution) */
    VObject *unusedObject;
    struct clMrrItem *item;       /* the item the rival holds */
    clFaceEffect *mark;
    clMrrFace(KartDriver *, int);
    void DrawItemPanel();
    void DrawCaution(float x, float y, float scale);
    void DrawPanelItem(float x, float y, float scale);
};
struct RivalPosition { float x, y, z; };
#include "game/types/PathCursor.h"
extern "C" {
#include "game/clGame.h"
#include "game/KartItem.h"
int ReleaseResource(int id);
int Item_GetResourceId(int itemDestId);

int GetDisplayBufferIndex(void);
#include "game/FaceEffect.h"
}
inline clMrrFace::clMrrFace(KartDriver *render_, int layer_) :
    render(render_), layer(layer_), active(0),
    x(0.0f), y(0.0f), scale(0.4f),
    caution(0), unusedObject(0), item(0) {
    mark = new clFaceEffect(render_, layer_);
    variant = render_->slot;
    if (g_gameMode == GAMEMODE_GP) {
        if (!FaceEffect_GetRes(&photo, &resource, &texture, variant, render_->chara, 0)) {
            resource = FaceEffect_GetNameRes(6, render_->chara, 0);
        }
    } else if (g_gameMode == GAMEMODE_VS) {
        if (!FaceEffect_GetSlotRes(&photo, &resource, &texture, variant, render_->chara)) {
            resource = FaceEffect_GetNameRes(6, render_->chara, 0);
        }
    }
    flip = FaceEffect_IsEmblemId(resource);
}
#endif

#ifndef GAME_CLMRRFACE_H
#define GAME_CLMRRFACE_H

#include "game/types/VObject.h"
#include "game/GameIds.h"
#include "game/types/clFaceEffect.h"
#include "game/types/PathEntry.h"
#include "game/clGame.h"
#include "game/KartItem.h"
#include "game/FaceEffect.h"

struct clMrrFace {
    virtual ~clMrrFace();
    KartDriver *kart;
    int layer;
    unsigned char active;
    float x, y, scale;
    unsigned char isWig; /* face is a wig (FaceEffect_IsEmblemId) */
    int face, photo, slot, frame; /* pictures: the driver's face or headgear, the NamCam photo, the frame round it (-1: none) */
    struct clMrrCaution *caution; /* pulsing warning over the face (DrawCaution) */
    VObject *unusedObject;
    struct clMrrItem *item;       /* the item the rival holds */
    clFaceEffect *mark;
    clMrrFace(KartDriver *, int);
    void DrawItemPanel();
    void DrawCaution(float x, float y, float scale);
    void DrawPanelMark(unsigned char enabled, float x, float y, float scale);
    void DrawPanelItem(float x, float y, float scale);
};
struct RivalPosition { float x, y, z; };

inline clMrrFace::clMrrFace(KartDriver *kart_, int layer_) :
    kart(kart_), layer(layer_), active(0),
    x(0.0f), y(0.0f), scale(0.4f),
    caution(0), unusedObject(0), item(0) {
    mark = new clFaceEffect(kart_, layer_);
    slot = kart_->slot;
    if (g_gameMode == GAMEMODE_GP) {
        if (!FaceEffect_GetRes(&photo, &face, &frame, slot, kart_->chara, 0)) {
            face = FaceEffect_GetNameRes(6, kart_->chara, 0);
        }
    } else if (g_gameMode == GAMEMODE_VS) {
        if (!FaceEffect_GetSlotRes(&photo, &face, &frame, slot, kart_->chara)) {
            face = FaceEffect_GetNameRes(6, kart_->chara, 0);
        }
    }
    isWig = FaceEffect_IsEmblemId(face);
}
#endif

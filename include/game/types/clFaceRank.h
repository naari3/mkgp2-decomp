#ifndef GAME_TYPES_CLFACERANK_H
#define GAME_TYPES_CLFACERANK_H

#include "game/types/Vec2.h"
#include "game/ResourceTable.h"
#include "game/types/clFaceEffect.h"
#include "game/clGame.h"
#include "game/FaceEffect.h"
#include "game/Sci2CardRW.h"
#include "game/SpriteHandle.h"

/* clFaceRank and the helpers of the face-rank display (types/clFRnkDisp.h). */
/* clFaceRank has no base class; the first virtual declaration fixes its
 * vptr. */
class clFaceRank {
public:
    virtual ~clFaceRank();
    unsigned char hidden;
    KartDriver *kart;
    int layer;
    int sprites[4];
    float x, y;
    int slot;
    int face;    /* the driver's face or headgear */
    int isWig;   /* face is a wig (FaceEffect_IsEmblemId); set with a photo only */
    int frame, photo;  /* pictures; photo -1: none */
    float scale;
    clFaceRank(KartDriver *, int);
    void Draw();
    void HideFaceRank();
    void SetPos(float px, float py) { x = px; y = py; }
};
extern "C" {
extern const Vec2 g_faceRankHudPos[2];
/* The face-rank code passes the corner alpha and the active flag as ints;
 * SpriteHandle.h gives these forms only under its macros, which the
 * includers of this header do not all set. */
}
#endif

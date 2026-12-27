#ifndef GAME_KARTCHOICEOWNERPRIVATE_H
#define GAME_KARTCHOICEOWNERPRIVATE_H
#include "game/FlowScene.h"

/* clFaceRank and the helpers of the face-rank display (types/clFRnkDisp.h). */
#include "game/types/clFaceEffect.h"
struct clFRnkDisp;
/* clFaceRank has no base class; the first virtual declaration fixes its vptr. */
class clFaceRank {
public:
    virtual ~clFaceRank();
    unsigned char hidden;
    KartDriver *render;
    int layer;
    int sprites[4];
    float x, y;
    int variant, resource, value, texture, photo;
    float scale;
    clFaceRank(KartDriver *, int);
};
extern "C" {
extern const float g_faceIconScaleX, g_faceIconScaleY;
extern const float g_faceRankHudPos[2][2];
/* The face-rank code passes the corner alpha and the active flag as ints;
 * SpriteHandle.h gives these forms only under its macros, which the
 * includers of this header do not all set. */
unsigned char PreloadResource(int id);
void SpriteHandle_Destroy(int);
void SpriteHandle_SetActiveFlag(int, int);
void SpriteHandle_RecomputeCull(int);
void SpriteHandle_SetCornerAlpha(int, int);
void SpriteHandle_SetPos(int, float, float);
void SpriteHandle_SetScale(int, float, float);
#include "game/clGame.h"
#include "game/FaceEffect.h"
#include "game/BootDispatcher.h"
#include "game/Sci2CardRW.h"
#include "game/KartVariantBindings.h"
void clFRnkDisp_UpdateReaction(clFRnkDisp *);
void clFaceRank_Draw(clFaceRank *);
}
#endif

#ifndef GAME_KARTCHOICEOWNERPRIVATE_H
#define GAME_KARTCHOICEOWNERPRIVATE_H

#include "game/types/Vec2.h"
#include "game/ResourceTable.h"
#include "game/FlowScene.h"
#include "game/types/clFaceEffect.h"
#include "game/clGame.h"
#include "game/FaceEffect.h"
#include "game/BootDispatcher.h"
#include "game/Sci2CardRW.h"
#include "game/KartVariantBindings.h"

/* clFaceRank and the helpers of the face-rank display (types/clFRnkDisp.h). */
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
    void Draw();
    void HideFaceRank();
};
extern "C" {
extern const Vec2 g_faceRankHudPos[2];
/* The face-rank code passes the corner alpha and the active flag as ints;
 * SpriteHandle.h gives these forms only under its macros, which the
 * includers of this header do not all set. */
#include "game/SpriteHandle.h"
}
#endif

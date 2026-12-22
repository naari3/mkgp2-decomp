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
    int variant, resource, value, texture, alias;
    float scale;
    clFaceRank(KartDriver *, int);
};
extern "C" {
extern const float g_faceIconScaleX, g_faceIconScaleY;
extern const float lbl_806DB970[2], lbl_806DB978, lbl_806DB97C;
extern const float g_kartChoicePos[2][2];
extern int g_gameMode, g_countdownPhase;
void PreloadResource(int);
void ResCtrl_Clear(ResCtrl *);
int SpriteHandle_CreateDefault(ResCtrl *, int);
void SpriteHandle_Destroy(int);
void SpriteHandle_SetActiveFlag(int, int);
void SpriteHandle_RecomputeCull(int);
void SpriteHandle_SetCornerAlpha(int, int);
void SpriteHandle_SetPos(int, float, float);
void SpriteHandle_SetScale(int, float, float);
unsigned char ServiceEnable_Get();
unsigned char ServiceValue_Get();
unsigned char Sci2Card_IsCardInReader();
void *GetPlayerCarObject();
KartDriver *CarObject_GetRenderObj(void *);
unsigned char FaceEffect_GetRes(int *, int *, int *, int, int, unsigned char);
unsigned char FaceEffect_IsEmblemId__Fi(int);
int FaceEffect_GetEmblemRes(int);
int FaceEffect_GetNameRes(int, int, int);
int KartSlot_GetHitFaceVariant(KartDriver *);
void KartChoiceOwner_UpdateChoice(clFRnkDisp *);
void ChoiceChild_Draw(clFaceRank *);
}
#endif

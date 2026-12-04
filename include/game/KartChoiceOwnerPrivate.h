#ifndef GAME_KARTCHOICEOWNERPRIVATE_H
#define GAME_KARTCHOICEOWNERPRIVATE_H
#include "game/FlowScene.h"

/* Private, target-observed views for 0x8023B318..0x8023C394 only. */
struct ChoiceStatus { char pad00[0x10]; unsigned long long bits; };
struct ChoiceRender {
    char pad000[0x1f4];
    int variant, character;
    char pad1fc[0x40];
    int unavailable;
    char pad240[0xc4];
    ChoiceStatus *status;
};
struct ChoiceOther : VObject {
    int field04, pad_08;
    float x, y, scale;
    char pad18[0x48];
    ChoiceOther(ChoiceRender *, int);
    virtual ~ChoiceOther();
};
/* clFaceRank has no base class; the first virtual declaration fixes its vptr. */
class clFaceRank {
public:
    virtual ~clFaceRank();
    unsigned char hidden;
    ChoiceRender *render;
    int layer;
    int sprites[4];
    float x, y;
    int variant, resource, value, texture, alias;
    float scale;
    clFaceRank(ChoiceRender *, int);
};
struct ChoiceRoot {
    virtual void _key();
    int countdown;
    ChoiceRoot() : countdown(-1) {}
    ~ChoiceRoot() {}
};
struct KartChoiceOwner : ChoiceRoot {
    int layer, phase, choice;
    clFaceRank *child;
    ChoiceOther *other;
    VHolder<clFloatCounter> fade, scale;
    ChoiceRender *render;
    int state, selected;
    float x, y, vx, vy;
    KartChoiceOwner(int);
    ~KartChoiceOwner();
    virtual void _key2();
};
extern "C" {
extern const float lbl_806DB980, lbl_806DB984, lbl_806DB988, lbl_806DB98C;
extern const float lbl_806DB990, lbl_806DB994, lbl_806DB998, lbl_806DB99C;
extern const float lbl_806D6DE4, lbl_806D6DE8;
extern const float lbl_806DB970[2], lbl_806DB978, lbl_806DB97C;
extern const float lbl_803DC318[2][2];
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
void Dummy__12clFaceEffectFv(ChoiceOther *, int);
void Update__12clFaceEffectFUc(ChoiceOther *, int);
unsigned char ServiceEnable_Get();
unsigned char ServiceValue_Get();
unsigned char Sci2Card_IsCardInReader();
void *GetPlayerCarObject();
ChoiceRender *CarObject_GetRenderObj(void *);
unsigned char FaceEffect_GetRes(int *, int *, int *, int, int, unsigned char);
unsigned char FaceEffect_IsEmblemId__Fi(int);
int FaceEffect_GetEmblemRes(int);
int FaceEffect_GetNameRes(int, int, int);
int KartSlot_GetHitFaceVariant(ChoiceRender *);
void Hide__12clFaceEffectFv(ChoiceOther *);
void SetMode__12clFaceEffectFi(ChoiceOther *, int);
void Force__12clFaceEffectFi(ChoiceOther *, int);
void Request__12clFaceEffectFi(ChoiceOther *, int);
unsigned char IsIdle__12clFaceEffectFv(ChoiceOther *);
void FadeOut__12clFaceEffectFv(ChoiceOther *);
void KartChoiceOwner_UpdateChoice(KartChoiceOwner *);
void ChoiceChild_Draw(clFaceRank *);
}
#endif

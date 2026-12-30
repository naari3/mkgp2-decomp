#ifndef GAME_TYPES_KPPLAYERKART_H
#define GAME_TYPES_KPPLAYERKART_H

#include "game/types/Vec.h"
#include "game/types/KartAnimId.h"

struct clNormal3D;
struct KartTireFX;
struct HSD_JObj;

/* The player's kart and driver in the Koopa challenge (clCGameKP), which
 * hold and throw the shells (KPPlayerKart.cpp:
 * the constructor, Update, Draw, the animation requests, Clear and the
 * destructor). The models come from GetKartModelNameEntry and
 * GetCharacterDataEntry. */
typedef struct KPPlayerKart KPPlayerKart;
struct KPPlayerKart {
    /* 0x000 */ struct clNormal3D *kart;
    /* 0x004 */ struct KartTireFX *tireFx;
    /* 0x008 */ struct clNormal3D *body;    /* the driver: chara->body, drawn after the kart */
    /* 0x00C */ struct clNormal3D *pose;    /* skeleton (bone_model) that takes the animation, copied to body */
    /* 0x010 */ struct clNormal3D *blendPose; /* a second one (bone_b_model), to blend two animations */
    /* 0x014 */ struct clNormal3D *anims[KARTANIM_COUNT]; /* chara->anims: the animations, indexed by a KartAnimId */
    /* 0x0D8 */ int unkD8;                  /* 0 at Clear; nothing reads it */
    /* 0x0DC */ Vec vel;
    /* 0x0E8 */ int characterId;
    /* 0x0EC */ int animCur;                /* KartAnimId the request blends from */
    /* 0x0F0 */ int animNext;               /* KartAnimId: the animation requests set it, 0 = steering only */
    /* 0x0F4 */ int animBase;               /* KartHoldPose: HOLDPOSE_PA while a shell is held */
    /* 0x0F8 */ float steer;
    /* 0x0FC */ float lean;
    /* 0x100 */ float leanBlend;
    /* 0x104 */ int leanSet;
    /* 0x108 */ float frame;
    /* 0x10C */ float speed;                /* g_kartAnim*Speed */
    /* 0x110 */ float frameEnd;             /* g_kartAnim*FrameEnd */
    /* 0x114 */ float inBlend;
    /* 0x118 */ float inBlendStep;          /* g_kartAnim*BlendIn */
    /* 0x11C */ float outBlend;
    /* 0x120 */ float outBlendStep;         /* g_kartAnim*BlendOut */
    /* 0x124 */ struct clNormal3D *attach;  /* Peach's pony.dat */
    /* 0x128 */ struct HSD_JObj *attachJoint; /* chara_peach_pony_null_joint */
    /* 0x12C */ struct HSD_JObj *engine;    /* bobbed by Update */
    /* 0x130 */ struct HSD_JObj *cartBody;
    /* 0x134 */ float bobAmp;
    /* 0x138 */ float bobPhase;
    /* 0x13C */ float engineY;              /* rest heights of engine and cartBody */
    /* 0x140 */ float bodyY;
    /* 0x144 */ struct HSD_JObj *tireFL;
    /* 0x148 */ struct HSD_JObj *tireFR;
    /* 0x14C */ struct HSD_JObj *tireRL;
    /* 0x150 */ struct HSD_JObj *tireRR;
    /* 0x154 */ int handPose;               /* HANDPOSE_*: the hand Update shows; starts as CharacterData::handPose */
    /* 0x158 */ struct HSD_JObj *handGoo;
    /* 0x15C */ struct HSD_JObj *handPa;
    /* 0x160 */ struct HSD_JObj *handFin;
    /* 0x164 */ struct HSD_JObj *rHandNull;
    KPPlayerKart(int id, float (*follow)[4]); /* follow: the matrix the models follow */
    ~KPPlayerKart();
    void Draw();
    int Update(float target);
    void PlayResultPose();
    void PlayItemHandle(float leanFrame);
    void Lean();
    void BlendAnim(float leanFrame);
    void DriveLeanBetween(float leanFrame);
    void ShowHandPose();
    void TickAttach();
    int AnimDropShell();
    unsigned char AnimThrowShell();
    unsigned char AnimHoldShell();
    int AnimShellHit();
    int AnimJump();
    int AnimFireballHit();
    void StartPose();
    void Clear();
    void SetAnim(int anim);
    void ShowHand(HSD_JObj *hand);
    void HideHand(HSD_JObj *hand);
    void DriveLean(int set);
    void StartAnim(int anim, const float &speed, const float &inStep, const float &outStep, const float &end);
    void PlayJumpAnim(int anim);
};

typedef char KPPlayerKart_size_check[sizeof(KPPlayerKart) == 0x168 ? 1 : -1];

#endif /* GAME_TYPES_KPPLAYERKART_H */

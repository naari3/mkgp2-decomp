#ifndef GAME_BANANATRIPLEDISPATCH_PRIVATE_H
#define GAME_BANANATRIPLEDISPATCH_PRIVATE_H

#include "game/types/ItemObject.h"
#include "game/types/ItemWorkCommon.h"
typedef struct BananaState {
    unsigned char matrixEnabled, pad1[2], variant;
    unsigned int timer, timer8, timerC, timer10;
    float height, lift;
    unsigned char pad1c[0x34-0x1c];
    Vec delta;
    unsigned char pad40[12];
    ItemObject *effect;
    unsigned char pad50[0x90-0x50];
    unsigned char active;
} BananaState;
extern unsigned char g_bananaTripleSpriteAnims[6];
extern char g_bananaTripleJointNames[][3][0x40];
extern const char g_bananaHitJointName[];
extern void Effect_SparkSprayCompound_Update(void);
extern void *DrawEffect_SpawnDirect(void (*)(void));
extern void SpriteSlot_InitNonLoop(void *, int);
extern void SpriteSlot_SetMatrixSourceEnabled_WithReseed(void *, int);
extern int Item_AdvanceTetherToJoint13(float, float, float, ItemObject *, float *);
extern int Item_OrbitAnchorKart(ItemObject *, Vec *, unsigned int, float, float);
extern void Matrix4_Identity(float [4][4]);
extern void Mtx44_Scale_Uniform(float, float [4][4], float [4][4]);
extern void Matrix4_PreMultiplyRotX(float, float [4][4], float [4][4]);
extern void Matrix4_PreMultiplyRotY(float, float [4][4], float [4][4]);
extern void Matrix4_PreMultiplyRotZ(float, float [4][4], float [4][4]);
#ifdef __MWERKS__
extern void Mtx44_Translate(float [4][4], float [4][4], Vec);
#else
/* The definition takes these structs by address; see docs/notes/port_abi.md. */
extern void Mtx44_Translate(float a0[4][4], float a1[4][4], Vec *);
static inline void Mtx44_Translate_ByValue(float a0[4][4], float a1[4][4], Vec a2) { Mtx44_Translate(a0, a1, &a2); }
#define Mtx44_Translate Mtx44_Translate_ByValue
#endif
extern void DbgScene_CopyMatrix3x4Transpose(void *, float [4][4]);
extern void SpriteSlot_TickAnim(void *);
extern void JointByName_GetWorldPosition(Vec *, void *, char *);
#ifdef __MWERKS__
extern void Effect_SparkSpray_PlaceChildren(ItemObject *, Vec, float, float);
#else
/* The definition takes these structs by address; see docs/notes/port_abi.md. */
extern void Effect_SparkSpray_PlaceChildren(ItemObject *, Vec *, float, float);
static inline void Effect_SparkSpray_PlaceChildren_ByValue(ItemObject *a0, Vec a1, float a2, float a3) { Effect_SparkSpray_PlaceChildren(a0, &a1, a2, a3); }
#define Effect_SparkSpray_PlaceChildren Effect_SparkSpray_PlaceChildren_ByValue
#endif

#endif

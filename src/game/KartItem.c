/* The kart driver's items and set-up, .text 0x8003DCD4..0x80045E20: the item
 * handlers and effect state, then KartDriver_InitFull's parts (item use,
 * reactions, joints, the per-frame item state machine, the constructor),
 * the destructor and the display block constructor. One unit: the parts
 * share one float literal pool (tools/float_pool_bounds.py).
 * auto_inline is off: the state machine calls the item handlers defined
 * above instead of inlining them. */
#pragma auto_inline off
/* The kart driver's C++ member objects (KartDriver_InitFull constructs
 * them) are declared first, so the C parts below find the tags defined. */
#pragma cplusplus on
/* Observed views only; external constructors own opaque allocation storage. */
struct KartDriver;
typedef struct KartDriver Driver; /* EffectBus.h and DriverTail.h name it Driver */
struct Accessory { unsigned char opaque[48]; Accessory(KartDriver*); };
struct EffectState { unsigned char opaque[40]; EffectState(KartDriver*); };
struct HUD28 { unsigned char pad00[8]; float x,y; unsigned char pad10[12]; HUD28(); };
struct HUD16 { unsigned char pad00[8]; float x,y; HUD16(); };
struct HUD12 { unsigned char opaque[12]; HUD12(); };
struct HUD36 { unsigned char opaque[36]; HUD36(); };
#include "game/types/Normal3D.h"
#include "game/types/EffectBus.h"
#include "game/types/TireFX.h"
#include "game/types/DriverTail.h"
#include "game/types/KartHelper.h"
#pragma cplusplus reset

/* ---- JObj_IsForwardDotBelowThreshold.c ---- */
#include "game/PathCursor.h"

extern float *Object_GetJObjLocalMatrix(void *obj);
extern const float lbl_806D2544;

typedef struct ForwardDotObj {
    void *obj;
    unsigned char pad_4[8];
    void *jobj;
} ForwardDotObj;

/* 0x8003DCD4: true if the XZ angle between the object's forward axis and
 * from->to is wider than the lbl_806D2544 cosine threshold. */
int JObj_IsForwardDotBelowThreshold(ForwardDotObj *o, Vec3 *from, Vec3 *to)
{
    float *m;
    Vec3 fwd;
    Vec3 dir;

    if (o->obj == 0 || o->jobj == 0) {
        m = 0;
    } else {
        m = Object_GetJObjLocalMatrix(o->obj);
    }
    fwd.x = m[2];
    fwd.y = 0.0f;
    fwd.z = m[10];
    dir.x = to->x - from->x;
    dir.y = 0.0f;
    dir.z = to->z - from->z;
    Vec3_Normalize(&fwd, &fwd);
    Vec3_Normalize(&dir, &dir);
    if (Vec3_Dot(&fwd, &dir) < lbl_806D2544) {
        return 1;
    }
    return 0;
}

/* ---- JObj_SetExpressionByIndex.c ---- */
/* JObj_SetExpressionByIndex @ 0x8003DDAC: show the face joint for the
 * requested expression and hide the other three. */

void JObj_Show(void *character, void *joint, unsigned int flags);
void JObj_Hide(void *character, void *joint, unsigned int flags);

typedef struct ExprObj {
    unsigned char pad0[0x1C];
    void *character;
    unsigned char pad20[0x140 - 0x20];
    void *face[4];
} ExprObj;

int JObj_SetExpressionByIndex(ExprObj *self, int index)
{
    if (self->character == 0) {
        return 0;
    }
    switch (index) {
    case 0:
        if (self->face[0]) JObj_Show(self->character, self->face[0], 0x10);
        if (self->face[1]) JObj_Hide(self->character, self->face[1], 0x10);
        if (self->face[2]) JObj_Hide(self->character, self->face[2], 0x10);
        if (self->face[3]) JObj_Hide(self->character, self->face[3], 0x10);
        break;
    case 1:
        if (self->face[0]) JObj_Hide(self->character, self->face[0], 0x10);
        if (self->face[1]) JObj_Show(self->character, self->face[1], 0x10);
        if (self->face[2]) JObj_Hide(self->character, self->face[2], 0x10);
        if (self->face[3]) JObj_Hide(self->character, self->face[3], 0x10);
        break;
    case 2:
        if (self->face[0]) JObj_Hide(self->character, self->face[0], 0x10);
        if (self->face[1]) JObj_Hide(self->character, self->face[1], 0x10);
        if (self->face[2]) JObj_Show(self->character, self->face[2], 0x10);
        if (self->face[3]) JObj_Hide(self->character, self->face[3], 0x10);
        break;
    default:
        if (self->face[0]) JObj_Hide(self->character, self->face[0], 0x10);
        if (self->face[1]) JObj_Hide(self->character, self->face[1], 0x10);
        if (self->face[2]) JObj_Hide(self->character, self->face[2], 0x10);
        if (self->face[3]) JObj_Show(self->character, self->face[3], 0x10);
        break;
    }
    return 1;
}

/* ---- AnimState_UpdateEquipped.c ---- */
/* AnimState_UpdateEquipped @ 0x8003DF8C: pose the equipped item on the
 * kart (with its draw-in spin) and fire it when the equip timer hits 30. */

typedef float Mtx[3][4];

#include "game/types/HSD_JObj.h"

#include "game/types/Vec3.h"

extern char lbl_806D2548[7];
extern char lbl_806D2550[5];
extern void __assert(const char *file, int line, const char *expr);
extern void HSD_JObjSetupMatrixSub(HSD_JObj *jobj);

static inline unsigned char HSD_JObjMtxIsDirty(HSD_JObj *jobj)
{
    unsigned char result;

    if (jobj == 0) {
        __assert(lbl_806D2548, 0x25D, lbl_806D2550);
    }
    result = 0;
    if (!(jobj->flags & 0x00800000) && (jobj->flags & 0x40)) {
        result = 1;
    }
    return result;
}

static inline void HSD_JObjSetupMatrix(HSD_JObj *jobj)
{
    if (jobj == 0) {
        return;
    }
    if (HSD_JObjMtxIsDirty(jobj)) {
        HSD_JObjSetupMatrixSub(jobj);
    }
}

static inline float (*HSD_JObjGetMtxPtr(HSD_JObj *jobj))[4]
{
    if (jobj == 0) {
        __assert(lbl_806D2548, 0x47C, lbl_806D2550);
    }
    HSD_JObjSetupMatrix(jobj);
    return jobj->mtx;
}

#include "game/types/KartDriver.h"
#include "game/types/KartHelper.h"

void ISESlot_Deactivate(void *slot);
int ISESlot_StopEffect(void *slot, int a, unsigned char b);
void ItemEffectState_Init(void *state, int id);
void HomingMarker_SetTarget(void *p, int v);
void HomingMarker_Stop(void *p);

static inline void ClearCurrentItem(KartDriver *kart)
{
    if (kart->iseActive == 1) {
        ISESlot_Deactivate(kart->seSlots[kart->currentISESlot]);
    }
    kart->refusesItems = 0;
    kart->iseActive = 0;
    kart->effectPhase = 0;
    kart->currentISESlot = -1;
    kart->currentItemId = -1;
    kart->flag205 = 0;
    if (kart->effectState != 0) {
        ItemEffectState_Init(kart->effectState, -1);
    }
    kart->showAccessory = 0;
    HomingMarker_SetTarget(kart->driver_29C, 0);
    HomingMarker_Stop(kart->driver_29C);
    if (kart->fAllDisp != 0) {
        kart->fAllDisp->active = 0;
    }
    if (kart->mslDisp != 0) {
        kart->mslDisp->active = 0;
    }
    HomingMarker_Stop(kart->driver_29C);
}

extern const float lbl_806D2540;
extern const float lbl_806D2558;
extern const float lbl_806D2560;
extern const float lbl_806D2568;
extern void PSMTXCopy(const Mtx src, Mtx dst);
extern void PSMTXRotRad(Mtx m, char axis, float rad);
extern void PSMTXConcat(const Mtx a, const Mtx b, Mtx ab);
extern void Object_BindMatrixSource(void *obj, Mtx m, int flag);
extern void Object_DriveAnimMatrix(void *obj);
extern void *ItemObject_SpawnWithAlias(int id, int alias);
extern void Vec3_Normalize(Vec3 *src, Vec3 *dst);
#ifdef __MWERKS__
extern void ItemObject_WritePositionTo(void *obj, Vec3 v);
#else
/* The definition takes these structs by address; see docs/notes/port_abi.md. */
extern void ItemObject_WritePositionTo(void *, Vec3 *);
static inline void ItemObject_WritePositionTo_ByValue(void *obj, Vec3 v) { ItemObject_WritePositionTo(obj, &v); }
#define ItemObject_WritePositionTo ItemObject_WritePositionTo_ByValue
#endif
#ifdef __MWERKS__
extern void ItemObject_WriteVec3At0x190To(void *obj, Vec3 v);
#else
/* The definition takes these structs by address; see docs/notes/port_abi.md. */
extern void ItemObject_WriteVec3At0x190To(void *, Vec3 *);
static inline void ItemObject_WriteVec3At0x190To_ByValue(void *obj, Vec3 v) { ItemObject_WriteVec3At0x190To(obj, &v); }
#define ItemObject_WriteVec3At0x190To ItemObject_WriteVec3At0x190To_ByValue
#endif
extern void ItemObject_SetPair180(void *obj, int a, KartDriver *kart);
extern void ItemObject_SetField168(void *obj, KartDriver *kart);
extern unsigned char HomingMarker_IsLockedOn(void *p);
#include "game/types/ItemPick.h"
extern ItemPick *ItemEffectMgr_GetPickedSlot(void *state);

int AnimState_UpdateEquipped(KartDriver *kart)
{
    float (*bodyMtx)[4];
    HSD_JObj *jobj;
    Mtx m;

    if (kart->accessory == 0) {
        return 0;
    }
    jobj = kart->handNull;
    if (jobj == 0) {
        return 0;
    }
    if (kart->showAccessory == 0) {
        return 0;
    }
    bodyMtx = jobj == 0 ? 0 : HSD_JObjGetMtxPtr(jobj);
    if (kart->spinFrame >= 0) {
        Mtx rot;

        PSMTXCopy(kart->matrixSource, m);
        m[0][3] = m[1][3] = m[2][3] = lbl_806D2540;
        PSMTXRotRad(rot, 'Y', lbl_806D2558 * -kart->spinAngle);
        PSMTXConcat(rot, m, m);
        if (kart->spinFrame > 1 && kart->spinFrame < 11) {
            if ((kart->spinAngle += 20.0f) >= lbl_806D2560) {
                kart->spinAngle = lbl_806D2560;
            }
        } else if (kart->spinFrame > 26 && kart->spinFrame < 40) {
            if ((kart->spinAngle -= 14.285714f) <= lbl_806D2540) {
                kart->spinAngle = lbl_806D2540;
            }
        }
        kart->spinFrame++;
    } else {
        PSMTXCopy(kart->matrixSource, m);
    }
    m[0][3] = bodyMtx[0][3];
    m[1][3] = bodyMtx[1][3];
    m[2][3] = bodyMtx[2][3];
    Object_BindMatrixSource(kart->accessory, m, 0);
    Object_DriveAnimMatrix(kart->accessory);
    if (kart->a178 != 0) {
        kart->a178--;
        if (kart->a178 == 0) {
            ClearCurrentItem(kart);
            kart->currentState = 0;
            kart->flag204 = 1;
            kart->a1DC = lbl_806D2568;
        }
        if (kart->a178 == 30) {
            int id = 0;
            int alias = 0xFF;
            void *obj;
            float (*muzzleMtx)[4];
            Vec3 pos;
            Vec3 dir;

            if (kart->currentItemId == 0x6C) {
                id = 0x35;
                alias = 0x35;
            } else if (kart->currentItemId == 0x6D) {
                id = 0x36;
                alias = 0x36;
            } else if (kart->currentItemId == 0x6E) {
                id = 0x49;
                alias = 0x49;
            } else if (kart->currentItemId == 0x6F) {
                id = 0x70;
                alias = 0x70;
            }
            obj = ItemObject_SpawnWithAlias(id, alias);
            jobj = kart->bazookaItemJoint;
            muzzleMtx = jobj == 0 ? 0 : HSD_JObjGetMtxPtr(jobj);
            pos.x = muzzleMtx[0][3];
            pos.y = muzzleMtx[1][3];
            pos.z = muzzleMtx[2][3];
            dir.x = m[0][2];
            dir.y = lbl_806D2540;
            dir.z = m[2][2];
            Vec3_Normalize(&dir, &dir);
            ItemObject_WritePositionTo(obj, pos);
            ItemObject_WriteVec3At0x190To(obj, dir);
            ItemObject_SetPair180(obj, kart->contextSlot, kart);
            if (kart->itemKind == 6 && HomingMarker_IsLockedOn(kart->driver_29C) && kart->effectState != 0 &&
                ItemEffectMgr_GetPickedSlot(kart->effectState) != 0) {
                ItemObject_SetField168(obj, ItemEffectMgr_GetPickedSlot(kart->effectState)->kart);
            }
        }
    }
    return 1;
}

/* ---- SetAnimState.c ---- */
extern int SoundMgr_PlaySE(int sound_id);
extern int SoundMgr_SetPosXYZ(int sound_id, float x, float y, float z);
extern const float lbl_806D256C;

typedef struct AnimStateObj {
    void *obj;
    unsigned char pad_4[0x20];
    void *anims[0x6A];
    float speed;
    float blendIn;
    float t1d4;
    float blendOut;
    float t1dc;
    float t1e0;
    float weight;
    unsigned char pad_1E8[4];
    int prevBase;
    int state;
    unsigned char pad_1F4[0x10];
    unsigned char loop;
    unsigned char pad_205[0x2F];
    int param;
    unsigned char pad_238[0x58];
    int fadeFrames;
    float fadeScale;
    unsigned char fading;
    unsigned char pad_299[7];
    float t2a0;
    int stateBase;
} AnimStateObj;

/* 0x8003E41C: switch to animation state `state` (-1 = none) and play the
 * sound effect tied to states 0x17 and 0x1C. */
void SetAnimState(void *obj, int state, int param, unsigned char loop,
                  float speed, float blendIn, float blendOut, float weight)
{
    AnimStateObj *self = (AnimStateObj *)obj;
    float *m;
    int prev;

    if (state != -1 && self->anims[state] == 0) {
        return;
    }
    prev = self->state;
    if (prev == 0) {
        self->prevBase = prev + self->stateBase;
    } else if (prev == -1) {
        self->prevBase = prev + self->stateBase;
    } else {
        self->prevBase = prev;
    }
    self->state = state;
    self->loop = loop;
    self->speed = speed;
    self->blendIn = blendIn;
    self->blendOut = blendOut;
    self->weight = weight;
    self->t1d4 = 0.0f;
    self->t1dc = 0.0f;
    self->t1e0 = 0.0f;
    self->param = param;
    self->t2a0 = 0.0f;
    self->fadeFrames = 10;
    self->fadeScale = lbl_806D256C;
    self->fading = 1;
    m = Object_GetJObjLocalMatrix(self->obj);
    if (state == 0x17) {
        SoundMgr_PlaySE(0x68);
        SoundMgr_SetPosXYZ(0x68, m[3], m[7], m[11]);
    } else if (state == 0x1C) {
        SoundMgr_PlaySE(0x69);
        SoundMgr_SetPosXYZ(0x69, m[3], m[7], m[11]);
    }
}

/* ---- ItemHandler_Star.c ---- */
/* ItemHandler_Star @ 0x8003E540: per-frame handler while the kart holds a
 * star; counts the star down and clears the held item when it runs out. */

#include "game/types/KartDriver.h"
#include "game/types/KartHelper.h"

void ISESlot_Deactivate(void *slot);
int ISESlot_StopEffect(void *slot, int a, unsigned char b);
void ItemEffectState_Init(void *state, int id);
void HomingMarker_SetTarget(void *p, int v);
void HomingMarker_Stop(void *p);

extern const float lbl_806D2570;
unsigned char Input_IsItemButtonPressed(void *input);
int RenderObj_UseItem(struct UseKart *kart, unsigned char force, unsigned char throwBack);

int ItemHandler_Star(KartDriver *kart, void *input)
{
    if (kart->starLocked == 1) {
        return;
    }
    if (Input_IsItemButtonPressed(input)) {
        RenderObj_UseItem((struct UseKart *)kart, 0, 0);
    }
    if (kart->itemResult > 10000) {
        if (--kart->itemResult == 10000) {
            ISESlot_StopEffect(kart->seSlots[kart->currentISESlot], 0, 1);
        }
    }
    if ((kart->starTime -= lbl_806D2570) < 0.0f) {
        ClearCurrentItem(kart);
        kart->hitDir = 0;
    }
    return 1;
}

/* ---- KartItem_TickEffectStage_a.c ---- */
/* KartItem_TickEffectStage_a @ 0x8003E694: runs the repeating stage timer
 * of the held item effect, clearing the item when its uses run out. */

#include "game/types/KartDriver.h"
#include "game/types/KartHelper.h"

void ISESlot_Deactivate(void *slot);
int ISESlot_StopEffect(void *slot, int a, unsigned char b);
void ItemEffectState_Init(void *state, int id);
void HomingMarker_SetTarget(void *p, int v);
void HomingMarker_Stop(void *p);

#include "game/types/ItemPick.h"

extern const float lbl_806D2574;
extern const float lbl_806D2578;
extern const float lbl_806D257C;
extern const float lbl_806D2580;
void ISESlot_TickIfActiveNotBattle6(void *slot, KartDriver *target, KartDriver *kart);

int KartItem_TickEffectStage_a(KartDriver *kart)
{
    if (kart->timer2A0 <= 0.0f) {
        float scale = 0.0f;

        if (kart->stageLength < 0.0f) {
            if (kart->effectState != 0 && ItemEffectMgr_GetPickedSlot(kart->effectState) != 0) {
                scale = ItemEffectMgr_GetPickedSlot(kart->effectState)->index;
                ISESlot_TickIfActiveNotBattle6(kart->seSlots[kart->currentISESlot],
                                               ItemEffectMgr_GetPickedSlot(kart->effectState)->kart, kart);
            }
        } else {
            scale = kart->stageLength;
        }
        kart->animFrame = lbl_806D2574 * scale + kart->dt;
        ISESlot_StopEffect(kart->seSlots[kart->currentISESlot], 0, 1);
    }
    kart->timer2A0 = kart->timer2A0 + kart->dt;
    if (kart->timer2A0 >= lbl_806D2578 && kart->stageArmed == 1) {
        kart->stageArmed = 0;
        if (kart->itemResult > 0 && --kart->itemResult == 0) {
            ClearCurrentItem(kart);
            kart->a1E4 = lbl_806D257C + kart->animFrame;
        }
    }
    if (kart->timer2A0 >= lbl_806D2580 && kart->itemResult != 0) {
        kart->stageArmed = 1;
        kart->timer2A0 = 0.0f;
    }
    return 1;
}

/* ---- ItemHandler_Shell.c ---- */
/* ItemHandler_Shell @ 0x8003E8BC: shell hit handler; waits out the initial
 * spin, then runs the stage timer like KartItem_TickEffectStage_a. */

#include "game/types/KartDriver.h"
#include "game/types/KartHelper.h"

void ISESlot_Deactivate(void *slot);
int ISESlot_StopEffect(void *slot, int a, unsigned char b);
void ItemEffectState_Init(void *state, int id);
void HomingMarker_SetTarget(void *p, int v);
void HomingMarker_Stop(void *p);

#include "game/types/ItemPick.h"

extern const float lbl_806D2590;
extern const float lbl_806D2594;
extern const float lbl_806D2598;

int ItemHandler_Shell(KartDriver *kart)
{
    if (kart->animFrame < lbl_806D2590) {
        kart->animFrame = kart->animFrame + kart->dt;
        if (kart->animFrame >= lbl_806D2590) {
            kart->timer2A0 = 0.0f;
        }
        return 1;
    }
    if (kart->timer2A0 <= 0.0f) {
        float scale = 0.0f;

        if (kart->stageLength < 0.0f) {
            if (kart->effectState != 0 && ItemEffectMgr_GetPickedSlot(kart->effectState) != 0) {
                int rank = ItemEffectMgr_GetPickedSlot(kart->effectState)->index;

                if (rank == 1) {
                    rank = 2;
                } else if (rank == 2) {
                    rank = 1;
                }
                scale = rank;
            }
        } else {
            scale = kart->stageLength;
        }
        kart->animFrame = 20.0f * scale + 10.0f + kart->dt;
        ISESlot_StopEffect(kart->seSlots[kart->currentISESlot], 0, 1);
    }
    kart->timer2A0 = kart->timer2A0 + kart->dt;
    if (kart->timer2A0 >= lbl_806D2594 && kart->stageArmed == 1) {
        kart->stageArmed = 0;
        if (kart->itemResult > 0 && --kart->itemResult == 0) {
            ClearCurrentItem(kart);
            kart->a1E4 = lbl_806D257C + kart->animFrame;
        }
    }
    if (kart->timer2A0 >= lbl_806D2598 && kart->itemResult != 0) {
        kart->stageArmed = 1;
        kart->timer2A0 = 0.0f;
    }
    return 1;
}

/* ---- KartItem_TickEffectStage_b.c ---- */
/* KartItem_TickEffectStage_b @ 0x8003EB20: runs the repeating stage timer
 * of the held item effect, playing the hit sound for item kinds 4/5
 * and clearing the item when its uses run out. */

#include "game/types/KartDriver.h"
#include "game/types/KartHelper.h"

void ISESlot_Deactivate(void *slot);
int ISESlot_StopEffect(void *slot, int a, unsigned char b);
void ItemEffectState_Init(void *state, int id);
void HomingMarker_SetTarget(void *p, int v);
void HomingMarker_Stop(void *p);

#include "game/types/Vec3f.h"

#include "game/types/ItemPick.h"

extern const float lbl_806D255C;
extern const float lbl_806D259C;
int SoundMgr_PlaySE(int id);
float *Object_GetJObjLocalMatrix(void *object);
void SoundMgr_SetPos(int id, Vec3f *pos);

int KartItem_TickEffectStage_b(KartDriver *kart)
{
    if (kart->timer2A0 <= 0.0f) {
        float scale = 0.0f;

        if (kart->stageLength < 0.0f) {
            if (kart->effectState != 0 && ItemEffectMgr_GetPickedSlot(kart->effectState) != 0) {
                scale = ItemEffectMgr_GetPickedSlot(kart->effectState)->index;
            }
        } else {
            scale = kart->stageLength;
        }
        kart->animFrame = lbl_806D255C * scale + kart->dt;
        ISESlot_StopEffect(kart->seSlots[kart->currentISESlot], 0, 1);
    }
    kart->timer2A0 = kart->timer2A0 + kart->dt;
    if (kart->timer2A0 >= lbl_806D259C && kart->stageArmed == 1) {
        kart->stageArmed = 0;
        if (kart->currentItemId == 4 || kart->currentItemId == 5) {
            float *mtx;
            Vec3f pos;

            SoundMgr_PlaySE(0xC0);
            if (kart->model == 0 || kart->driver == 0) {
                mtx = 0;
            } else {
                mtx = Object_GetJObjLocalMatrix(kart->model);
            }
            pos.x = mtx[3];
            pos.y = mtx[7];
            pos.z = mtx[11];
            SoundMgr_SetPos(0xC0, &pos);
        }
        if (kart->itemResult > 0 && --kart->itemResult == 0) {
            ClearCurrentItem(kart);
            kart->a1E4 = lbl_806D257C + kart->animFrame;
        }
    }
    if (kart->timer2A0 >= lbl_806D2598 && kart->itemResult != 0) {
        kart->stageArmed = 1;
        kart->timer2A0 = 0.0f;
    }
    return 1;
}

/* ---- KartItem_TickStunStateMachine.c ---- */
/* KartItem_TickStunStateMachine @ 0x8003ED8C: steps the stun of the held
 * item effect and clears the item once the stun has run its course. */

#include "game/types/KartDriver.h"
#include "game/types/KartHelper.h"

void ISESlot_Deactivate(void *slot);
int ISESlot_StopEffect(void *slot, int a, unsigned char b);
void ItemEffectState_Init(void *state, int id);
void HomingMarker_SetTarget(void *p, int v);
void HomingMarker_Stop(void *p);

extern const float lbl_806D25A0;
extern const float lbl_806D25A4;
void ISESlot_SetByte18c(void *slot, int value);

int KartItem_TickStunStateMachine(KartDriver *kart)
{
    int slot = kart->currentISESlot;

    if (slot == -1) {
        return 0;
    }
    if (kart->effectPhase == 0 && kart->animFrame >= lbl_806D25A0) {
        ISESlot_StopEffect(kart->seSlots[slot], 0, 1);
        kart->effectPhase = 1;
    }
    if (kart->itemResult != 0 && kart->animFrame >= lbl_806D25A4) {
        kart->animFrame = lbl_806D2590;
        kart->itemResult--;
    }
    if (kart->effectPhase == 1 && kart->animFrame >= lbl_806D2560) {
        ISESlot_SetByte18c(kart->seSlots[kart->currentISESlot], 1);
        kart->effectPhase = 2;
        ClearCurrentItem(kart);
    }
    return 1;
}

/* ---- KartItem_TickTrailingFx.c ---- */
/* KartItem_TickTrailingFx @ 0x8003EF20: steps the held item effect and keeps
 * its trailing sound effect following the kart until the item is cleared. */

#include "game/types/KartDriver.h"
#include "game/types/KartHelper.h"

void ISESlot_Deactivate(void *slot);
int ISESlot_StopEffect(void *slot, int a, unsigned char b);
void ItemEffectState_Init(void *state, int id);
void HomingMarker_SetTarget(void *p, int v);
void HomingMarker_Stop(void *p);

#include "game/types/Vec3f.h"

extern const float lbl_806D25A8;
extern const float lbl_806D25AC;
extern const float lbl_806D25B0;
extern void ISESlot_StartCleanup(void *slot, int arg);
void ISESlot_SetByte18c(void *slot, int value);
unsigned char SoundMgr_IsActive(int se);
int SoundMgr_PlaySE(int id);
float *Object_GetJObjLocalMatrix(void *object);
void SoundMgr_SetPos(int se, Vec3f *pos);
void SoundMgr_Stop(int se);

int KartItem_TickTrailingFx(KartDriver *kart)
{
    int slot = kart->currentISESlot;
    int se;

    if (slot == -1) {
        return 0;
    }
    if (kart->effectPhase == 0 && kart->animFrame >= lbl_806D25A8) {
        ISESlot_StartCleanup(kart->seSlots[slot], 5);
        kart->effectPhase = 1;
    }
    se = (((int)kart->raceSlot & 0xF) << 27) | 0xB3;
    if (kart->effectPhase == 1) {
        float *mtx;
        Vec3f pos;

        if (!SoundMgr_IsActive(se)) {
            SoundMgr_PlaySE(se);
        }
        if (kart->model == 0 || kart->driver == 0) {
            mtx = 0;
        } else {
            mtx = Object_GetJObjLocalMatrix(kart->model);
        }
        pos.x = mtx[3];
        pos.y = mtx[7];
        pos.z = mtx[11];
        SoundMgr_SetPos(se, &pos);
    }
    if (kart->itemResult != 0 && kart->animFrame >= lbl_806D25AC) {
        kart->animFrame = lbl_806D25B0;
        kart->itemResult--;
    }
    if (kart->effectPhase == 1 && kart->animFrame >= lbl_806D25AC) {
        ISESlot_SetByte18c(kart->seSlots[kart->currentISESlot], 1);
        kart->effectPhase = 2;
        ClearCurrentItem(kart);
        SoundMgr_Stop(se);
    }
    return 1;
}

/* ---- RenderObj_CleanupItem.c ---- */
/* RenderObj_CleanupItem @ 0x8003F13C: once the held item effect has run
 * long enough, hand it to the ISE cleanup and clear the held item. */

#include "game/types/KartDriver.h"
#include "game/types/KartHelper.h"

void ISESlot_Deactivate(void *slot);
int ISESlot_StopEffect(void *slot, int a, unsigned char b);
void ItemEffectState_Init(void *state, int id);
void HomingMarker_SetTarget(void *p, int v);
void HomingMarker_Stop(void *p);

extern const float lbl_806D25B4;
unsigned char HomingMarker_IsLockedOn(void *p);
void ISESlot_TickIfActiveNotBattle6(void *slot, KartDriver *target, KartDriver *kart);
void RaceVoice_SetEntryItemSlot(void *a, void *b);

int RenderObj_CleanupItem(KartDriver *kart, void *arg)
{
    if (kart->currentISESlot == -1) {
        return 0;
    }
    if (kart->animFrame >= lbl_806D25B4) {
        if (kart->iseActive == 1) {
            if (kart->itemKind == 6 && HomingMarker_IsLockedOn(kart->driver_29C) && kart->effectState != 0 &&
                ItemEffectMgr_GetPickedSlot(kart->effectState) != 0) {
                ISESlot_TickIfActiveNotBattle6(kart->seSlots[kart->currentISESlot],
                                               ItemEffectMgr_GetPickedSlot(kart->effectState)->kart, kart);
                RaceVoice_SetEntryItemSlot(kart->raceSlot, ItemEffectMgr_GetPickedSlot(kart->effectState)->kart->raceSlot);
            }
            ISESlot_StartCleanup(kart->seSlots[kart->currentISESlot], (int)arg);
        }
        kart->iseActive = 0;
        ClearCurrentItem(kart);
    }
    return 1;
}

/* ---- KartItem_BroadcastParamToCarAndISE.c ---- */
#include "game/types/KartDriver.h"

extern void *GetPlayerCarObject(void *item);
extern KartDriver *CarObject_GetRenderObj(void *car);
extern void clRubStar_OnItem(void *target, int param, void *item);
extern void Show__9clRubDispFi(void *ise, int param);

typedef struct KartItemBroadcast {
    unsigned char pad_0[0x2D0];
    unsigned char hasIse;
    unsigned char pad_2D1[0xA3];
    int param;
    void *ise;
} KartItemBroadcast;

/* 0x8003F2D8: pass a parameter to the player car's render object and ISE. */
void KartItem_BroadcastParamToCarAndISE(KartItemBroadcast *item, int param)
{
    void *car = GetPlayerCarObject(item);
    void *target;

    if (car != 0) {
        target = CarObject_GetRenderObj(car)->rubStar;
        if (target != 0) {
            clRubStar_OnItem(target, param, item);
        }
    }
    if (item->hasIse && item->ise != 0) {
        if (item->param == -1) {
            Show__9clRubDispFi(item->ise, param);
        }
        item->param = param;
    }
}

/* ---- KartItem_Fields.c ---- */
/*
 * Small KartItem / RenderObj field accessors, 0x8003F364..0x8003F418.
 */

typedef struct KartItemFields {
    unsigned char pad000[0x24C];
    int lapSegment;
    unsigned char pad250[0x2AC - 0x250];
    int field2AC;
    unsigned char pad2B0[0x2B8 - 0x2B0];
    unsigned char byte2B8;
    unsigned char pad2B9[0x2C8 - 0x2B9];
    int currentISESlot;
    unsigned char pad2CC[0x2DC - 0x2CC];
    void *iseSlots[27];
    unsigned char pad348[2];
    unsigned short shorts34A[6];
    unsigned char pad356[0x358 - 0x356];
    int field358;
} KartItemFields;

void RenderObj_ToggleLapSegment(KartItemFields *obj, int segment)
{
    if (segment == -1) {
        obj->lapSegment = (obj->lapSegment + 1) % 2;
    } else {
        obj->lapSegment = segment;
    }
}

void KartItem_SetField358(KartItemFields *obj, int value)
{
    obj->field358 = value;
}

void KartItem_SetShortArray34a(KartItemFields *obj, unsigned short *src)
{
    if (src == 0) {
        obj->shorts34A[0] = 0;
        return;
    }
    obj->shorts34A[0] = src[0];
    obj->shorts34A[1] = src[1];
    obj->shorts34A[2] = src[2];
    obj->shorts34A[3] = src[3];
    obj->shorts34A[4] = src[4];
    obj->shorts34A[5] = 0;
}

void KartItem_SetByte2b8(KartItemFields *obj, unsigned char value)
{
    obj->byte2B8 = value;
}

void *KartItem_GetCurrentISESlot(KartItemFields *obj)
{
    if (obj->currentISESlot < 0) {
        return 0;
    }
    return obj->iseSlots[obj->currentISESlot];
}

void KartItem_SetField2ac(KartItemFields *obj, int value)
{
    obj->field2AC = value;
}

/* ---- KartItem_RankSlot.c ---- */
/*
 * Kart rank-slot registration, 0x8003F418..0x8003F518.
 */

typedef struct RankKart {
    unsigned char pad000[0x1F4];
    int slot;
    int chara;
    unsigned char pad1FC[0x23C - 0x1FC];
    int rankSlot; /* 0x23C */
    unsigned char pad240[4];
    unsigned char rankSlotValid; /* 0x244 */
    unsigned char pad245[0x2D0 - 0x245];
    unsigned char kartIndex; /* 0x2D0 */
    unsigned char pad2D1[0x34A - 0x2D1];
    unsigned short time[6]; /* 0x34A */
    unsigned char pad356[0x358 - 0x356];
    int field358;
} RankKart;

int RankSlot_AppendOrUpdate(unsigned char kart, int a1, int a2, void *time,
                            unsigned char b18, unsigned char b19, int a1c, unsigned char b28,
                            float f20, float f24, int index);

#pragma exceptions on

int KartItem_GetOrAssignId(RankKart *kart) {
    if (kart->rankSlotValid == 1) {
        return kart->rankSlot;
    }
    kart->rankSlot = RankSlot_AppendOrUpdate(kart->kartIndex, kart->slot, kart->chara, kart->time, 0, 0,
                                             kart->field358, 1, lbl_806D2540, lbl_806D2540, kart->rankSlot);
    kart->rankSlotValid = 1;
    return kart->rankSlot;
}

int KartMovement_CalcFinishPosition(RankKart *kart, unsigned char finished) {
    if (kart->rankSlotValid == 1) {
        return kart->rankSlot;
    }
    kart->rankSlot = RankSlot_AppendOrUpdate(kart->kartIndex, kart->slot, kart->chara, kart->time, 0, 0,
                                             kart->field358, finished, lbl_806D2540, lbl_806D2540, -1);
    kart->rankSlotValid = 1;
    return kart->rankSlot;
}

/* ---- KartMovement.c ---- */
#include "game/types/KartDriver.h"

/* The kart's movement side is the KartDriver itself. */

void KartMovement_SetRemainingLaps(KartDriver *km, int laps) {
    km->lap = (laps < 0) ? 0 : laps;
}

/* ---- KartMovement_GetVelocityMagnitude.c ---- */

#pragma exceptions on
float KartMovement_GetVelocityMagnitude(void *km) {
    return Vec3_Magnitude((Vec3 *)((char *)km + 0x338));
}

/* ---- KartItem_IsAtStartSlot.c ---- */
/* Merged from 2 per-TU views by tools/struct_merge.py: members are
 * the ones some TU accesses; the size is the largest any view declared. */
typedef struct KartItem KartItem;
struct KartItem {
    /* 0x000 */ unsigned char pad_000[0x1F0];
    /* 0x1F0 */ long currentState;
    /* 0x1F4 */ unsigned char pad_1F4[0x10];
    /* 0x204 */ unsigned char flag204;
    /* 0x205 */ unsigned char pad_205[0x43];
    /* 0x248 */ int slot;
    /* 0x24C */ unsigned char pad_24C[0x50];
    /* 0x29C */ void *driver;
    /* 0x2A0 */ unsigned char pad_2A0[0x20];
    /* 0x2C0 */ long currentItemId;
    /* 0x2C4 */ unsigned char pad_2C4[0x74];
    /* 0x338 */ float velocity[3];
};

extern int g_kartStartSlot;
extern void EffectHandle_Draw(void *);

float *KartMovement_GetVelocityPtr(KartItem *kart) {
    return kart->velocity;
}

int KartItem_SetVec3At338(KartItem *kart, float *vec) {
    if (vec == 0) {
        return 0;
    }
    kart->velocity[0] = vec[0];
    kart->velocity[1] = vec[1];
    kart->velocity[2] = vec[2];
    return 1;
}

#pragma exceptions on
int KartItem_IsAtStartSlot(KartItem *kart) {
    if (kart->slot != g_kartStartSlot) {
        return 0;
    }
    EffectHandle_Draw(kart->driver);
    return 1;
}

/* ---- KartItem_TriggerStateAction.c ---- */
#include "game/types/KartDriver.h"

void HomingMarker_Update(void *state);

/* The kart item side is the KartDriver itself. */
void KartItem_TriggerStateAction(KartDriver *item) {
    HomingMarker_Update(item->driver_29C);
}

/* ---- KartMovement_CanReceiveItem.c ---- */
#include "game/types/KartDriver.h"

/* The kart's movement side is the KartDriver itself. */

unsigned int KartMovement_CanReceiveItem(KartDriver *km, unsigned char param_2) {
    int state = km->currentState;
    if (state == -1) return 0;
    if (state == -1) return 0;
    if (state == 0x17) return 0;
    if (state == 0x1c) return 0;
    if (km->refusesItems == 1) return 0;
    if ((param_2 != 0) && (km->noItems == 1)) return 0;
    return 1;
}

unsigned int GetAnimState(KartDriver *km) {
    return km->currentState;
}

/* ---- KartItem_CancelAndQueueDefault.c ---- */
/*
 * Cancel the held item and queue the default animation, 0x8003F668..0x8003F77C.
 */

#include "game/types/CancelFlag.h"

#include "game/types/CancelKart.h"

extern const float lbl_806D25B8;

void ISESlot_Deactivate(void *slot);
void ItemEffectState_Init(void *state, int id);
void HomingMarker_SetTarget(void *p, int v);
void HomingMarker_Stop(void *p);

static inline void CancelCurrentItem(CancelKart *kart) {
    int slot = kart->currentISESlot;

    if (slot != -1) {
        if (kart->iseActive == 1) {
            ISESlot_Deactivate(kart->iseSlots[slot]);
        }
        kart->refusesItems = 0;
        kart->iseActive = 0;
        kart->effectPhase = 0;
        kart->currentISESlot = -1;
        kart->currentItemId = -1;
        kart->flag205 = 0;
        if (kart->effectState != 0) {
            ItemEffectState_Init(kart->effectState, -1);
        }
        kart->showAccessory = 0;
        HomingMarker_SetTarget(kart->accessory, 0);
        HomingMarker_Stop(kart->accessory);
        if (kart->fAllDisp != 0) {
            kart->fAllDisp->active = 0;
        }
        if (kart->mslDisp != 0) {
            kart->mslDisp->active = 0;
        }
        HomingMarker_Stop(kart->accessory);
    }
    SetAnimState((AnimStateObj *)kart, -1, 0, 1, lbl_806D2570, lbl_806D2570, lbl_806D25B8, lbl_806D256C);
    kart->hitDir = 0;
}

#pragma exceptions on

int KartItem_CancelAndQueueDefault(CancelKart *kart) {
    if (kart->hitDir == 0) {
        return 0;
    }
    CancelCurrentItem(kart);
    return 1;
}


/* ---- KartDriver_InitFull (0x8003F77C) ---- */
#include "game/types/c_region.h"
C_REGION_BEGIN
/* 31 TUs merged by tools/merge_tus.py, .text 0x8003f77c..0x80045950.
 * Each section is the preprocessed original TU with its names suffixed _pN
 * (tools/extab_user_renames.json maps the symbols back). */
/* ==== pool (tools/data2c.py) ==== */
/* The unit's .rodata (0x802E9F80..0x802EAF00), still as objects cut by value
 * (tools/data2c.py). The functions reach them through the unit's .rodata
 * anchor. */
/* element type read off the values (all floats), not from code */
extern const float KartDriver_rodata_802E9F80[255] = {
    1.0f, 0.7f, 0.9f, 0.0f, 0.0f, 500.0f, 66.66667f, 1000.0f,
    66.66667f, 2000.0f, 66.66667f, 3000.0f, 66.66667f, 4000.0f, 66.66667f, 5000.0f,
    66.66667f, 0.0f, 0.0f, 500.0f, 66.66667f, 1000.0f, 66.66667f, 2000.0f,
    66.66667f, 3000.0f, 66.66667f, 4000.0f, 66.66667f, 5000.0f, 66.66667f, 0.0f,
    0.0f, 500.0f, 66.66667f, 1000.0f, 66.66667f, 2000.0f, 66.66667f, 3000.0f,
    66.66667f, 4000.0f, 66.66667f, 5000.0f, 66.66667f, 0.0f, 0.0f, 500.0f,
    66.66667f, 1000.0f, 66.66667f, 2000.0f, 66.66667f, 3000.0f, 66.66667f, 4000.0f,
    66.66667f, 5000.0f, 66.66667f, 0.0f, 0.0f, 500.0f, 66.66667f, 1000.0f,
    66.66667f, 2000.0f, 66.66667f, 3000.0f, 66.66667f, 4000.0f, 66.66667f, 5000.0f,
    66.66667f, 0.0f, 0.0f, 500.0f, 66.66667f, 1000.0f, 66.66667f, 2000.0f,
    66.66667f, 3000.0f, 66.66667f, 4000.0f, 66.66667f, 5000.0f, 66.66667f, 0.0f,
    0.0f, 500.0f, 66.66667f, 1000.0f, 66.66667f, 2000.0f, 66.66667f, 3000.0f,
    66.66667f, 4000.0f, 66.66667f, 5000.0f, 66.66667f, 0.0f, 0.0f, 500.0f,
    66.66667f, 1000.0f, 66.66667f, 2000.0f, 66.66667f, 3000.0f, 66.66667f, 4000.0f,
    66.66667f, 5000.0f, 66.66667f, 0.0f, 0.0f, 500.0f, 66.66667f, 1000.0f,
    66.66667f, 2000.0f, 66.66667f, 3000.0f, 66.66667f, 4000.0f, 66.66667f, 5000.0f,
    66.66667f, 0.0f, 0.0f, 500.0f, 66.66667f, 1000.0f, 66.66667f, 2000.0f,
    66.66667f, 3000.0f, 66.66667f, 4000.0f, 66.66667f, 5000.0f, 66.66667f, 0.0f,
    0.0f, 500.0f, 66.66667f, 1000.0f, 66.66667f, 2000.0f, 66.66667f, 3000.0f,
    66.66667f, 4000.0f, 66.66667f, 5000.0f, 66.66667f, 0.0f, 0.0f, 500.0f,
    66.66667f, 1000.0f, 66.66667f, 2000.0f, 66.66667f, 3000.0f, 66.66667f, 4000.0f,
    66.66667f, 5000.0f, 66.66667f, 0.0f, 0.0f, 500.0f, 83.333336f, 1000.0f,
    83.333336f, 2000.0f, 83.333336f, 3000.0f, 83.333336f, 4000.0f, 83.333336f, 5000.0f,
    83.333336f, 0.0f, 0.0f, 500.0f, 83.333336f, 1000.0f, 83.333336f, 2000.0f,
    83.333336f, 3000.0f, 83.333336f, 4000.0f, 83.333336f, 5000.0f, 83.333336f, 0.0f,
    0.0f, 500.0f, 83.333336f, 1000.0f, 83.333336f, 2000.0f, 83.333336f, 3000.0f,
    83.333336f, 4000.0f, 83.333336f, 5000.0f, 83.333336f, 0.0f, 0.0f, 500.0f,
    83.333336f, 1000.0f, 83.333336f, 2000.0f, 83.333336f, 3000.0f, 83.333336f, 4000.0f,
    83.333336f, 5000.0f, 83.333336f, 0.0f, 0.0f, 500.0f, 83.333336f, 1000.0f,
    83.333336f, 2000.0f, 83.333336f, 3000.0f, 83.333336f, 4000.0f, 83.333336f, 5000.0f,
    83.333336f, 0.0f, 0.0f, 500.0f, 83.333336f, 1000.0f, 83.333336f, 2000.0f,
    83.333336f, 3000.0f, 83.333336f, 4000.0f, 83.333336f, 5000.0f, 83.333336f
};
extern const char lbl_802EA37C[] = "mario_shadow.dat";
extern const char lbl_802EA390[] = "luigi_shadow.dat";
extern const char lbl_802EA3A4[] = "wario_shadow.dat";
extern const char lbl_802EA3B8[] = "peach_shadow.dat";
extern const char lbl_802EA3CC[] = "koopa_shadow.dat";
extern const char lbl_802EA3E0[] = "kinopio_shadow.dat";
extern const char lbl_802EA3F4[] = "donkey_shadow.dat";
extern const char lbl_802EA408[] = "yoshi_shadow.dat";
extern const char lbl_802EA41C[] = "pacman_shadow.dat";
extern const char lbl_802EA430[] = "mspacman_shadow.dat";
extern const char lbl_802EA444[] = "monster_shadow.dat";
extern const char lbl_802EA458[] = "waluigi_shadow.dat";
extern const char lbl_802EA46C[] = "mametch_shadow.dat";
extern const char lbl_802EA480[] = "mario_sp_shadow.dat";
extern const char lbl_802EA494[] = "luigi_sp_shadow.dat";
extern const char lbl_802EA4A8[] = "wario_sp_shadow.dat";
extern const char lbl_802EA4BC[] = "peach_sp_shadow.dat";
extern const char lbl_802EA4D0[] = "koopa_sp_shadow.dat";
extern const char lbl_802EA4E4[] = "kinopio_sp_shadow.dat";
extern const char lbl_802EA4FC[] = "donkey_sp_shadow.dat";
extern const char lbl_802EA514[] = "yoshi_sp_shadow.dat";
extern const char lbl_802EA528[] = "pacman_sp_shadow.dat";
extern const char lbl_802EA540[] = "mspacman_sp_shadow.dat";
extern const char lbl_802EA558[] = "monster_sp_shadow.dat";
extern const char lbl_802EA570[] = "waluigi_sp_shadow.dat";
extern const char lbl_802EA588[] = "mametch_sp_shadow.dat";
extern const char lbl_802EA5A0[] = "mario_b_handle.dat";
extern const char lbl_802EA5B4[] = "mario_b_tamb_cen.dat";
extern const char lbl_802EA5CC[] = "mario_b_tamb_l.dat";
extern const char lbl_802EA5E0[] = "mario_b_tamb_r.dat";
extern const char lbl_802EA5F4[] = "luigi_b_handle.dat";
extern const char lbl_802EA608[] = "luigi_b_tamb_cen.dat";
extern const char lbl_802EA620[] = "luigi_b_tamb_l.dat";
extern const char lbl_802EA634[] = "luigi_b_tamb_r.dat";
extern const char lbl_802EA648[] = "wario_b_handle.dat";
extern const char lbl_802EA65C[] = "wario_b_tamb_cen.dat";
extern const char lbl_802EA674[] = "wario_b_tamb_l.dat";
extern const char lbl_802EA688[] = "wario_b_tamb_r.dat";
extern const char lbl_802EA69C[] = "peach_b_handle.dat";
extern const char lbl_802EA6B0[] = "peach_b_tamb_cen.dat";
extern const char lbl_802EA6C8[] = "peach_b_tamb_l.dat";
extern const char lbl_802EA6DC[] = "peach_b_tamb_r.dat";
extern const char lbl_802EA6F0[] = "koopa_b_handle.dat";
extern const char lbl_802EA704[] = "koopa_b_tamb_cen.dat";
extern const char lbl_802EA71C[] = "koopa_b_tamb_l.dat";
extern const char lbl_802EA730[] = "koopa_b_tamb_r.dat";
extern const char lbl_802EA744[] = "kinopio_b_handle.dat";
extern const char lbl_802EA75C[] = "kinopio_b_tamb_cen.dat";
extern const char lbl_802EA774[] = "kinopio_b_tamb_l.dat";
extern const char lbl_802EA78C[] = "kinopio_b_tamb_r.dat";
extern const char lbl_802EA7A4[] = "donkey_b_handle.dat";
extern const char lbl_802EA7B8[] = "donkey_b_tamb_cen.dat";
extern const char lbl_802EA7D0[] = "donkey_b_tamb_l.dat";
extern const char lbl_802EA7E4[] = "donkey_b_tamb_r.dat";
extern const char lbl_802EA7F8[] = "yoshi_b_handle.dat";
extern const char lbl_802EA80C[] = "yoshi_b_tamb_cen.dat";
extern const char lbl_802EA824[] = "yoshi_b_tamb_l.dat";
extern const char lbl_802EA838[] = "yoshi_b_tamb_r.dat";
extern const char lbl_802EA84C[] = "pacman_b_handle.dat";
extern const char lbl_802EA860[] = "pacman_b_tamb_cen.dat";
extern const char lbl_802EA878[] = "pacman_b_tamb_l.dat";
extern const char lbl_802EA88C[] = "pacman_b_tamb_r.dat";
extern const char lbl_802EA8A0[] = "mspacman_b_handle.dat";
extern const char lbl_802EA8B8[] = "mspacman_b_tamb_cen.dat";
extern const char lbl_802EA8D0[] = "mspacman_b_tamb_l.dat";
extern const char lbl_802EA8E8[] = "mspacman_b_tamb_r.dat";
extern const char lbl_802EA900[] = "monster_b_handle.dat";
extern const char lbl_802EA918[] = "monster_b_tamb_cen.dat";
extern const char lbl_802EA930[] = "monster_b_tamb_l.dat";
extern const char lbl_802EA948[] = "monster_b_tamb_r.dat";
extern const char lbl_802EA960[] = "waluigi_b_handle.dat";
extern const char lbl_802EA978[] = "waluigi_b_tamb_cen.dat";
extern const char lbl_802EA990[] = "waluigi_b_tamb_l.dat";
extern const char lbl_802EA9A8[] = "waluigi_b_tamb_r.dat";
extern const char lbl_802EA9C0[] = "mametch_b_handle.dat";
extern const char lbl_802EA9D8[] = "mametch_b_tamb_cen.dat";
extern const char lbl_802EA9F0[] = "mametch_b_tamb_l.dat";
extern const char lbl_802EAA08[] = "mametch_b_tamb_r.dat";
extern const char lbl_802EAA20[] = "robo_mario_handle.dat";
extern const char lbl_802EAA38[] = "robo_mario_item_handle.dat";
extern const char lbl_802EAA54[] = "robo_mario_tamb_cen.dat";
extern const char lbl_802EAA6C[] = "robo_mario_item_pa_tamb.dat";
extern const char lbl_802EAA88[] = "robo_mario_item_goo_tamb.dat";
extern const char lbl_802EAAA8[] = "robo_mario_tamb_l.dat";
extern const char lbl_802EAAC0[] = "robo_mario_item_pa_tamb_l.dat";
extern const char lbl_802EAAE0[] = "robo_mario_item_goo_tamb_l.dat";
extern const char lbl_802EAB00[] = "robo_mario_tamb_r.dat";
extern const char lbl_802EAB18[] = "robo_mario_item_pa_tamb_r.dat";
extern const char lbl_802EAB38[] = "robo_mario_item_goo_tamb_r.dat";
extern const char lbl_802EAB58[] = "robo_mario_item_attack.dat";
extern const char lbl_802EAB74[] = "robo_mario_jump.dat";
extern const char lbl_802EAB88[] = "robo_mario_item_jump.dat";
extern const char lbl_802EABA4[] = "robo_mario_item_b_attack.dat";
extern const char lbl_802EABC4[] = "robo_mario_turbo_lv1.dat";
extern const char lbl_802EABE0[] = "robo_mario_item_turbo_lv1.dat";
extern const char lbl_802EAC00[] = "robo_mario_hyouji_b.dat";
extern const char lbl_802EAC18[] = "robo_mario_bone_a.dat";
extern const char lbl_802EAC30[] = "robo_mario_bone_b.dat";
extern const char lbl_802EAC48[] = "robo_mario_hyouji_w.dat";
extern const char lbl_802EAC60[] = "chara_robo_mario_info_null_joint";
extern const char lbl_802EAC84[] = "chara_robo_mario_r_hand_null_joint";
extern const char lbl_802EACA8[] = "chara_robo_mario_hand_goo_joint";
extern const char lbl_802EACC8[] = "chara_robo_mario_hand_pa_joint";
/* The strings of KartDriver_InitFull, file-local so that the function reaches
 * them through the unit's .rodata anchor. The first of each run has a name
 * because other code points at it. */
extern const char KartDriver_InitFull_rodata_802EACE8[36] = "chara_robo_mario_head_null_joint";
static const char lbl_802EAD0C[20] = "item_bazooka.dat";
static const char lbl_802EAD20[36] = "item_bazooka_item_position_joint";
static const char lbl_802EAD44[28] = "item_bazooka_banana_joint";
static const char lbl_802EAD60[32] = "item_bazooka_doku_banana_joint";
static const char lbl_802EAD80[32] = "item_bazooka_dash_kinoko_joint";
static const char lbl_802EADA0[28] = "item_bazooka_killer_joint";
extern const char KartDriver_InitFull_rodata_802EADBC[40] = "!(jobj->flags & JOBJ_USE_QUATERNION)";
static const char sMametchiHappyHeadJoint[32] = "hchara_mametch_haed_happy_joint";
static const char sMametchiNormalHeadJoint[32] = "chara_mametch_haed_normal_joint";
static const char sMametchiSadHeadJoint[32] = "chara_mametch_haed_sad_joint";
static const char sWaluigiSuspensionJoint[32] = "waluigi_cart_Suspension_joint";
static const char sMonsterKartPropellerJoint[32] = "monster_cart_propeller_joint";
static const char sMonsterKartWingJoint[24] = "monster_cart_wing_joint";
static const char sMametchiKartBarJoint[24] = "mametch_cart_bar_joint";
static const char sPeachPonytailJoint[28] = "chara_peach_pony_null_joint";
static const char sPeachPonytailModel[16] = "peach_pony.dat";
/* [32]: four more zero bytes end the unit's .rodata (0x802EAEFC); kept here so the
 * section keeps its size */
static const char lbl_802EAEE0[32] = "chara_koopa_fire_null_joint";

extern const char lbl_802EA37C[];
extern const char lbl_802EA390[];
extern const char lbl_802EA3A4[];
extern const char lbl_802EA3B8[];
extern const char lbl_802EA3CC[];
extern const char lbl_802EA3E0[];
extern const char lbl_802EA3F4[];
extern const char lbl_802EA408[];
extern const char lbl_802EA41C[];
extern const char lbl_802EA430[];
extern const char lbl_802EA444[];
extern const char lbl_802EA458[];
extern const char lbl_802EA46C[];
extern const char lbl_802EA480[];
extern const char lbl_802EA494[];
extern const char lbl_802EA4A8[];
extern const char lbl_802EA4BC[];
extern const char lbl_802EA4D0[];
extern const char lbl_802EA4E4[];
extern const char lbl_802EA4FC[];
extern const char lbl_802EA514[];
extern const char lbl_802EA528[];
extern const char lbl_802EA540[];
extern const char lbl_802EA558[];
extern const char lbl_802EA570[];
extern const char lbl_802EA588[];
extern const char lbl_802EA5A0[];
extern const char lbl_802EA5B4[];
extern const char lbl_802EA5CC[];
extern const char lbl_802EA5E0[];
extern const char lbl_802EA5F4[];
extern const char lbl_802EA608[];
extern const char lbl_802EA620[];
extern const char lbl_802EA634[];
extern const char lbl_802EA648[];
extern const char lbl_802EA65C[];
extern const char lbl_802EA674[];
extern const char lbl_802EA688[];
extern const char lbl_802EA69C[];
extern const char lbl_802EA6B0[];
extern const char lbl_802EA6C8[];
extern const char lbl_802EA6DC[];
extern const char lbl_802EA6F0[];
extern const char lbl_802EA704[];
extern const char lbl_802EA71C[];
extern const char lbl_802EA730[];
extern const char lbl_802EA744[];
extern const char lbl_802EA75C[];
extern const char lbl_802EA774[];
extern const char lbl_802EA78C[];
extern const char lbl_802EA7A4[];
extern const char lbl_802EA7B8[];
extern const char lbl_802EA7D0[];
extern const char lbl_802EA7E4[];
extern const char lbl_802EA7F8[];
extern const char lbl_802EA80C[];
extern const char lbl_802EA824[];
extern const char lbl_802EA838[];
extern const char lbl_802EA84C[];
extern const char lbl_802EA860[];
extern const char lbl_802EA878[];
extern const char lbl_802EA88C[];
extern const char lbl_802EA8A0[];
extern const char lbl_802EA8B8[];
extern const char lbl_802EA8D0[];
extern const char lbl_802EA8E8[];
extern const char lbl_802EA900[];
extern const char lbl_802EA918[];
extern const char lbl_802EA930[];
extern const char lbl_802EA948[];
extern const char lbl_802EA960[];
extern const char lbl_802EA978[];
extern const char lbl_802EA990[];
extern const char lbl_802EA9A8[];
extern const char lbl_802EA9C0[];
extern const char lbl_802EA9D8[];
extern const char lbl_802EA9F0[];
extern const char lbl_802EAA08[];
extern const char lbl_802EAA20[];
extern const char lbl_802EAA38[];
extern const char lbl_802EAA54[];
extern const char lbl_802EAA6C[];
extern const char lbl_802EAA88[];
extern const char lbl_802EAAA8[];
extern const char lbl_802EAAC0[];
extern const char lbl_802EAAE0[];
extern const char lbl_802EAB00[];
extern const char lbl_802EAB18[];
extern const char lbl_802EAB38[];
extern const char lbl_802EAB58[];
extern const char lbl_802EAB74[];
extern const char lbl_802EAB88[];
extern const char lbl_802EABA4[];
extern const char lbl_802EABC4[];
extern const char lbl_802EABE0[];
extern const char lbl_802EAC00[];
extern const char lbl_802EAC18[];
extern const char lbl_802EAC30[];
extern const char lbl_802EAC48[];
static unsigned char KartDriver_InitFull_data_803F5928[120] = { 0x3D, 0x32, 0x4E, 0x3E, 0x6D, 0x3F, 0x33, 0x6C, 0x52, 0x50, 0x39, 0x40, 0x3A, 0x2B, 0x5D, 0x5C, 0x5B, 0x2D, 0x2C, 0x46, 0x4A, 0x08, 0x71, 0x72, 0x69, 0x5A, 0x2E, 0x2F, 0x30, 0x31, 0x74, 0x54, 0x6E, 0x73, 0x29, 0x59, 0x17, 0x1A, 0x1C, 0x1B, 0x19, 0x1D, 0x22, 0x23, 0x55, 0x5E, 0x3C, 0x24, 0x5F, 0x60, 0x02, 0x01, 0x44, 0x43, 0x26, 0x25, 0x4D, 0x15, 0x78, 0x0A, 0x56, 0x0C, 0x42, 0x1F, 0x41, 0x12, 0x6F, 0x14, 0x3B, 0x1E, 0x75, 0x0B, 0x51, 0x0D, 0x4C, 0x20, 0x38, 0x09, 0x77, 0x11, 0x7A, 0x16, 0x47, 0x03, 0x58, 0x18, 0x48, 0x10, 0x37, 0x06, 0x34, 0x13, 0x2A, 0x0E, 0x76, 0x04, 0x05, 0x61, 0x27, 0x6B, 0x28, 0x6A, 0x07, 0x79, 0x0F, 0x21, 0x4F, 0x53, 0x65, 0x4B, 0x57, 0x45, 0x70, 0x67, 0x66, 0x62, 0x68, 0x63, 0x00, 0x00 };
static char *mario_shadow_dat[13] = {
    (char *)&lbl_802EA37C,
    (char *)&lbl_802EA390,
    (char *)&lbl_802EA3A4,
    (char *)&lbl_802EA3B8,
    (char *)&lbl_802EA3CC,
    (char *)&lbl_802EA3E0,
    (char *)&lbl_802EA3F4,
    (char *)&lbl_802EA408,
    (char *)&lbl_802EA41C,
    (char *)&lbl_802EA430,
    (char *)&lbl_802EA444,
    (char *)&lbl_802EA458,
    (char *)&lbl_802EA46C
};
static char *mario_sp_shadow_dat[13] = {
    (char *)&lbl_802EA480,
    (char *)&lbl_802EA494,
    (char *)&lbl_802EA4A8,
    (char *)&lbl_802EA4BC,
    (char *)&lbl_802EA4D0,
    (char *)&lbl_802EA4E4,
    (char *)&lbl_802EA4FC,
    (char *)&lbl_802EA514,
    (char *)&lbl_802EA528,
    (char *)&lbl_802EA540,
    (char *)&lbl_802EA558,
    (char *)&lbl_802EA570,
    (char *)&lbl_802EA588
};
static char *mario_b_handle_dat[13][4] = {
    (char *)&lbl_802EA5A0,
    (char *)&lbl_802EA5B4,
    (char *)&lbl_802EA5CC,
    (char *)&lbl_802EA5E0,
    (char *)&lbl_802EA5F4,
    (char *)&lbl_802EA608,
    (char *)&lbl_802EA620,
    (char *)&lbl_802EA634,
    (char *)&lbl_802EA648,
    (char *)&lbl_802EA65C,
    (char *)&lbl_802EA674,
    (char *)&lbl_802EA688,
    (char *)&lbl_802EA69C,
    (char *)&lbl_802EA6B0,
    (char *)&lbl_802EA6C8,
    (char *)&lbl_802EA6DC,
    (char *)&lbl_802EA6F0,
    (char *)&lbl_802EA704,
    (char *)&lbl_802EA71C,
    (char *)&lbl_802EA730,
    (char *)&lbl_802EA744,
    (char *)&lbl_802EA75C,
    (char *)&lbl_802EA774,
    (char *)&lbl_802EA78C,
    (char *)&lbl_802EA7A4,
    (char *)&lbl_802EA7B8,
    (char *)&lbl_802EA7D0,
    (char *)&lbl_802EA7E4,
    (char *)&lbl_802EA7F8,
    (char *)&lbl_802EA80C,
    (char *)&lbl_802EA824,
    (char *)&lbl_802EA838,
    (char *)&lbl_802EA84C,
    (char *)&lbl_802EA860,
    (char *)&lbl_802EA878,
    (char *)&lbl_802EA88C,
    (char *)&lbl_802EA8A0,
    (char *)&lbl_802EA8B8,
    (char *)&lbl_802EA8D0,
    (char *)&lbl_802EA8E8,
    (char *)&lbl_802EA900,
    (char *)&lbl_802EA918,
    (char *)&lbl_802EA930,
    (char *)&lbl_802EA948,
    (char *)&lbl_802EA960,
    (char *)&lbl_802EA978,
    (char *)&lbl_802EA990,
    (char *)&lbl_802EA9A8,
    (char *)&lbl_802EA9C0,
    (char *)&lbl_802EA9D8,
    (char *)&lbl_802EA9F0,
    (char *)&lbl_802EAA08
};
static void *robo_mario_handle_dat[49] = {
    (void *)&lbl_802EAA20,
    (void *)&lbl_802EAA38,
    (void *)&lbl_802EAA38,
    0,
    0,
    (void *)&lbl_802EAA54,
    (void *)&lbl_802EAA6C,
    (void *)&lbl_802EAA88,
    0,
    0,
    (void *)&lbl_802EAAA8,
    (void *)&lbl_802EAAC0,
    (void *)&lbl_802EAAE0,
    0,
    0,
    (void *)&lbl_802EAB00,
    (void *)&lbl_802EAB18,
    (void *)&lbl_802EAB38,
    0,
    0,
    0,
    0,
    0,
    (void *)&lbl_802EAB58,
    (void *)&lbl_802EAB74,
    (void *)&lbl_802EAB88,
    0,
    0,
    (void *)&lbl_802EABA4,
    (void *)&lbl_802EABC4,
    (void *)&lbl_802EABE0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0
};
static void *s_specialCharacterEntries[22] = {
    0,
    (void *)&lbl_802EAC00,
    (void *)&lbl_802EAC18,
    (void *)&lbl_802EAC30,
    0,
    0,
    (void *)&robo_mario_handle_dat,
    0,
    0,
    0,
    0,
    0,
    (void *)&lbl_802EAC48,
    (void *)&lbl_802EAC18,
    (void *)&lbl_802EAC30,
    0,
    0,
    (void *)&robo_mario_handle_dat,
    0,
    0,
    0,
    0
};

/* ==== game/RenderObj_UseItem.c (0x8003f77c) ==== */
#include "game/ItemClassTable.h"
typedef struct UseStats {
unsigned char pad00[4];
int count04;
int count08;
int count0C;
int count10;
unsigned char used;
unsigned char pad15[3];
int itemId;
} UseStats;
typedef struct UseKart {
unsigned char pad000[0x178];
int equipTimer;
unsigned char pad17C[0x1F0 - 0x17C];
int currentState;
unsigned char pad1F4[0x205 - 0x1F4];
unsigned char flag205;
unsigned char pad206[0x248 - 0x206];
void *playerIndex;
unsigned char pad24C[0x290 - 0x24C];
int counter290;
unsigned char pad294[0x2A4 - 0x294];
int hitDir;
unsigned char pad2A8[0x2B0 - 0x2A8];
unsigned char refusesItems;
unsigned char noItems;
unsigned char pad2B2[0x2C0 - 0x2B2];
int currentItemId;
signed char itemKind;
unsigned char pad2C5[3];
int currentISESlot;
unsigned char pad2CC[0x2DC - 0x2CC];
void *iseSlots[10];
unsigned char pad304[0x310 - 0x304];
float starTime;
unsigned char starLocked;
unsigned char pad315[0x344 - 0x315];
UseStats *itemStats;
unsigned char chargeIconPending;
unsigned char pad349[0x36C - 0x349];
float spinAngle;
int spinFrame;
} UseKart;
extern const float lbl_806D2540;
extern const float lbl_806D2570;
extern const float lbl_806D25AC;
extern const float lbl_806D25B8;
extern const float lbl_806D25BC;
extern const float lbl_806D25C0;
extern const float lbl_806D25C4;
extern const float lbl_806D25C8;
extern const float lbl_806D25CC;
extern float lbl_806CF08C;
extern float lbl_806CF090;
extern float lbl_806CF094;
extern float lbl_806CF098;
extern float RenderObj_UseItem_data_806CF09C;
extern float RenderObj_UseItem_data_806CF0A0;
extern float RenderObj_UseItem_data_806CF0A4;
extern float RenderObj_UseItem_data_806CF0A8;
extern float RenderObj_UseItem_data_806CF0AC;
extern float RenderObj_UseItem_data_806CF0B0;
extern float RenderObj_UseItem_data_806CF0B4;
extern float RenderObj_UseItem_data_806CF0B8;
extern float RenderObj_UseItem_data_806CF0BC;
extern float RenderObj_UseItem_data_806CF0C0;
extern float RenderObj_UseItem_data_806CF0C4;
extern float RenderObj_UseItem_data_806CF0C8;
int ISESlot_StopEffect(void *self, int idx, unsigned char value);
void RaceVoice_OnItemUse(void *p, int item);
/* 0x8003E41C (game/SetAnimState.c): every kart view below passes its kart. */
void SetAnimState(void *self, int state, int param, unsigned char loop,
float speed, float blendIn, float blendOut, float weight);


int RenderObj_UseItem(UseKart *kart, unsigned char force, unsigned char throwBack) {
ItemClassRow *data;
UseStats *stats;
if (!force) {
if (kart->currentState == 0x18) {
return 0;
}
if (kart->currentState == 0x19) {
return 0;
}
if (kart->currentState == 0x1A) {
return 0;
}
if (kart->currentState == 0x1B) {
return 0;
}
if (kart->hitDir == 0) {
return 0;
}
if (kart->currentISESlot == -1) {
return 0;
}
}
data = ItemClass_LookupBounded(kart->currentItemId);
stats = kart->itemStats;
stats->used = 1;
switch (ItemClass_LookupBounded(stats->itemId)->category) {
case 1:
stats->count08++;
break;
case 2:
case 3:
case 4:
case 10:
case 11:
stats->count04++;
break;
case 5:
case 6:
case 8:
stats->count0C++;
break;
case 7:
case 9:
stats->count10++;
break;
}
if (throwBack == 1 && data->canThrowBackward == 0) {
throwBack = 0;
}
if (throwBack == 1) {
kart->itemKind = -1;
} else if (kart->currentItemId == 0x6C) {
kart->itemKind = 6;
} else if (kart->currentItemId == 0x6D) {
kart->itemKind = 6;
} else if (kart->currentItemId == 0x6E) {
kart->itemKind = 6;
} else {
kart->itemKind = data->equipEffect;
}
if (kart->currentItemId == 0xB) {
SetAnimState(kart, 0x2D, (int)data, 0, lbl_806D2570, lbl_806D25B8, lbl_806D25B8, lbl_806D25BC);
} else if (kart->currentItemId == 0xD) {
SetAnimState(kart, 0x2E, (int)data, 0, lbl_806D2570, lbl_806D25B8, lbl_806D25B8, lbl_806D25C0);
} else if (kart->currentItemId == 0x51) {
SetAnimState(kart, 0x2F, (int)data, 0, lbl_806D2570, lbl_806D25B8, lbl_806D25B8, lbl_806D25C0);
} else if (kart->currentItemId == 0x15) {
SetAnimState(kart, 0x2D, (int)data, 0, lbl_806D2570, lbl_806D25B8, lbl_806D25B8, lbl_806D25C0);
} else if (kart->currentItemId == 0x14) {
SetAnimState(kart, 0x2D, (int)data, 0, lbl_806D2570, lbl_806D25B8, lbl_806D25B8, lbl_806D25C0);
} else if (kart->currentItemId == 0x6F) {
SetAnimState(kart, 0x2E, (int)data, 0, lbl_806D2570, lbl_806D25B8, lbl_806D25B8, lbl_806D25C4);
} else if (kart->currentItemId == 0x12) {
SetAnimState(kart, 0x2F, (int)data, 0, lbl_806D2570, lbl_806D25B8, lbl_806D25B8, lbl_806D25AC);
} else if (kart->currentItemId == 0x13) {
SetAnimState(kart, 0x2F, (int)data, 0, lbl_806D2570, lbl_806D25B8, lbl_806D25B8, lbl_806D25C0);
} else if (kart->currentItemId == 0x2A) {
SetAnimState(kart, 0x30, (int)data, 0, lbl_806D2570, lbl_806D25B8, lbl_806D25B8, lbl_806D25C8);
} else if (kart->currentItemId == 0xF) {
SetAnimState(kart, 0x2D, (int)data, 0, lbl_806D2570, lbl_806D25B8, lbl_806D25B8, lbl_806D25C0);
} else if (kart->currentItemId == 0x7A) {
SetAnimState(kart, 0x2D, (int)data, 0, lbl_806D2570, lbl_806D25B8, lbl_806D25B8, lbl_806D25BC);
} else if (throwBack == 1) {
SetAnimState(kart, 0x1C, (int)data, 0, lbl_806CF08C, lbl_806CF090, lbl_806CF094, lbl_806CF098);
} else if (kart->currentItemId == 0x37) {
SetAnimState(kart, 0x2D, (int)data, 0, lbl_806D2570, lbl_806D25B8, lbl_806D25B8, lbl_806D25C0);
} else if (data->category == 5) {
SetAnimState(kart, 0x17, (int)data, 0, lbl_806CF08C, lbl_806CF090, lbl_806CF094, lbl_806CF098);
} else if (data->category == 6) {
SetAnimState(kart, 0x1C, (int)data, 0, lbl_806CF08C, lbl_806CF090, lbl_806CF094, lbl_806CF098);
} else if (data->category == 7) {
SetAnimState(kart, 0x1C, (int)data, 0, lbl_806CF08C, lbl_806CF090, lbl_806CF094, lbl_806CF098);
} else if (data->category == 0xB) {
SetAnimState(kart, 0x1D, (int)data, 0, RenderObj_UseItem_data_806CF09C, RenderObj_UseItem_data_806CF0A0, RenderObj_UseItem_data_806CF0A4, RenderObj_UseItem_data_806CF0A8);
} else if (data->category == 1) {
SetAnimState(kart, 0x28, (int)data, 0, RenderObj_UseItem_data_806CF0AC, RenderObj_UseItem_data_806CF0B0, RenderObj_UseItem_data_806CF0B4, RenderObj_UseItem_data_806CF0B8);
} else if (data->category == 3) {
SetAnimState(kart, 0x26, (int)data, 0, lbl_806CF08C, lbl_806CF090, lbl_806CF094, lbl_806CF098);
} else if (data->category == 9) {
SetAnimState(kart, 0x27, (int)data, 0, RenderObj_UseItem_data_806CF0BC, RenderObj_UseItem_data_806CF0C0, RenderObj_UseItem_data_806CF0C4, RenderObj_UseItem_data_806CF0C8);
} else {
SetAnimState(kart, 0x17, (int)data, 0, lbl_806CF08C, lbl_806CF090, lbl_806CF094, lbl_806CF098);
}
if (kart->currentItemId == 0x2C) {
if (kart->starLocked == 1) {
kart->starLocked = 0;
kart->starTime = lbl_806D25CC;
}
kart->counter290 = 0x2716;
} else {
kart->hitDir = 0;
}
if (kart->currentItemId == 0x1) {
kart->counter290 = 20;
} else if (kart->currentItemId == 0x2) {
kart->counter290 = 20;
} else if (kart->currentItemId == 0x3) {
kart->counter290 = 20;
} else if (kart->currentItemId == 0x4) {
kart->counter290 = 20;
} else if (kart->currentItemId == 0x5) {
kart->counter290 = 20;
} else if (kart->currentItemId == 0x6) {
kart->counter290 = 20;
} else if (kart->currentItemId == 0x7) {
kart->counter290 = 20;
} else if (kart->currentItemId == 0x9) {
kart->counter290 = 20;
} else if (kart->currentItemId == 0xB) {
kart->counter290 = 20;
} else if (kart->currentItemId == 0x7A) {
kart->counter290 = 20;
} else if (kart->currentItemId == 0x8) {
kart->counter290 = 20;
} else if (kart->currentItemId == 0xA) {
kart->counter290 = 20;
} else if (kart->currentItemId == 0x2A) {
kart->counter290 = 2;
} else if (kart->currentItemId == 0x12) {
kart->counter290 = 3;
} else if (kart->currentItemId == 0x8F) {
kart->counter290 = 10;
} else if (kart->currentItemId == 0x89) {
kart->counter290 = 10;
}
kart->spinAngle = lbl_806D2540;
if (kart->currentItemId == 0x6F) {
kart->spinFrame = 0;
} else {
kart->spinFrame = -1;
}
if (kart->currentItemId == 8) {
ISESlot_StopEffect(kart->iseSlots[kart->currentISESlot], 1, 1);
}
if (data->category == 9) {
kart->equipTimer = 0x2C;
}
if (data->category == 5) {
kart->chargeIconPending = 1;
}
if (throwBack == 1) {
kart->flag205 = 1;
} else {
kart->flag205 = 0;
}
if (kart->currentItemId == 0x54) {
kart->noItems = 1;
} else if (kart->currentItemId == 0x42) {
kart->noItems = 1;
} else if (kart->currentItemId == 0x1A) {
kart->noItems = 1;
} else if (kart->currentItemId == 0x23) {
kart->noItems = 1;
} else {
kart->noItems = 0;
}
kart->refusesItems = 1;
RaceVoice_OnItemUse(kart->playerIndex, kart->currentItemId);
return 1;
}


/* ==== game/KartMovement_EquipItem.c (0x8003ffd0) ==== */
typedef struct EquipFlag {
unsigned char pad0[4];
unsigned char active;
} EquipFlag;
typedef struct EquipState {
unsigned char pad00[0x15];
unsigned char pending;
unsigned char pad16[2];
int itemId;
} EquipState;
typedef struct EquipKart {
unsigned char pad000[0x174];
unsigned char showAccessory;
unsigned char pad175[0x1F0 - 0x175];
int currentState;
int slot;
int characterId;
unsigned char pad1FC[0x205 - 0x1FC];
unsigned char flag205;
unsigned char pad206[0x218 - 0x206];
int contextSlot;
unsigned char pad21C[0x29C - 0x21C];
void *accessory;
unsigned char pad2A0[4];
int hitDir;
unsigned char face;
unsigned char pad2A9[0x2B0 - 0x2A9];
unsigned char refusesItems;
unsigned char noItems;
unsigned char pad2B2;
unsigned char iseActive;
int effectPhase;
unsigned char pad2B8[4];
float field2BC;
int currentItemId;
unsigned char pad2C4;
unsigned char finished;
unsigned char pad2C6[2];
int currentISESlot;
unsigned char pad2CC[0x2DC - 0x2CC];
void *iseSlots[10];
unsigned char pad304[0x314 - 0x304];
unsigned char starLocked;
unsigned char pad315[0x32C - 0x315];
void *effectState;
unsigned char pad330[0x344 - 0x330];
EquipState *itemStats;
unsigned char chargeIconPending;
unsigned char pad349[0x35C - 0x349];
EquipFlag *fAllDisp;
EquipFlag *mslDisp;
unsigned char pad364[0x370 - 0x364];
int spinFrame;
} EquipKart;
extern const float lbl_806D256C;
extern float lbl_806CF07C;
extern float lbl_806CF080;
extern float lbl_806CF084;
extern float lbl_806CF088;
void ISESlot_Deactivate(void *slot);
unsigned char ISESlot_IsActive(void *slot);
void ISESlot_Init(void *slot, EquipKart *kart, int a, int b, int item);
void ItemEffectState_Init(void *state, int id);
void HomingMarker_SetTarget(void *p, int v);
void HomingMarker_Stop(void *p);
static inline int GetItemKind(int id) {
return ItemClass_LookupBounded(id)->category;
}


int KartMovement_EquipItem(EquipKart *kart, int item) {
EquipState *state;
int slot;
unsigned char effect;
if (kart->currentState != 0) {
return 0;
}
if (kart->currentItemId == item) {
return 0;
}
if (kart->finished == 1) {
return 0;
}
state = kart->itemStats;
state->pending = 1;
state->itemId = item;
slot = kart->currentISESlot;
if (slot != -1) {
if (kart->iseActive == 1) {
ISESlot_Deactivate(kart->iseSlots[slot]);
}
kart->refusesItems = 0;
kart->iseActive = 0;
kart->effectPhase = 0;
kart->currentISESlot = -1;
kart->currentItemId = -1;
kart->flag205 = 0;
if (kart->effectState != 0) {
ItemEffectState_Init(kart->effectState, -1);
}
kart->showAccessory = 0;
HomingMarker_SetTarget(kart->accessory, 0);
HomingMarker_Stop(kart->accessory);
if (kart->fAllDisp != 0) {
kart->fAllDisp->active = 0;
}
if (kart->mslDisp != 0) {
kart->mslDisp->active = 0;
}
HomingMarker_Stop(kart->accessory);
}
for (slot = 0; slot < 10; slot++) {
if (!ISESlot_IsActive(kart->iseSlots[slot])) {
break;
}
}
if (slot >= 10) {
SetAnimState(kart, -1, 0, 1, lbl_806D2570, lbl_806D2570, lbl_806D25B8, lbl_806D256C);
kart->hitDir = 0;
return 0;
}
effect = ItemClass_LookupBounded(item)->equipEffect;
if (item == 0x6C) {
effect = 6;
} else if (item == 0x6D) {
effect = 6;
} else if (item == 0x6E) {
effect = 6;
}
kart->starLocked = 1;
kart->refusesItems = 0;
kart->iseActive = 1;
kart->noItems = 0;
kart->effectPhase = 0;
kart->currentISESlot = slot;
kart->currentItemId = item;
if (kart->effectState != 0) {
ItemEffectState_Init(kart->effectState, (signed char)effect);
}
kart->field2BC = lbl_806D256C;
kart->chargeIconPending = 0;
ISESlot_Init(kart->iseSlots[slot], kart, kart->slot, kart->contextSlot, item);
SetAnimState(kart, 1, 0, 1, lbl_806CF07C, lbl_806CF080, lbl_806CF084, lbl_806CF088);
if (kart->characterId == 2 && kart->currentItemId == 0x51) {
kart->hitDir = 3;
kart->face = 0;
} else if (kart->characterId == 2 && kart->currentItemId == 0x75) {
kart->hitDir = 4;
kart->face = 2;
} else if (kart->characterId == 6 && kart->currentItemId == 0x34) {
kart->hitDir = 3;
kart->face = 1;
} else if (kart->characterId == 7 && kart->currentItemId == 0x7A) {
kart->hitDir = 3;
kart->face = 0;
} else if (ItemClass_LookupBounded(kart->currentItemId)->throwType == 0) {
kart->hitDir = 1;
kart->face = 1;
} else {
kart->hitDir = 2;
kart->face = 0;
}
if (GetItemKind(kart->currentItemId) == 9) {
if (kart->currentItemId == 0x6C) {
JObj_SetExpressionByIndex((ExprObj *)kart, 0);
} else if (kart->currentItemId == 0x6D) {
JObj_SetExpressionByIndex((ExprObj *)kart, 1);
} else if (kart->currentItemId == 0x6E) {
JObj_SetExpressionByIndex((ExprObj *)kart, 2);
} else if (kart->currentItemId == 0x6F) {
JObj_SetExpressionByIndex((ExprObj *)kart, 3);
}
kart->showAccessory = 1;
}
kart->spinFrame = -1;
if (kart->fAllDisp != 0) {
if (GetItemKind(kart->currentItemId) == 6) {
kart->fAllDisp->active = 1;
}
if (GetItemKind(kart->currentItemId) == 7) {
kart->fAllDisp->active = 1;
}
if (kart->currentItemId == 0x6F) {
kart->fAllDisp->active = 1;
}
}
if (kart->mslDisp != 0) {
if ((GetItemKind(kart->currentItemId) == 5 || GetItemKind(kart->currentItemId) == 9) &&
kart->currentItemId != 0x6F && (signed char)effect == -1) {
kart->mslDisp->active = 1;
}
}
kart->chargeIconPending = 0;
return 1;
}


/* ==== game/KartItem_CancelIfNotForced.c (0x800404c4) ==== */
#include "game/types/CancelFlag.h"
#include "game/types/CancelKart.h"
void ISESlot_Deactivate(void *slot);
void ItemEffectState_Init(void *state, int id);
void HomingMarker_SetTarget(void *p, int v);
void HomingMarker_Stop(void *p);


int KartItem_CancelIfNotForced(CancelKart *kart) {
int item;
if (kart->currentISESlot == -1) {
return -1;
}
if (kart->equipTimer > 0) {
return -1;
}
item = kart->currentItemId;
if (kart->hitDir != 0) {
CancelCurrentItem(kart);
}
return item;
}


/* ==== game/KartMovement_GetCurrentItemId.c (0x80040600) ==== */
/* the kart (KartDriver); only the current item id is read here */
typedef struct KartMovement {
char _pad_000[0x2C0];
long currentItemId;
} KartMovement;
int KartMovement_GetCurrentItemId(KartMovement *km) {
return km->currentItemId;
}

/* ==== game/KartMovement_Reset.c (0x80040608) ==== */
#include "game/types/CharacterEntry.h"
typedef struct ResetFlag {
unsigned char pad0[4];
unsigned char active;
} ResetFlag;
typedef struct ResetKart {
unsigned char pad000[0xC];
void *character;
unsigned char pad010[0x158 - 0x010];
void *headHappyJoint;
void *headNormalJoint;
void *headSadJoint;
unsigned char pad164[0x174 - 0x164];
unsigned char showAccessory;
unsigned char pad175[0x1B8 - 0x175];
int wallHitTimer;
unsigned char pad1BC[0x1CC - 0x1BC];
float dt;
unsigned char pad1D0[0x1E0 - 0x1D0];
float stunTime;
unsigned char pad1E4[0x1F0 - 0x1E4];
int currentState;
unsigned char pad1F4[4];
int characterId;
unsigned char pad1FC[0x204 - 0x1FC];
unsigned char flag204;
unsigned char flag205;
unsigned char pad206[0x29C - 0x206];
void *accessory;
unsigned char pad2A0[4];
int hitDir;
unsigned char face;
unsigned char pad2A9[0x2B0 - 0x2A9];
unsigned char refusesItems;
unsigned char pad2B1[2];
unsigned char iseActive;
int effectPhase;
unsigned char pad2B8[0x2C0 - 0x2B8];
int currentItemId;
unsigned char pad2C4;
unsigned char finished;
unsigned char pad2C6[2];
int currentISESlot;
unsigned char pad2CC[0x2DC - 0x2CC];
void *iseSlots[20];
void *effectState;
unsigned char pad330[0x35C - 0x330];
ResetFlag *fAllDisp;
ResetFlag *mslDisp;
} ResetKart;
extern const float lbl_806D2574;
extern float lbl_806CF04C;
extern float lbl_806CF050;
extern float lbl_806CF054;
extern float lbl_806CF058;
extern float KartMovement_Reset_data_806CF05C;
extern float KartMovement_Reset_data_806CF060;
extern float KartMovement_Reset_data_806CF064;
extern float KartMovement_Reset_data_806CF068;
extern float lbl_806CF06C;
extern float lbl_806CF070;
extern float lbl_806CF074;
extern float lbl_806CF078;
void ISESlot_Deactivate(void *slot);
void ItemEffectState_Init(void *state, int id);
void HomingMarker_SetTarget(void *p, int v);
void HomingMarker_Stop(void *p);
CharacterEntry *GetCharacterDataEntry(int id);
void JObj_Hide(void *character, void *joint, unsigned int flags);
void JObj_Show(void *character, void *joint, unsigned int flags);


void KartMovement_ResetOnTimeout(ResetKart *kart) {
if (kart->iseActive == 1) {
ISESlot_Deactivate(kart->iseSlots[kart->currentISESlot]);
}
kart->refusesItems = 0;
kart->iseActive = 0;
kart->effectPhase = 0;
kart->currentISESlot = -1;
kart->currentItemId = -1;
kart->flag205 = 0;
if (kart->effectState != 0) {
ItemEffectState_Init(kart->effectState, -1);
}
kart->showAccessory = 0;
HomingMarker_SetTarget(kart->accessory, 0);
HomingMarker_Stop(kart->accessory);
if (kart->fAllDisp != 0) {
kart->fAllDisp->active = 0;
}
if (kart->mslDisp != 0) {
kart->mslDisp->active = 0;
}
HomingMarker_Stop(kart->accessory);
kart->currentState = 0x2B;
kart->stunTime = lbl_806D2540;
kart->dt = lbl_806D2570;
kart->finished = 1;
kart->face = GetCharacterDataEntry(kart->characterId)->timeoutAnim;
if (kart->headHappyJoint != 0) {
JObj_Hide(kart->character, kart->headHappyJoint, 0x10);
}
if (kart->headNormalJoint != 0) {
JObj_Hide(kart->character, kart->headNormalJoint, 0x10);
}
if (kart->headSadJoint != 0) {
JObj_Show(kart->character, kart->headSadJoint, 0x10);
}
}
void KartMovement_ResetOnGoal(ResetKart *kart) {
if (kart->iseActive == 1) {
ISESlot_Deactivate(kart->iseSlots[kart->currentISESlot]);
}
kart->refusesItems = 0;
kart->iseActive = 0;
kart->effectPhase = 0;
kart->currentISESlot = -1;
kart->currentItemId = -1;
kart->flag205 = 0;
if (kart->effectState != 0) {
ItemEffectState_Init(kart->effectState, -1);
}
kart->showAccessory = 0;
HomingMarker_SetTarget(kart->accessory, 0);
HomingMarker_Stop(kart->accessory);
if (kart->fAllDisp != 0) {
kart->fAllDisp->active = 0;
}
if (kart->mslDisp != 0) {
kart->mslDisp->active = 0;
}
HomingMarker_Stop(kart->accessory);
kart->currentState = 0x2A;
kart->flag204 = 0;
kart->stunTime = lbl_806D2540;
kart->dt = lbl_806D2570;
kart->finished = 1;
kart->face = GetCharacterDataEntry(kart->characterId)->goalAnim;
if (kart->headHappyJoint != 0) {
JObj_Show(kart->character, kart->headHappyJoint, 0x10);
}
if (kart->headNormalJoint != 0) {
JObj_Hide(kart->character, kart->headNormalJoint, 0x10);
}
if (kart->headSadJoint != 0) {
JObj_Hide(kart->character, kart->headSadJoint, 0x10);
}
}
int ItemHit_CommonKnockdown(ResetKart *kart) {
if (kart->currentState != 0) {
return 0;
}
if (kart->hitDir != 0) {
return 0;
}
SetAnimState(kart, 0x25, 0, 1, lbl_806CF06C, lbl_806CF070, lbl_806CF074, lbl_806CF078);
return 1;
}
int SetAnimWallHitA(ResetKart *kart) {
if (kart->currentState != 0) {
return 0;
}
if (kart->wallHitTimer != 0) {
return 0;
}
if (kart->currentItemId == 0x51) {
return 0;
}
if (kart->hitDir == 0) {
SetAnimState(kart, 0x21, 0, 1, KartMovement_Reset_data_806CF05C, KartMovement_Reset_data_806CF060, KartMovement_Reset_data_806CF064, lbl_806D2574 + KartMovement_Reset_data_806CF068);
} else if (kart->hitDir == 3) {
SetAnimState(kart, 0x23, 0, 1, KartMovement_Reset_data_806CF05C, KartMovement_Reset_data_806CF060, KartMovement_Reset_data_806CF064, KartMovement_Reset_data_806CF068);
} else if (kart->hitDir == 4) {
SetAnimState(kart, 0x24, 0, 1, KartMovement_Reset_data_806CF05C, KartMovement_Reset_data_806CF060, KartMovement_Reset_data_806CF064, KartMovement_Reset_data_806CF068);
} else {
SetAnimState(kart, 0x22, 0, 1, KartMovement_Reset_data_806CF05C, KartMovement_Reset_data_806CF060, KartMovement_Reset_data_806CF064, lbl_806D2574 + KartMovement_Reset_data_806CF068);
}
kart->stunTime = lbl_806D2574;
kart->wallHitTimer = 0x3C;
return 1;
}
int SetAnimWallHitB(ResetKart *kart) {
if (kart->currentState != 0) {
return 0;
}
if (kart->wallHitTimer != 0) {
return 0;
}
if (kart->currentItemId == 0x51) {
return 0;
}
if (kart->hitDir == 0) {
SetAnimState(kart, 0x21, 0, 1, KartMovement_Reset_data_806CF05C, KartMovement_Reset_data_806CF060, KartMovement_Reset_data_806CF064, KartMovement_Reset_data_806CF068);
} else if (kart->hitDir == 3) {
SetAnimState(kart, 0x23, 0, 1, KartMovement_Reset_data_806CF05C, KartMovement_Reset_data_806CF060, KartMovement_Reset_data_806CF064, KartMovement_Reset_data_806CF068);
} else if (kart->hitDir == 4) {
SetAnimState(kart, 0x24, 0, 1, KartMovement_Reset_data_806CF05C, KartMovement_Reset_data_806CF060, KartMovement_Reset_data_806CF064, KartMovement_Reset_data_806CF068);
} else {
SetAnimState(kart, 0x22, 0, 1, KartMovement_Reset_data_806CF05C, KartMovement_Reset_data_806CF060, KartMovement_Reset_data_806CF064, KartMovement_Reset_data_806CF068);
}
kart->stunTime = lbl_806D2540;
kart->wallHitTimer = 0x3C;
return 1;
}
int SetAnimSpin(ResetKart *kart) {
if (kart->currentState != 0) {
return 0;
}
if (kart->hitDir == 0) {
SetAnimState(kart, 0x18, 0, 1, lbl_806CF04C, lbl_806CF050, lbl_806CF054, lbl_806CF058);
} else if (kart->hitDir == 3) {
SetAnimState(kart, 0x1A, 0, 1, lbl_806CF04C, lbl_806CF050, lbl_806CF054, lbl_806CF058);
} else if (kart->hitDir == 4) {
SetAnimState(kart, 0x1B, 0, 1, lbl_806CF04C, lbl_806CF050, lbl_806CF054, lbl_806CF058);
} else {
SetAnimState(kart, 0x19, 0, 1, lbl_806CF04C, lbl_806CF050, lbl_806CF054, lbl_806CF058);
}
return 1;
}


/* ==== game/KartReaction.c (0x80040c24) ==== */
typedef unsigned char u8;
typedef int s32;
#include "game/types/Quat.h"
#include "game/types/Vec3.h"
struct Vec3;
typedef struct HSD_JObj HSD_JObj;
#include "game/types/HSD_JObj.h"
struct HSD_JObj;
struct ItemEffectBus;
struct KartHelper;
typedef struct KartDriverView KartDriverView;
/* The C view of KartDriver (game/types/KartDriver.h). Its Normal3D, Accessory,
 * EffectState, DriverTail and TireFX pointers are void * here: those are C++
 * types the later C++ part defines, and a tag first declared in C mode cannot
 * be defined there. */
struct KartDriverView {
void *model;
void *lodMid;
void *lodFar;
void *driver;
void *animation;
void *other;
void *shadow;
void *accessory;
void *ponytail;
void *parts[49];
struct HSD_JObj *wheel[4];
void *ground[4];
void *barJoint;
void *engine;
void *body;
void *mufflerL;
void *mufflerR;
void *handNull;
void *teresa;
void *info;
void *head;
void *fireJoint;
void *handGoo;
void *handPa;
void *handFinJoint;
void *bazookaItemJoint;
void *bazookaBananaJoint;
void *bazookaPoisonBananaJoint;
void *bazookaDashMushroomJoint;
void *bazookaKillerJoint;
void *ponytailJoint;
void *positionJoint;
void *headHappyJoint;
void *headNormalJoint;
void *headSadJoint;
struct HSD_JObj *suspensionJoint;
struct HSD_JObj *propellerJoint;
struct HSD_JObj *wingJoint;
float baseRotZ;
unsigned char showAccessory;
unsigned char pad_175[0x3];
int a178;
void *matrixSource;
unsigned char pad_180[0x68];
int visible;
unsigned char pad_1EC[0x4];
long currentState;
int slot;
int chara;
unsigned char pad_1FC[0x8];
unsigned char flag204;
unsigned char pad_205[0x13];
int contextSlot;
unsigned char pad_21C[0x10];
int a22C;
unsigned char pad_230[0x8];
int visible_238;
int airState;
int lap;
unsigned char pad_244[0x4];
void *raceSlot;
int a24C;
unsigned char pad_250[0x4C];
void *driver_29C;
unsigned char pad_2A0[0x11];
unsigned char noItems;
unsigned char pad_2B2[0xE];
long currentItemId;
unsigned char pad_2C4[0x8];
int coins;
unsigned char forceDraw;
unsigned char pad_2D1[0xB];
void *seSlots[10];
struct ItemEffectBus *itemBus;
unsigned char pad_308[0x4];
void *tireFX;
unsigned char pad_310[0x8];
float bouncePhase;
float sway;
float swayPhase;
float engineRestY;
float bodyRestY;
void *effectState;
unsigned char pad_330[0x8];
float velocity[3];
void *tail;
unsigned char pad_348[0x14];
struct KartHelper *fAllDisp;
struct KartHelper *mslDisp;
unsigned char pad_364[0x4];
unsigned char freezeAnim;
unsigned char pad_369[0xB];
int rubDispId;
struct KartHelper *rubDisp;
unsigned char pad_37C[0x4];
struct KartHelper *rubStar;
};
extern float lbl_806CF01C;
extern float lbl_806CF020;
extern float lbl_806CF024;
extern float lbl_806CF028;
extern float KartReaction_Side_data_806CF02C;
extern float KartReaction_Side_data_806CF030;
extern float KartReaction_Side_data_806CF034;
extern float KartReaction_Side_data_806CF038;
extern float KartReaction_Front_data_806CF03C;
extern float KartReaction_Front_data_806CF040;
extern float KartReaction_Front_data_806CF044;
extern float KartReaction_Front_data_806CF048;


int KartReaction_Front(KartDriverView *self) {
if (self->flag204 == 0) {
return 0;
}
if (self->currentState != 0) {
return 0;
}
if (self->currentItemId == 0x51) {
return 0;
}
SetAnimState(self, 0x16, 0, 1, KartReaction_Front_data_806CF03C, KartReaction_Front_data_806CF040, KartReaction_Front_data_806CF044, KartReaction_Front_data_806CF048);
return 1;
}
int KartReaction_Side(KartDriverView *self) {
if (self->flag204 == 0) {
return 0;
}
if (self->currentState != 0) {
return 0;
}
if (self->currentItemId == 0x51) {
return 0;
}
SetAnimState(self, 0x15, 0, 1, KartReaction_Side_data_806CF02C, KartReaction_Side_data_806CF030, KartReaction_Side_data_806CF034, KartReaction_Side_data_806CF038);
return 1;
}
int KartReaction_Rear(KartDriverView *self) {
if (self->flag204 == 0) {
return 0;
}
if (self->currentItemId == 0x51) {
return 0;
}
SetAnimState(self, 0x14, 0, 1, lbl_806CF01C, lbl_806CF020, lbl_806CF024, lbl_806CF028);
return 1;
}


/* ==== game/KartDriver_GetJointPosition.c (0x80040d84) ==== */
struct HSD_JObj;
struct ItemEffectBus;
struct KartHelper;
typedef float Mtx[3][4];
extern float (*KartDriver_GetJointByIdx_p6(KartDriverView *self, int idx))[4];
static inline float (*KartDriver_GetRootMtx(KartDriverView *self))[4]
{
if (self->model == 0 || self->driver == 0) {
return 0;
}
return (float (*)[4])Object_GetJObjLocalMatrix(self->model);
}
void KartDriver_GetJointPosition(KartDriverView *self, int idx, float *out)
{
float (*mtx)[4];
if (idx == -1) {
mtx = KartDriver_GetRootMtx(self);
} else {
mtx = KartDriver_GetJointByIdx_p6(self, idx);
}
out[0] = mtx[0][3];
out[1] = mtx[1][3];
out[2] = mtx[2][3];
}

/* ==== game/KartDriver_GetJointMatrix4x3.c (0x80040dfc) ==== */
extern float (*KartDriver_GetJointByIdx_p7(KartDriverView *self, int idx))[4];
extern void PSMTX44Identity(float m[4][4]);
void KartDriver_GetJointMatrix4x3(KartDriverView *self, int idx, float out[4][4])
{
float (*m)[4] = KartDriver_GetJointByIdx_p7(self, idx);
PSMTX44Identity(out);
out[0][0] = m[0][0];
out[0][1] = m[1][0];
out[0][2] = m[2][0];
out[1][0] = m[0][1];
out[1][1] = m[1][1];
out[1][2] = m[2][1];
out[2][0] = m[0][2];
out[2][1] = m[1][2];
out[2][2] = m[2][2];
out[3][0] = m[0][3];
out[3][1] = m[1][3];
out[3][2] = m[2][3];
}

/* ==== game/KartDriver_GetJointByIdx.c (0x80040e9c) ==== */
typedef struct HSD_AObj HSD_AObj;
typedef struct HSD_DObj HSD_DObj;
typedef struct HSD_RObj HSD_RObj;
extern void HSD_AObjReqAnim(HSD_AObj* aobj, float frame);
extern void HSD_DObjReqAnimAllByFlags(HSD_DObj* dobj, float frame, unsigned int flags);
extern void HSD_RObjReqAnimAllByFlags(HSD_RObj* robj, float frame, unsigned int flags);
void HSD_JObjReqAnimByFlags(HSD_JObj* jobj, unsigned int flags, float frame);
typedef struct KartDriverJoints {
unsigned char pad000[0xE8];
HSD_JObj *joints[18];
} KartDriverJoints;
extern char lbl_806D2548[7];
extern char lbl_806D2550[5];
extern void __assert(const char *file, int line, const char *expr);
extern void HSD_JObjSetupMatrixSub(HSD_JObj *jobj);
static inline unsigned char HSD_JObjMtxIsDirty_p8(HSD_JObj *jobj)
{
unsigned char result;
if (jobj == 0) {
__assert(lbl_806D2548, 0x25D, lbl_806D2550);
}
result = 0;
if (!(jobj->flags & 0x00800000) && (jobj->flags & 0x40)) {
result = 1;
}
return result;
}
static inline float (*JointMatrix_p8(HSD_JObj *jobj))[4]
{
return jobj == 0 ? 0 : HSD_JObjGetMtxPtr(jobj);
}


float (*KartDriver_GetJointByIdx_p8(KartDriverJoints *driver, int idx))[4]
{
if (idx == 0) {
return JointMatrix_p8(driver->joints[0]);
}
if (idx == 1) {
return JointMatrix_p8(driver->joints[1]);
}
if (idx == 2) {
return JointMatrix_p8(driver->joints[2]);
}
if (idx == 3) {
return JointMatrix_p8(driver->joints[3]);
}
if (idx == 4) {
return JointMatrix_p8(driver->joints[4]);
}
if (idx == 5) {
return JointMatrix_p8(driver->joints[5]);
}
if (idx == 6) {
return JointMatrix_p8(driver->joints[6]);
}
if (idx == 7) {
return JointMatrix_p8(driver->joints[7]);
}
if (idx == 8) {
return JointMatrix_p8(driver->joints[9]);
}
if (idx == 9) {
return JointMatrix_p8(driver->joints[10]);
}
if (idx == 12) {
return JointMatrix_p8(driver->joints[13]);
}
if (idx == 13) {
return JointMatrix_p8(driver->joints[14]);
}
if (idx == 14) {
return JointMatrix_p8(driver->joints[15]);
}
if (idx == 15) {
return JointMatrix_p8(driver->joints[16]);
}
if (idx == 16 && driver->joints[17] != 0) {
return JointMatrix_p8(driver->joints[17]);
}
if (idx == 10) {
return JointMatrix_p8(driver->joints[11]);
}
if (idx == 11) {
return JointMatrix_p8(driver->joints[12]);
}
return 0;
}


/* ==== game/KartDriver_GetKartRootMtx.c (0x80041748) ==== */
struct HSD_JObj;
struct ItemEffectBus;
struct KartHelper;
void *KartDriver_GetKartRootMtx(KartDriverView *self)
{
if (self->model == 0 || self->driver == 0) {
return 0;
}
return Object_GetJObjLocalMatrix(self->model);
}

/* ==== game/KartDriver_SetJointPosY_Slot3d.c (0x8004178c) ==== */
struct HSD_JObj;
struct ItemEffectBus;
struct KartHelper;
extern void __assert(const char *file, int line, const char *cond);
extern void HSD_JObjSetMtxDirtySub(HSD_JObj *jobj);
static inline int HSD_JObjMtxIsDirty_i(HSD_JObj *jobj)
{
unsigned char result;
if (!jobj) {
__assert(lbl_806D2548, 0x25d, lbl_806D2550);
}
result = 0;
if (!(jobj->flags & 0x00800000) && (jobj->flags & 0x40)) {
result = 1;
}
return result;
}
static inline void HSD_JObjSetTranslateY(HSD_JObj *jobj, float y)
{
if (!jobj) {
__assert(lbl_806D2548, 0x3c6, lbl_806D2550);
}
jobj->translate.y = y;
if (!(jobj->flags & 0x02000000)) {
if (jobj != 0 && !HSD_JObjMtxIsDirty_i(jobj)) {
HSD_JObjSetMtxDirtySub(jobj);
}
}
}
int KartDriver_SetJointPosY_Slot3d(KartDriverView *self, float y)
{
HSD_JObj *jobj;
if (self->model == 0 || self->driver == 0) {
return 0;
}
jobj = self->wheel[3];
if (jobj != 0) {
HSD_JObjSetTranslateY(jobj, y);
}
return 1;
}

/* ==== game/KartDriver_SetJointPosY_Slot3c.c (0x80041858) ==== */
struct Vec3;
struct HSD_JObj;
struct ItemEffectBus;
struct KartHelper;
int KartDriver_SetJointPosY_Slot3c(KartDriverView *self, float y)
{
HSD_JObj *jobj;
if (self->model == 0 || self->driver == 0) {
return 0;
}
jobj = self->wheel[2];
if (jobj != 0) {
HSD_JObjSetTranslateY(jobj, y);
}
return 1;
}

/* ==== game/KartDriver_SetJointPosY_Slot3b.c (0x80041924) ==== */
struct Vec3;
struct HSD_JObj;
struct ItemEffectBus;
struct KartHelper;
int KartDriver_SetJointPosY_Slot3b(KartDriverView *self, float y)
{
HSD_JObj *jobj;
if (self->model == 0 || self->driver == 0) {
return 0;
}
jobj = self->wheel[1];
if (jobj != 0) {
HSD_JObjSetTranslateY(jobj, y);
}
return 1;
}

/* ==== game/KartDriver_SetJointPosY_Slot3a.c (0x800419f0) ==== */
struct Vec3;
struct HSD_JObj;
struct ItemEffectBus;
struct KartHelper;
int KartDriver_SetJointPosY_Slot3a(KartDriverView *self, float y)
{
HSD_JObj *jobj;
if (self->model == 0 || self->driver == 0) {
return 0;
}
jobj = self->wheel[0];
if (jobj != 0) {
HSD_JObjSetTranslateY(jobj, y);
}
return 1;
}

/* ==== game/KartDriver_SetEulerY_4Joints_LastMirrored.c (0x80041abc) ==== */
struct Vec3;
struct HSD_JObj;
struct ItemEffectBus;
struct KartHelper;
static inline void HSD_JObjSetRotationY(HSD_JObj *jobj, float y)
{
if (!jobj) {
__assert(lbl_806D2548, 0x2b8, lbl_806D2550);
}
if (jobj->flags & 0x20000) {
__assert(lbl_806D2548, 0x2b9, KartDriver_InitFull_rodata_802EADBC);
}
jobj->rotate.y = y;
if (!(jobj->flags & 0x02000000)) {
if (jobj != 0 && !HSD_JObjMtxIsDirty(jobj)) {
HSD_JObjSetMtxDirtySub(jobj);
}
}
}


int KartDriver_SetEulerY_4Joints_LastMirrored(KartDriverView *self, float y)
{
if (self->model == 0 || self->driver == 0) {
return 0;
}
if (self->wheel[0] != 0) {
HSD_JObjSetRotationY(self->wheel[0], y);
}
if (self->wheel[1] != 0) {
HSD_JObjSetRotationY(self->wheel[1], y);
}
if (self->suspensionJoint != 0) {
HSD_JObjSetRotationY(self->suspensionJoint, y);
}
if (self->wingJoint != 0) {
HSD_JObjSetRotationY(self->wingJoint, -y);
}
return 1;
}


/* ==== game/KartDriver_SetUniformScale_4Wheels.c (0x80041d80) ==== */
struct Vec3;
struct HSD_JObj;
struct ItemEffectBus;
struct KartHelper;
static inline void HSD_JObjSetScaleUniform(HSD_JObj *jobj, float s)
{
if (!jobj) {
__assert(lbl_806D2548, 0x316, lbl_806D2550);
}
jobj->scale.x = s;
jobj->scale.y = s;
jobj->scale.z = s;
if (!(jobj->flags & 0x02000000)) {
if (jobj != 0 && !HSD_JObjMtxIsDirty(jobj)) {
HSD_JObjSetMtxDirtySub(jobj);
}
}
}
int KartDriver_SetUniformScale_4Wheels(KartDriverView *self, float s)
{
if (self->model == 0 || self->driver == 0) {
return 0;
}
if (self->wheel[0] != 0) {
HSD_JObjSetScaleUniform(self->wheel[0], s);
}
if (self->wheel[1] != 0) {
HSD_JObjSetScaleUniform(self->wheel[1], s);
}
if (self->wheel[2] != 0) {
HSD_JObjSetScaleUniform(self->wheel[2], s);
}
if (self->wheel[3] != 0) {
HSD_JObjSetScaleUniform(self->wheel[3], s);
}
return 1;
}

/* ==== game/KartDriver_TriggerSlotC3Action.c (0x80041fe0) ==== */
struct HSD_JObj;
struct ItemEffectBus;
struct KartHelper;
extern void KartTireFX_AddYaw(void *tireFX, float value);
int KartDriver_TriggerSlotC3Action(KartDriverView *self, float value)
{
if (self->model == 0 || self->driver == 0) {
return 0;
}
if (self->tireFX != 0) {
KartTireFX_AddYaw(self->tireFX, value);
}
return 1;
}

/* ==== game/KartDriver_TickAction_79234.c (0x80042030) ==== */
struct HSD_JObj;
struct ItemEffectBus;
struct KartHelper;
extern void KartTireFX_AddPitch(void *tireFX, float value);
int KartDriver_TickAction_79234(KartDriverView *self, float value)
{
if (self->model == 0 || self->driver == 0) {
return 0;
}
if (self->tireFX != 0) {
KartTireFX_AddPitch(self->tireFX, value);
}
return 1;
}

/* ==== game/KartDriver_TickAction_79244.c (0x80042080) ==== */
struct HSD_JObj;
struct ItemEffectBus;
struct KartHelper;
extern void KartTireFX_AddSpinBoth(void *tireFX, float value);
int KartDriver_TickAction_79244(KartDriverView *self, float value)
{
if (self->model == 0 || self->driver == 0) {
return 0;
}
if (self->tireFX != 0) {
KartTireFX_AddSpinBoth(self->tireFX, value);
}
return 1;
}

/* ==== game/KartDriver_TickAction_79260.c (0x800420d0) ==== */
struct HSD_JObj;
struct ItemEffectBus;
struct KartHelper;
extern void KartTireFX_SetYaw(void *tireFX, float value);
int KartDriver_TickAction_79260(KartDriverView *self, float value)
{
if (self->model == 0 || self->driver == 0) {
return 0;
}
if (self->tireFX != 0) {
KartTireFX_SetYaw(self->tireFX, value);
}
return 1;
}

/* ==== game/KartDriver_TickAction_79268_AndSetSlot5aEulerZ.c (0x80042120) ==== */
struct Vec3;
struct HSD_JObj;
struct ItemEffectBus;
struct KartHelper;
extern void KartTireFX_SetPitch(void *fx, float pitch);
static inline void HSD_JObjSetRotationZ(HSD_JObj *jobj, float z)
{
if (!jobj) {
__assert(lbl_806D2548, 0x2cc, lbl_806D2550);
}
if (jobj->flags & 0x20000) {
__assert(lbl_806D2548, 0x2cd, KartDriver_InitFull_rodata_802EADBC);
}
jobj->rotate.z = z;
if (!(jobj->flags & 0x02000000)) {
if (jobj != 0 && !HSD_JObjMtxIsDirty(jobj)) {
HSD_JObjSetMtxDirtySub(jobj);
}
}
}
int KartDriver_TickAction_79268_AndSetSlot5aEulerZ(KartDriverView *self, float pitch)
{
HSD_JObj *jobj;
if (self->model == 0 || self->driver == 0) {
return 0;
}
if (self->tireFX != 0) {
KartTireFX_SetPitch(self->tireFX, pitch);
}
jobj = self->propellerJoint;
if (jobj != 0) {
HSD_JObjSetRotationZ(jobj, self->baseRotZ + pitch);
}
return 1;
}

/* ==== game/KartDriver_TickAction_78778.c (0x80042238) ==== */
struct HSD_JObj;
struct ItemEffectBus;
struct KartHelper;
extern void KartTireFX_SetRollPair_Joints88_90(void *tireFX, int value);
int KartDriver_TickAction_78778(KartDriverView *self, int value)
{
if (self->model == 0 || self->driver == 0) {
return 0;
}
if (self->tireFX != 0) {
KartTireFX_SetRollPair_Joints88_90(self->tireFX, value);
}
return 1;
}

/* ==== game/KartDriver_TickAction_78a3c.c (0x80042288) ==== */
struct HSD_JObj;
struct ItemEffectBus;
struct KartHelper;
extern void KartTireFX_SetRollPair_Joints84_8c(void *tireFX, int value);
int KartDriver_TickAction_78a3c(KartDriverView *self, int value)
{
if (self->model == 0 || self->driver == 0) {
return 0;
}
if (self->tireFX != 0) {
KartTireFX_SetRollPair_Joints84_8c(self->tireFX, value);
}
return 1;
}

/* ==== game/KartDriver_TickAction_78d00.c (0x800422d8) ==== */
struct HSD_JObj;
struct ItemEffectBus;
struct KartHelper;
extern void KartTireFX_SetVisibleAll4Wheels(void *tireFX, int value);
int KartDriver_TickAction_78d00(KartDriverView *self, int value)
{
if (self->model == 0 || self->driver == 0) {
return 0;
}
if (self->tireFX != 0) {
KartTireFX_SetVisibleAll4Wheels(self->tireFX, value);
}
return 1;
}

/* ==== game/KartDriver_GetJObjRootIfReady.c (0x80042328) ==== */
typedef struct KartDriverJObjView {
void *root;
char pad4[8];
void *ready;
} KartDriverJObjView;
void *KartDriver_GetJObjRootIfReady(KartDriverJObjView *self)
{
void *root = self->root;
if (root == 0 || self->ready == 0) {
return 0;
}
return root;
}

/* ==== game/KartDriver_Render.c (0x80042350) ==== */
#include "game/types/Vec.h"
typedef unsigned long long ItemEffectMask;
typedef struct ItemEffectBus {
void *driver;
unsigned char bonkPending;
unsigned char pad05[3];
unsigned int eventFlags;
unsigned int pad0C;
ItemEffectMask mask;
ItemEffectMask snapshot;
unsigned char positionPending;
unsigned char pad21[3];
float timer24;
float timer28;
int actionMode;
float position[3];
float bonkPosition[3];
float timer48;
int pad4C;
int tornadoCooldown;
} ItemEffectBus;
struct HSD_JObj;
struct ItemEffectBus;
struct KartHelper;
extern void *GetCourseScene3D(void);
extern void CObj_GetEyePosition(void *scene, Vec *out);
extern void Object_GetJObjPositionVec(void *obj, Vec *out);
extern float PSVECSquareDistance(const Vec *a, const Vec *b);
extern unsigned char Cull_SphereInFrustum(Vec *pos, float radius);
extern unsigned char IsRaceStarted(void);
extern void Object_RenderJObjTree(void *obj, int flags);
extern void KartTireFX_ApplyAndRender(void *fx);
extern void Object_DriveAnimMatrix(void *obj);
extern void Update__10clFAllDispFv(void *obj);
extern void Draw__9clMslDispFv(void *obj);
static inline unsigned char KartDriver_IsHidden(KartDriverView *self)
{
return (self->itemBus->mask & 0x8000000000ULL) == 0 ? 0 : 1;
}


int KartDriver_Render(KartDriverView *self, int mode)
{
Vec pos;
Vec camPos;
float dist;
if (self->forceDraw == 0 && KartDriver_IsHidden(self) == 1) {
return 1;
}
if (self->visible == 0) {
return 0;
}
if (self->model == 0 || self->driver == 0) {
return 0;
}
CObj_GetEyePosition(GetCourseScene3D(), &camPos);
Object_GetJObjPositionVec(self->model, &pos);
dist = PSVECSquareDistance(&pos, &camPos);
if (dist >= 2560000.0f) {
return 1;
}
if (!Cull_SphereInFrustum(&pos, 11.0f)) {
return 1;
}
if (!IsRaceStarted()) {
if (mode == 0 || mode == 1 || mode == 4) {
Object_RenderJObjTree(self->model, 7);
if (self->tireFX != 0) {
KartTireFX_ApplyAndRender(self->tireFX);
}
}
} else if (self->lodFar != 0 && dist >= 78400.0f) {
if (mode == 0 || mode == 1 || mode == 4) {
Object_BindMatrixSource(self->lodFar, self->matrixSource, 0);
Object_DriveAnimMatrix(self->lodFar);
Object_RenderJObjTree(self->lodFar, 7);
}
} else if (self->lodMid != 0 && dist >= 40000.0f) {
if (mode == 0 || mode == 1 || mode == 4) {
Object_BindMatrixSource(self->lodMid, self->matrixSource, 0);
Object_DriveAnimMatrix(self->lodMid);
Object_RenderJObjTree(self->lodMid, 7);
}
} else {
if (mode == 0 || mode == 1 || mode == 4) {
Object_RenderJObjTree(self->model, 7);
}
if (mode == 0 || mode == 2) {
if (self->tireFX != 0) {
KartTireFX_ApplyAndRender(self->tireFX);
}
}
}
if (mode == 0 || mode == 1 || mode == 3) {
Object_RenderJObjTree(self->driver, 7);
if (self->accessory != 0 && self->showAccessory != 0) {
Object_RenderJObjTree(self->accessory, 7);
}
if (self->ponytailJoint != 0 && self->ponytail != 0) {
Object_RenderJObjTree(self->ponytail, 7);
}
if (self->fAllDisp != 0) {
Update__10clFAllDispFv(self->fAllDisp);
}
if (self->mslDisp != 0) {
Draw__9clMslDispFv(self->mslDisp);
}
}
return 1;
}


/* ==== game/KartDriver_RenderTimed.c (0x80042610) ==== */
C_REGION_END
#pragma cplusplus on

extern "C"{
unsigned int OSGetTick(void);
void Profiler_RecordFrame(int slot, float value);
int KartDriver_Render_p26(void *driver, int mode, int context);
extern const float lbl_806D25E0;
}
class ScopedTimer {
public:
inline ScopedTimer(int slot)
{
m_slot = slot;
m_startTick = OSGetTick();
}
inline ~ScopedTimer()
{
Profiler_RecordFrame(m_slot,
(float)(((OSGetTick() - m_startTick) * 8) /
((*(unsigned int *)0x800000F8 / 4) / 125000)) / lbl_806D25E0);
}
private:
unsigned int m_startTick;
volatile int m_slot;
};
extern "C"void KartDriver_RenderTimed(void *driver, int mode, int context)
{
ScopedTimer timer(23);
KartDriver_Render_p26(driver, mode, context);
}


/* ==== game/RenderObj_ItemStateMachine.cpp (0x800426c8) ==== */
void HSD_JObjReqAnimByFlags(HSD_JObj* jobj, unsigned int flags, float frame);
#include "game/types/Vec3f.h"
struct RenderFlags { char pad[0x10]; unsigned long long bits; };
struct RenderVisibility { char pad[0x14]; unsigned char a, b; };
struct RenderOverlay { char pad[4]; unsigned char active; char pad5[3]; float x, y; };
struct RenderItemState {
void * root;
char pad004[0x8];
void * output;
void * primary;
void * secondary;
void * accessory;
char pad01c[0x4];
void * effect;
void * animations[49];
char pad0e8[0x20];
HSD_JObj * bounceJoint;
HSD_JObj * leftJoint;
HSD_JObj * rightJoint;
char pad114[0x1C];
HSD_JObj * face0;
HSD_JObj * face1;
HSD_JObj * face2;
char pad13c[0x14];
HSD_JObj * effectJoint;
HSD_JObj * bindingJoint;
char pad158[0x10];
void * propellerJoint;
char pad16c[0x4];
float baseRotZ;
char pad174[0x8];
float (*worldMatrix)[4];
float matrix[3][4];
char pad1b0[0x8];
int countdown;
char pad1bc[0x4];
float steering;
float smoothSteering;
float turnBlend;
float frameStep;
float blendStep;
float stateBlend;
float returnBlendStep;
float returnBlend;
float frame;
float frameEnd;
int active;
int previousState;
int state;
char pad1f4[0x4];
int character;
char pad1fc[0x8];
unsigned char stateDone;
unsigned char cleanup;
char pad206[0x96];
void * itemDisplay;
char pad2a0[0x4];
int animIndex;
signed char face;
signed char lastFace;
char pad2aa[0x7];
unsigned char noItems;
unsigned char noItemsClearPending;
char pad2b3[0xD];
int item;
char pad2c4[0xC];
unsigned char hasSecondary;
char pad2d1[0x3];
float turnTransition;
int turnBank;
void * slots[10];
RenderFlags * flags;
char pad308[0x4];
void * tireFx;
char pad310[0x8];
float bouncePhase;
float sway;
float swayPhase;
float leftY;
float rightY;
void * itemEffects;
char pad330[0x8];
Vec3f velocity;
RenderVisibility * visibility;
char pad348[0x14];
void * fAllDisp;
RenderOverlay * overlay;
char pad364[0x4];
unsigned char freezeAnim;
char pad369[0xB];
int rubDispId;
void * rubDisp;
float idleFrameStep;
void * rubStar;
};
extern "C"{
unsigned int OSGetTick(void);
void Profiler_RecordFrame(int, float);
void C_MTXTrans(Mtx, float, float, float);
void C_MTXConcat(const Mtx, const Mtx, Mtx);
void PSMTXCopy(const Mtx, Mtx);
void Object_DriveAnimMatrix(void *);
void Object_DriveAnimAndSkin(void *, float, float, void *);
HSD_JObj *Archive_GetRootJObj(void *);
void ObjectTree_BlendOrCopy_Timed(void *, HSD_JObj *, HSD_JObj *, float, HSD_JObj *);
CharacterEntry *GetCharacterDataEntry(int);
void clNormal3D_Exec(void *);
void Object_SetAnimBinding(void *, const Mtx, int);
void HSD_JObjSetupMatrixSub(HSD_JObj *);
void HSD_JObjSetMtxDirtySub(HSD_JObj *);
void __assert(const char *, int, const char *);
void JObj_Hide(void *, void *, unsigned int);
void JObj_Show(void *, void *, unsigned int);
float LUT_Sin12Bit(float);
void KartTireFX_AddSpinBoth(void *, float);
/* _p27/_p28 below: both are defined in this merged unit; called by their own
 * names the compiler would inline them, which the original separate TUs
 * could not. tools/extab_user_renames.json links them to the real symbols. */
void KartDriver_SetEulerY_4Joints_LastMirrored_p27(RenderItemState *, float);
void ItemEffectMgr_TickPickLowestTimer(void *);
void HomingMarker_SetTarget(void *, int);
void HomingMarker_Start(void *);
void HomingMarker_Stop(void *);
unsigned char ISESlot_IsActive(void *);
void ISESlot_FrameUpdate(void *);
float Object_GetField8(void *);
void Object_SetField8_10_14(void *, float, float, float);
void Draw__10clFAllDispFv(void *);
void *GetCourseScene3D(void);
float (*CObj_GetViewMatrix_Cached(void *))[4];
void Vec3_Normalize(Vec3f *, Vec3f *);
void Update__9clMslDispFv(void *);
void Update__9clRubDispFv(void *);
void clRubStar_Update(void *);
extern unsigned char g_finalLapCoinJumpEnabled;
extern float lbl_806CF018;
extern const float lbl_806D2540, lbl_806D256C, lbl_806D2570;
extern const float lbl_806D2574, lbl_806D257C, lbl_806D2590;
extern const float lbl_806D25B8, lbl_806D25CC, lbl_806D25E0;
extern const float lbl_806D25F0, lbl_806D25F4, lbl_806D25F8, lbl_806D25FC;
extern const float lbl_806D2600, lbl_806D2604, lbl_806D2608, lbl_806D260C;
extern const float lbl_806D2610, lbl_806D2614, lbl_806D2618;
extern const double lbl_806D2620;
extern const float lbl_806D2628, lbl_806D262C, lbl_806D2630;
extern const float lbl_806D2634, lbl_806D2638;
}
/* ScopedTimer: the class of the KartDriver_RenderTimed section (one weak destructor per unit) */
static inline unsigned char MatrixDirty(HSD_JObj *joint) {
unsigned int flags;
unsigned char dirty;
if (!joint) __assert(lbl_806D2548, 0x25D, lbl_806D2550);
flags = joint->flags;
dirty = 0;
if (!(flags & 0x00800000) && (flags & 0x40)) dirty = 1;
return dirty;
}
static inline float (*JointMatrix_p27(HSD_JObj *joint))[4] {
if (!joint) __assert(lbl_806D2548, 0x47C, lbl_806D2550);
if (joint && MatrixDirty(joint)) HSD_JObjSetupMatrixSub(joint);
return joint->mtx;
}
static inline void SetJointY(HSD_JObj *joint, float value) {
if (!joint) __assert(lbl_806D2548, 0x3C6, lbl_806D2550);
joint->translate.y = value;
if (!(joint->flags & 0x02000000) && joint && !MatrixDirty(joint))
HSD_JObjSetMtxDirtySub(joint);
}
extern "C"int RenderObj_ItemStateMachine(RenderItemState *obj, int arg, float steering, float spin) {
float neutralFrame;
if (!obj->root || !obj->output) return 0;
if (obj->active == 0) return 0;
if (obj->active > 0) --obj->active;
if (obj->noItemsClearPending == 1) {
obj->noItemsClearPending = 0;
obj->noItems = 0;
}
RenderVisibility *visibility = obj->visibility;
visibility->a = 0;
visibility->b = 0;
C_MTXTrans(obj->matrix, lbl_806D2540, lbl_806D2540, lbl_806D2540);
C_MTXConcat(obj->worldMatrix, obj->matrix, obj->matrix);
Object_DriveAnimMatrix(obj->root);
if (obj->steering > steering) {
if ((obj->steering -= lbl_806CF018) < steering) obj->steering = steering;
} else {
if ((obj->steering += lbl_806CF018) > steering) obj->steering = steering;
}
obj->steering = steering;
if (obj->smoothSteering > steering) {
if ((obj->smoothSteering -= lbl_806CF018) < steering) obj->smoothSteering = steering;
} else {
if ((obj->smoothSteering += lbl_806CF018) > steering) obj->smoothSteering = steering;
}
if (lbl_806D25F0 < obj->smoothSteering && obj->smoothSteering < lbl_806D25F4) {
if (obj->turnBlend < lbl_806D2540) {
if ((obj->turnBlend += lbl_806D25F8) > lbl_806D2540) obj->turnBlend = lbl_806D2540;
} else if (obj->turnBlend > lbl_806D2540) {
if ((obj->turnBlend -= lbl_806D25F8) < lbl_806D2540) obj->turnBlend = lbl_806D2540;
}
} else if (obj->smoothSteering < lbl_806D2540) {
float limit = -1.0f;
float value = obj->turnBlend - lbl_806D25F8;
obj->turnBlend = value;
if (value < limit) obj->turnBlend = -1.0f;
} else {
float limit = 1.0f;
float value = obj->turnBlend + lbl_806D25F8;
obj->turnBlend = value;
if (value > limit) obj->turnBlend = 1.0f;
}
neutralFrame = lbl_806D2574 * (lbl_806D257C - (lbl_806D2570 + obj->turnBlend));
if (!obj->freezeAnim) {
if (obj->state == 42 || obj->state == 43) {
void *anim = obj->animations[obj->state];
ScopedTimer timer(24);
Object_DriveAnimAndSkin(obj->primary, obj->frame, lbl_806D2540, anim);
{ ObjectTree_BlendOrCopy_Timed(obj->output, Archive_GetRootJObj(obj->primary), Archive_GetRootJObj(obj->output), lbl_806D2540, 0); } ;
float end;
if (obj->state == 42) end = GetCharacterDataEntry(obj->character)->endFrame42;
else end = GetCharacterDataEntry(obj->character)->endFrame43;
if ((obj->frame += obj->frameStep) >= end) obj->frame = lbl_806D2540;
} else if (obj->state == 1) {
ScopedTimer timer(24);
Object_DriveAnimAndSkin(obj->primary, neutralFrame, lbl_806D2540, obj->animations[obj->animIndex]);
if (obj->hasSecondary) { Object_DriveAnimAndSkin(obj->secondary, lbl_806D256C, lbl_806D2540, obj->animations[0]); { ObjectTree_BlendOrCopy_Timed(obj->output, Archive_GetRootJObj(obj->secondary), Archive_GetRootJObj(obj->primary), obj->returnBlend, Archive_GetRootJObj(obj->output)); }; } else { { ObjectTree_BlendOrCopy_Timed(obj->output, Archive_GetRootJObj(obj->primary), Archive_GetRootJObj(obj->output), lbl_806D2540, 0); }; } ;
if ((obj->returnBlend += obj->returnBlendStep) >= lbl_806D2570) { obj->state = 0; obj->stateDone = 1; }
} else if (obj->state != 0) {
if (obj->state != -1 && obj->frame < obj->frameEnd) {
ScopedTimer timer(24);
Object_DriveAnimAndSkin(obj->primary, obj->frame, lbl_806D2540, obj->animations[obj->state]);
obj->frame += obj->frameStep;
if (obj->stateBlend < lbl_806D2570) {
ScopedTimer blendTimer(24);
if (obj->hasSecondary) { Object_DriveAnimAndSkin(obj->secondary, lbl_806D256C, lbl_806D2540, obj->animations[obj->previousState]); { ObjectTree_BlendOrCopy_Timed(obj->output, Archive_GetRootJObj(obj->secondary), Archive_GetRootJObj(obj->primary), obj->stateBlend, Archive_GetRootJObj(obj->output)); }; } else { { ObjectTree_BlendOrCopy_Timed(obj->output, Archive_GetRootJObj(obj->primary), Archive_GetRootJObj(obj->output), lbl_806D2540, 0); }; } ;
obj->stateBlend += obj->blendStep;
} else {
ScopedTimer copyTimer(24);
clNormal3D_Exec(obj->animations[obj->state]);
Object_DriveAnimAndSkin(obj->secondary, obj->frame, lbl_806D2540, obj->animations[obj->state]);
{ ObjectTree_BlendOrCopy_Timed(obj->output, Archive_GetRootJObj(obj->secondary), Archive_GetRootJObj(obj->output), lbl_806D2540, 0); } ;
}
} else {
ScopedTimer timer(24);
Object_DriveAnimAndSkin(obj->primary, neutralFrame, lbl_806D2540, obj->animations[obj->turnBank + obj->animIndex]);
if (obj->hasSecondary) { Object_DriveAnimAndSkin(obj->secondary, lbl_806D256C, lbl_806D2540, obj->animations[obj->state]); { ObjectTree_BlendOrCopy_Timed(obj->output, Archive_GetRootJObj(obj->secondary), Archive_GetRootJObj(obj->primary), obj->returnBlend, Archive_GetRootJObj(obj->output)); }; } else { { ObjectTree_BlendOrCopy_Timed(obj->output, Archive_GetRootJObj(obj->primary), Archive_GetRootJObj(obj->output), lbl_806D2540, 0); }; } ;
obj->returnBlend += obj->returnBlendStep;
if (obj->returnBlend >= lbl_806D2570) { obj->state = 0; obj->stateDone = 1; }
}
} else {
if (-0.26f < obj->turnBlend && obj->turnBlend < 0.26f && -0.26f < steering && steering < 0.26f) {
obj->turnBank = 5;
if ((obj->frame += obj->idleFrameStep) > lbl_806D25CC) obj->frame = lbl_806D2540;
ScopedTimer timer(24);
Object_DriveAnimAndSkin(obj->primary, obj->frame, lbl_806D2540, obj->animations[5 + obj->animIndex]);
if (obj->turnTransition < lbl_806D2570) {
ScopedTimer blendTimer(24);
if (obj->hasSecondary) { Object_DriveAnimAndSkin(obj->secondary, lbl_806D256C, lbl_806D2540, obj->animations[obj->animIndex]); { ObjectTree_BlendOrCopy_Timed(obj->output, Archive_GetRootJObj(obj->secondary), Archive_GetRootJObj(obj->primary), obj->turnTransition, Archive_GetRootJObj(obj->output)); }; } else { { ObjectTree_BlendOrCopy_Timed(obj->output, Archive_GetRootJObj(obj->primary), Archive_GetRootJObj(obj->output), lbl_806D2540, 0); }; } ;
float limit = 1.0f;
float value = obj->turnTransition + lbl_806D25B8;
obj->turnTransition = value;
if (value >= limit) obj->turnTransition = 1.0f;
} else {
ScopedTimer copyTimer(24);
{ ObjectTree_BlendOrCopy_Timed(obj->output, Archive_GetRootJObj(obj->primary), Archive_GetRootJObj(obj->output), lbl_806D2540, 0); } ;
}
}
else if (lbl_806D25FC < obj->turnBlend) {
obj->turnBank = 10;
if ((obj->frame += obj->idleFrameStep) > lbl_806D25CC) obj->frame = lbl_806D2540;
ScopedTimer timer(24);
Object_DriveAnimAndSkin(obj->primary, obj->frame, lbl_806D2540, obj->animations[10 + obj->animIndex]);
if (obj->turnTransition < lbl_806D2570) {
ScopedTimer blendTimer(24);
if (obj->hasSecondary) { Object_DriveAnimAndSkin(obj->secondary, lbl_806D256C, lbl_806D2540, obj->animations[obj->animIndex]); { ObjectTree_BlendOrCopy_Timed(obj->output, Archive_GetRootJObj(obj->secondary), Archive_GetRootJObj(obj->primary), obj->turnTransition, Archive_GetRootJObj(obj->output)); }; } else { { ObjectTree_BlendOrCopy_Timed(obj->output, Archive_GetRootJObj(obj->primary), Archive_GetRootJObj(obj->output), lbl_806D2540, 0); }; } ;
float limit = 1.0f;
float value = obj->turnTransition + lbl_806D25B8;
obj->turnTransition = value;
if (value >= limit) obj->turnTransition = 1.0f;
} else {
ScopedTimer copyTimer(24);
{ ObjectTree_BlendOrCopy_Timed(obj->output, Archive_GetRootJObj(obj->primary), Archive_GetRootJObj(obj->output), lbl_806D2540, 0); } ;
}
}
else if (obj->turnBlend < lbl_806D2600) {
obj->turnBank = 15;
if ((obj->frame += obj->idleFrameStep) > lbl_806D25CC) obj->frame = lbl_806D2540;
ScopedTimer timer(24);
Object_DriveAnimAndSkin(obj->primary, obj->frame, lbl_806D2540, obj->animations[15 + obj->animIndex]);
if (obj->turnTransition < lbl_806D2570) {
ScopedTimer blendTimer(24);
if (obj->hasSecondary) { Object_DriveAnimAndSkin(obj->secondary, lbl_806D256C, lbl_806D2540, obj->animations[obj->animIndex]); { ObjectTree_BlendOrCopy_Timed(obj->output, Archive_GetRootJObj(obj->secondary), Archive_GetRootJObj(obj->primary), obj->turnTransition, Archive_GetRootJObj(obj->output)); }; } else { { ObjectTree_BlendOrCopy_Timed(obj->output, Archive_GetRootJObj(obj->primary), Archive_GetRootJObj(obj->output), lbl_806D2540, 0); }; } ;
float limit = 1.0f;
float value = obj->turnTransition + lbl_806D25B8;
obj->turnTransition = value;
if (value >= limit) obj->turnTransition = 1.0f;
} else {
ScopedTimer copyTimer(24);
{ ObjectTree_BlendOrCopy_Timed(obj->output, Archive_GetRootJObj(obj->primary), Archive_GetRootJObj(obj->output), lbl_806D2540, 0); } ;
}
}
else {
ScopedTimer timer(24);
Object_DriveAnimAndSkin(obj->primary, neutralFrame, lbl_806D2540, obj->animations[obj->animIndex]);
if (obj->turnTransition > lbl_806D2540) {
ScopedTimer blendTimer(24);
if (obj->hasSecondary) { Object_DriveAnimAndSkin(obj->secondary, lbl_806D256C, lbl_806D2540, obj->animations[obj->turnBank + obj->animIndex]); { ObjectTree_BlendOrCopy_Timed(obj->output, Archive_GetRootJObj(obj->secondary), Archive_GetRootJObj(obj->primary), lbl_806D2570 - obj->turnTransition, Archive_GetRootJObj(obj->output)); }; } else { { ObjectTree_BlendOrCopy_Timed(obj->output, Archive_GetRootJObj(obj->primary), Archive_GetRootJObj(obj->output), lbl_806D2540, 0); }; } ;
float limit = 0.0f;
float value = obj->turnTransition - lbl_806D25B8;
obj->turnTransition = value;
if (value <= limit) {
obj->turnTransition = 0.0f;
obj->turnBank = 0;
}
} else {
ScopedTimer copyTimer(24);
{ ObjectTree_BlendOrCopy_Timed(obj->output, Archive_GetRootJObj(obj->primary), Archive_GetRootJObj(obj->output), lbl_806D2540, 0); } ;
}
}
}
}
if (obj->bindingJoint) {
const float (*matrix)[4];
if (!obj->bindingJoint) matrix = 0;
else matrix = JointMatrix_p27(obj->bindingJoint);
Object_SetAnimBinding(obj->output, matrix, 0);
}
Object_DriveAnimMatrix(obj->output);
if (obj->lastFace != obj->face) {
if (obj->face == 2) {
if (obj->face0) JObj_Hide(obj->output, obj->face0, 16);
if (obj->face1) JObj_Hide(obj->output, obj->face1, 16);
if (obj->face2) JObj_Show(obj->output, obj->face2, 16);
}
else if (obj->face == 1) {
if (obj->face0) JObj_Hide(obj->output, obj->face0, 16);
if (obj->face1) JObj_Show(obj->output, obj->face1, 16);
if (obj->face2) JObj_Hide(obj->output, obj->face2, 16);
}
else {
if (obj->face0) JObj_Show(obj->output, obj->face0, 16);
if (obj->face1) JObj_Hide(obj->output, obj->face1, 16);
if (obj->face2) JObj_Hide(obj->output, obj->face2, 16);
}
obj->lastFace = obj->face;
}
if (obj->state != 42 && obj->state != 43 && obj->animIndex == 0) obj->face = 0;
obj->swayPhase += lbl_806D2604;
float swayY = obj->sway * LUT_Sin12Bit(obj->swayPhase);
swayY = lbl_806D2608 * swayY;
steering = swayY + obj->leftY;
SetJointY(obj->leftJoint, steering);
swayY = obj->sway * LUT_Sin12Bit(obj->swayPhase);
swayY = lbl_806D260C * swayY;
steering = swayY + obj->rightY;
SetJointY(obj->rightJoint, steering);
if (obj->root && obj->output && obj->tireFx) KartTireFX_AddSpinBoth(obj->tireFx, spin);
KartDriver_SetEulerY_4Joints_LastMirrored_p27(obj, lbl_806D2610 * obj->steering);
signed char itemType = ItemClass_LookupBounded(obj->item)->equipEffect;
if (obj->item == 0x6C) itemType = 6;
else if (obj->item == 0x6D) itemType = 6;
else if (obj->item == 0x6E) itemType = 6;
if (obj->itemEffects) ItemEffectMgr_TickPickLowestTimer(obj->itemEffects);
if (obj->item >= 0 && itemType == 6 && obj->itemEffects) {
if (!ItemEffectMgr_GetPickedSlot(obj->itemEffects)) {
HomingMarker_SetTarget(obj->itemDisplay, 0);
HomingMarker_Start(obj->itemDisplay);
} else if (((int *)ItemEffectMgr_GetPickedSlot(obj->itemEffects))[3] <= 1) {
int id = ((int *)ItemEffectMgr_GetPickedSlot(obj->itemEffects))[0];
if ((unsigned int)id == 0xFFFFFFFFU) {
HomingMarker_SetTarget(obj->itemDisplay, 0);
HomingMarker_Stop(obj->itemDisplay);
} else {
HomingMarker_SetTarget(obj->itemDisplay, id);
HomingMarker_Start(obj->itemDisplay);
}
}
}
if (obj->cleanup == 1) RenderObj_CleanupItem((KartDriver *)obj, (void *)6);
else if (obj->item == 0x2C) ItemHandler_Star((KartDriver *)obj, (void *)arg);
else if (obj->state == 0x2D && obj->item == 0xB) ItemHandler_Shell((KartDriver *)obj);
else if (obj->state == 0x2E && obj->item == 0xD) RenderObj_CleanupItem((KartDriver *)obj, (void *)5);
else if (obj->state == 0x2F && obj->item == 0x51) RenderObj_CleanupItem((KartDriver *)obj, (void *)5);
else if (obj->state == 0x2D && obj->item == 0x15) RenderObj_CleanupItem((KartDriver *)obj, (void *)5);
else if (obj->state == 0x2D && obj->item == 0x14) RenderObj_CleanupItem((KartDriver *)obj, (void *)5);
else if (obj->state == 0x2F && obj->item == 0x12) KartItem_TickTrailingFx((KartDriver *)obj);
else if (obj->state == 0x2D && obj->item == 0x37) RenderObj_CleanupItem((KartDriver *)obj, (void *)5);
else if (obj->state == 0x2F && obj->item == 0x13) RenderObj_CleanupItem((KartDriver *)obj, (void *)5);
else if (obj->state == 0x30 && obj->item == 0x2A) KartItem_TickStunStateMachine((KartDriver *)obj);
else if (obj->state == 0x2D && obj->item == 0xF) RenderObj_CleanupItem((KartDriver *)obj, (void *)5);
else if (obj->state == 0x2D && obj->item == 0x7A) KartItem_TickEffectStage_a((KartDriver *)obj);
else if (obj->state == 0x17) RenderObj_CleanupItem((KartDriver *)obj, (void *)5);
else if (obj->state == 0x1C) RenderObj_CleanupItem((KartDriver *)obj, (void *)6);
else if (obj->state == 0x26) RenderObj_CleanupItem((KartDriver *)obj, (void *)3);
else if (obj->state == 0x1D) RenderObj_CleanupItem((KartDriver *)obj, (void *)5);
else if (obj->state == 0x28) KartItem_TickEffectStage_b((KartDriver *)obj);
for (int i = 0; i < 10; ++i) {
if (ISESlot_IsActive(obj->slots[i]) == 1) ISESlot_FrameUpdate(obj->slots[i]);
}
if (obj->accessory) {
if (!(obj->flags->bits & 0x8000000000ULL) &&
(!obj->hasSecondary || !g_finalLapCoinJumpEnabled)) {
Object_BindMatrixSource(obj->accessory, obj->worldMatrix, 0);
} else {
Mtx matrix;
PSMTXCopy(obj->worldMatrix, matrix);
matrix[1][3] += lbl_806D2614;
Object_SetAnimBinding(obj->accessory, matrix, 0);
}
Object_DriveAnimMatrix(obj->accessory);
}
if (obj->bounceJoint) {
obj->bouncePhase += lbl_806D2590;
double bounce = __fabs(lbl_806D2618 * LUT_Sin12Bit(obj->bouncePhase));
steering = (float)bounce;
HSD_JObj *joint = obj->bounceJoint;
if (!joint) __assert(lbl_806D2548, 0x2A4, lbl_806D2550);
if (joint->flags & 0x20000) __assert(lbl_806D2548, 0x2A5, KartDriver_InitFull_rodata_802EADBC);
joint->rotate.x = (float)(lbl_806D2620 * steering);
if (!(joint->flags & 0x02000000) && joint && !MatrixDirty(joint)) HSD_JObjSetMtxDirtySub(joint);
}
if (obj->propellerJoint) obj->baseRotZ += lbl_806D25B8;
if (obj->effectJoint && obj->effect) {
if ((int)Object_GetField8(obj->effect) % 30 == 0) {
int frame = 0;
float speed = Vec3_Magnitude((Vec3 *)&obj->velocity);
if (speed > lbl_806D2610) frame = 90;
else if (speed > lbl_806D2628) frame = 60;
else if (speed > lbl_806D2608) frame = 30;
Object_SetField8_10_14(obj->effect, (float)frame, lbl_806D2570, (float)(frame + 30));
}
Object_SetAnimBinding(obj->effect, JointMatrix_p27(obj->effectJoint), 0);
clNormal3D_Exec(obj->effect);
Object_DriveAnimMatrix(obj->effect);
}
AnimState_UpdateEquipped((KartDriver *)obj);
if (obj->countdown != 0) --obj->countdown;
if (obj->fAllDisp) Draw__10clFAllDispFv(obj->fAllDisp);
if (obj->overlay) {
if (obj->overlay->active == 1) {
float (*matrix)[4];
if (!obj->root || !obj->output) matrix = 0;
else matrix = (float (*)[4])Object_GetJObjLocalMatrix(obj->root);
Vec3f forward;
forward.x = matrix[0][0];
forward.y = lbl_806D2540;
forward.z = matrix[2][0];
float (*view)[4] = CObj_GetViewMatrix_Cached(GetCourseScene3D());
Vec3_Normalize(&forward, &forward);
Vec3f camera;
camera.x = view[0][2];
camera.y = lbl_806D2540;
camera.z = -view[2][2];
Vec3_Normalize(&camera, &camera);
float dot = Vec3_Dot((Vec3 *)&camera, (Vec3 *)&forward);
if (dot > lbl_806D262C) dot = lbl_806D262C;
if (dot < lbl_806D2630) dot = lbl_806D2630;
RenderOverlay *overlay = obj->overlay;
overlay->x = (float)((int)(lbl_806D2634 * dot) + 310);
overlay->y = (float)((int)(lbl_806D2638 * (float)__fabs(dot)) + 180);
}
Update__9clMslDispFv(obj->overlay);
}
if (obj->rubDispId != -1) Update__9clRubDispFv(obj->rubDisp);
if (obj->rubStar) clRubStar_Update(obj->rubStar);
return 1;
}

/* ==== game/RenderObj_ItemStateMachine_Timed.c (0x80044498) ==== */

extern "C"{
unsigned int OSGetTick(void);
void Profiler_RecordFrame(int slot, float value);
int RenderObj_ItemStateMachine_p28(void *obj, int arg, float a, float b);
}
/* ScopedTimer: the class of the KartDriver_RenderTimed section (one weak destructor per unit) */
extern "C"int RenderObj_ItemStateMachine_Timed(void *obj, int arg, float a, float b)
{
ScopedTimer timer(22);
return RenderObj_ItemStateMachine_p28(obj, arg, a, b);
}


/* ==== game/KartDriver_Init.c (0x80044578) ==== */




#pragma use_lmw_stmw on

extern unsigned char lbl_806D2644[6];
extern unsigned char lbl_806D263C[7];


#include "game/types/KartDriver.h"
#include "game/types/KartModelFiles.h"
#include "game/types/CharacterEntry.h"
#include "game/types/JointMatrix.h"
extern "C" {
extern int g_cupId,g_roundIndex; 
extern const char *KartDriver_InitFull_data_806CEDD8,*KartDriver_InitFull_data_806CEDDC,*KartDriver_InitFull_data_806CEDE0,*KartDriver_InitFull_data_806CEDE4,*KartDriver_InitFull_data_806CEDE8;
extern const float lbl_806D264C,lbl_806D2650,lbl_806D2654,lbl_806D2658;
int VoiceSystem_BindKartDriver(int,int,int,KartDriver*);
extern const char *chara_mario_hand_fin_joint[];
int HeapStats_DumpForTag(const char *,int);
KartModelFiles *GetKartModelNameEntry(int,int);
CharacterEntry *GetCharacterDataEntry(int);
void *GetRaceContextPtr(void);
int RaceContextSlot_AllocDriver(void *,int,int,void*,KartDriver*,int);
int RaceSlot_SetDriverPtr(int,KartDriver*);
void *ResolveJointByName(Normal3D*,const char*);
JointMatrix *KartDriver_GetJointByIdx(KartDriver*,int);
void SceneRender_CmdB_8aa20(void*,void*);
int clNormal3D_SetScale(Normal3D*,float,Normal3D*,float,float,float);
}
extern "C"{
extern int g_kartStartSlot; extern void *g_raceCamera;
extern const float lbl_806D2540,lbl_806D2570,lbl_806D2574;
extern const char *chara_mario_hand_goo_joint[];
extern const char *chara_mario_hand_pa_joint[];
extern const char *chara_mario_head_null_joint[];
extern const char *chara_mario_r_hand_null_joint[];
extern const char *mario_cart_body_joint[];
extern const char *mario_cart_engine_joint[];
extern const char *mario_cart_ground_fl_joint[];
extern const char *mario_cart_ground_fr_joint[];
extern const char *mario_cart_ground_rl_joint[];
extern const char *mario_cart_ground_rr_joint[];
extern const char *mario_cart_info_null_joint[];
extern const char *mario_cart_muffler_l_joint[];
extern const char *mario_cart_muffler_r_joint[];
extern const char *mario_cart_position_joint[];
extern const char *mario_cart_teresa_null_joint[];
extern const char *mario_cart_tire_fl_joint[];
extern const char *mario_cart_tire_fr_joint[];
extern const char *mario_cart_tire_rl_joint[];
extern const char *mario_cart_tire_rr_joint[];

}
extern "C"int KartDriver_Init(KartDriver *self,int id,int characterId,void *matrix,int slot,int unused,int mode) {
int heap=HeapStats_DumpForTag((const char *)lbl_806D263C,0);
KartModelFiles *model=GetKartModelNameEntry(characterId,mode);
CharacterEntry *character=GetCharacterDataEntry(characterId);
self->slot=id; self->chara=characterId;
self->model=new Normal3D((void *)model->full,0);
self->driver=new Normal3D((void *)character->file,0);
self->animation=new Normal3D((void *)character->anim,0);
self->other=new Normal3D((void *)character->other,0);
self->airState=slot; self->raceSlot=(void *)slot;
if (!self->model || !self->driver || !self->animation || !self->other) return 0;
RaceSlot_SetDriverPtr((int)(unsigned long)self->raceSlot,self);
if ((int)(unsigned long)self->raceSlot==g_kartStartSlot) self->forceDraw=1; else self->forceDraw=0;
self->matrixSource=matrix;
self->contextSlot=RaceContextSlot_AllocDriver(GetRaceContextPtr(),id,characterId,matrix,self,slot);
Object_BindMatrixSource(self->model,(float (*)[4])matrix,0);
Object_BindMatrixSource(self->driver,(float (*)[4])matrix,0);
Object_DriveAnimAndSkin(self->driver,lbl_806D2540,lbl_806D2570,0);
for (int i=0;i<49;++i) {
if (i==0) self->parts[i]=new Normal3D((void *)character->motion[i],0);
else self->parts[i]=0;
}
self->freezeAnim=1;
Object_DriveAnimAndSkin(self->animation,lbl_806D2574,lbl_806D2540,self->parts[0]);
ObjectTree_BlendOrCopy_Timed(self->driver,Archive_GetRootJObj(self->animation),Archive_GetRootJObj(self->driver),lbl_806D2540,0);
HeapStats_DumpForTag((const char *)lbl_806D2644,heap);
self->wheel[0]=(struct HSD_JObj *)ResolveJointByName(self->model,mario_cart_tire_fl_joint[characterId]);
self->wheel[1]=(struct HSD_JObj *)ResolveJointByName(self->model,mario_cart_tire_fr_joint[characterId]);
self->wheel[2]=(struct HSD_JObj *)ResolveJointByName(self->model,mario_cart_tire_rl_joint[characterId]);
self->wheel[3]=(struct HSD_JObj *)ResolveJointByName(self->model,mario_cart_tire_rr_joint[characterId]);
self->ground[0]=ResolveJointByName(self->model,mario_cart_ground_fl_joint[characterId]);
self->ground[1]=ResolveJointByName(self->model,mario_cart_ground_fr_joint[characterId]);
self->ground[2]=ResolveJointByName(self->model,mario_cart_ground_rl_joint[characterId]);
self->ground[3]=ResolveJointByName(self->model,mario_cart_ground_rr_joint[characterId]);
self->engine=ResolveJointByName(self->model,mario_cart_engine_joint[characterId]);
self->body=ResolveJointByName(self->model,mario_cart_body_joint[characterId]);
self->mufflerL=ResolveJointByName(self->model,mario_cart_muffler_l_joint[characterId]);
self->mufflerR=ResolveJointByName(self->model,mario_cart_muffler_r_joint[characterId]);
self->teresa=ResolveJointByName(self->model,mario_cart_teresa_null_joint[characterId]);
self->info=ResolveJointByName(self->driver,mario_cart_info_null_joint[characterId]);
self->head=ResolveJointByName(self->driver,chara_mario_head_null_joint[characterId]);
self->handNull=ResolveJointByName(self->driver,chara_mario_r_hand_null_joint[characterId]);
self->handFinJoint=0; self->fireJoint=0; self->positionJoint=0; self->suspensionJoint=0; self->propellerJoint=0;
self->baseRotZ=lbl_806D2540; self->wingJoint=0; self->barJoint=0; self->bouncePhase=lbl_806D2540;
if (self->chara==12) {
self->handGoo=0; self->handPa=0;
self->headHappyJoint=ResolveJointByName(self->driver,sMametchiHappyHeadJoint);
self->headNormalJoint=ResolveJointByName(self->driver,sMametchiNormalHeadJoint);
self->headSadJoint=ResolveJointByName(self->driver,sMametchiSadHeadJoint);
} else {
self->handGoo=ResolveJointByName(self->driver,chara_mario_hand_goo_joint[characterId]);
self->handPa=ResolveJointByName(self->driver,chara_mario_hand_pa_joint[characterId]);
self->headHappyJoint=0; self->headNormalJoint=0; self->headSadJoint=0;
}
self->itemBus=(struct ItemEffectBus *)new EffectBus(self);
if (mode==2 || mode==3) self->positionJoint=ResolveJointByName(self->model,mario_cart_position_joint[characterId]);
else self->positionJoint=0;
if (self->chara==11) {
if (mode==2 || mode==3) self->suspensionJoint=(struct HSD_JObj *)ResolveJointByName(self->model,sWaluigiSuspensionJoint);
else self->suspensionJoint=0;
} else self->suspensionJoint=0;
if (self->chara==10) {
if (mode==2 || mode==3) {
self->propellerJoint=(struct HSD_JObj *)ResolveJointByName(self->model,sMonsterKartPropellerJoint);
self->wingJoint=(struct HSD_JObj *)ResolveJointByName(self->model,sMonsterKartWingJoint);
} else { self->wingJoint=0; self->propellerJoint=0; }
} else { self->wingJoint=0; self->propellerJoint=0; }
self->baseRotZ=lbl_806D2540;
if (self->chara==12) {
if (mode==2 || mode==3) self->barJoint=ResolveJointByName(self->model,sMametchiKartBarJoint);
else self->barJoint=0;
} else self->barJoint=0;
self->bouncePhase=lbl_806D2540;
if (self->chara==3) {
self->ponytailJoint=ResolveJointByName(self->driver,sPeachPonytailJoint);
self->ponytail=new Normal3D((void *)sPeachPonytailModel,0);
clNormal3D_SetScale(self->ponytail,lbl_806D2540,0,lbl_806D2570,lbl_806D2540,lbl_806D2574);
} else { self->ponytailJoint=0; self->ponytail=0; }
if (self->headHappyJoint) JObj_Hide(self->driver,self->headHappyJoint,0x10);
if (self->headNormalJoint) JObj_Show(self->driver,self->headNormalJoint,0x10);
if (self->headSadJoint) JObj_Hide(self->driver,self->headSadJoint,0x10);
self->engineRestY=KartDriver_GetJointByIdx(self,8)->value;
self->bodyRestY=KartDriver_GetJointByIdx(self,9)->value;
self->sway=lbl_806D2570; self->swayPhase=lbl_806D2540;
if (g_raceCamera) {
self->shadow=new Normal3D((void *)(*(const char * (*)[])&mario_shadow_dat)[characterId],0);
void *camera=g_raceCamera;
SceneRender_CmdB_8aa20(camera,Archive_GetRootJObj(self->shadow));
} else self->shadow=0;
self->accessory=0; self->fAllDisp=0; self->mslDisp=0;
self->tireFX=new TireFX(characterId,mode,self->wheel[0],self->wheel[1],self->wheel[2],self->wheel[3]);
if (self->tireFX) KartTireFX_SetVisibleAll4Wheels(self->tireFX,0);
self->effectState=0;
self->tail=new DriverTail(self);
self->rubDisp=0; self->rubStar=0; self->rubDispId=-1;
return 1;
}






/* ==== game/KartDriver_InitFull.c (0x80044d50) ==== */
#define shadowNear ((const char **)mario_shadow_dat)
#define shadowFar ((const char **)mario_sp_shadow_dat)
#define overrideTbl ((const char *(*)[4])mario_b_handle_dat)
#define specialEntries ((CharacterEntry *)s_specialCharacterEntries)
static inline Normal3D *LoadNormal(const char **resource) { return new Normal3D((void *)*resource,0); }
static inline void BlendRoots(KartDriver *self, HSD_JObj *to) {
    ObjectTree_BlendOrCopy_Timed(self->driver, Archive_GetRootJObj(self->animation), to, lbl_806D2540, 0);
}
extern "C" int KartDriver_InitFull(KartDriver *self,int id,int characterId,void *matrix,int slot,int a8,int mode) {
    VoiceSystem_BindKartDriver(slot,id,characterId,self);
    int special=-1;
    if (g_cupId==14 && id==6) { characterId=0; special=(g_roundIndex>=4) ? 1 : 0; }
    int heap=HeapStats_DumpForTag((const char *)lbl_806D263C,0);
    KartModelFiles *model; CharacterEntry *character;
    if (special>=0) {
        model=GetKartModelNameEntry(characterId,1);
        character=&specialEntries[special];
    } else {
        model=GetKartModelNameEntry(characterId,mode);
        character=GetCharacterDataEntry(characterId);
    }
    self->slot=id; self->chara=characterId;
    self->model=new Normal3D((void *)model->full,0);
    self->driver=new Normal3D((void *)character->file,0);
    self->animation=new Normal3D((void *)character->anim,0);
    self->other=new Normal3D((void *)character->other,0);
    self->driver_29C=new Accessory(self);
    self->a22C=a8; self->airState=slot; self->raceSlot=(void *)slot; self->a24C=0;
    if (!self->model || !self->driver || !self->animation || !self->other) return 0;
    if (mode==2 || mode==3) { self->lodMid=0; self->lodFar=0; }
    else { self->lodMid=new Normal3D((void *)model->mid,0); self->lodFar=new Normal3D((void *)model->low,0); }
    RaceSlot_SetDriverPtr((int)(unsigned long)self->raceSlot,self);
    if ((int)(unsigned long)self->raceSlot==g_kartStartSlot) self->forceDraw=1; else self->forceDraw=0;
    self->matrixSource=matrix;
    self->contextSlot=RaceContextSlot_AllocDriver(GetRaceContextPtr(),id,characterId,matrix,self,slot);
    Object_BindMatrixSource(self->model,(float (*)[4])matrix,0);
    Object_BindMatrixSource(self->driver,(float (*)[4])matrix,0);
    Object_DriveAnimAndSkin(self->driver, lbl_806D2540, lbl_806D2570, 0);
    for (int i=0;i<49;++i) {
        if (g_cupId!=11) {
            if (character->motion[i]) self->parts[i]=new Normal3D((void *)character->motion[i],0);
            else self->parts[i]=0;
        } else {
            if (i==0) self->parts[i]=new Normal3D((void *)overrideTbl[characterId][0],0);
            else if (i==5) self->parts[i]=new Normal3D((void *)overrideTbl[characterId][1],0);
            else if (i==10) self->parts[i]=new Normal3D((void *)overrideTbl[characterId][2],0);
            else if (i==15) self->parts[i]=new Normal3D((void *)overrideTbl[characterId][3],0);
            else if (character->motion[i]) self->parts[i]=new Normal3D((void *)character->motion[i],0);
            else self->parts[i]=0;
        }
    }
    Object_DriveAnimAndSkin(self->animation, lbl_806D2574, lbl_806D2540, self->parts[0]);
    BlendRoots(self,Archive_GetRootJObj(self->driver));
    HeapStats_DumpForTag((const char *)lbl_806D2644,heap);
    self->wheel[0]=(struct HSD_JObj *)ResolveJointByName(self->model,mario_cart_tire_fl_joint[characterId]);
    self->wheel[1]=(struct HSD_JObj *)ResolveJointByName(self->model,mario_cart_tire_fr_joint[characterId]);
    self->wheel[2]=(struct HSD_JObj *)ResolveJointByName(self->model,mario_cart_tire_rl_joint[characterId]);
    self->wheel[3]=(struct HSD_JObj *)ResolveJointByName(self->model,mario_cart_tire_rr_joint[characterId]);
    self->ground[0]=ResolveJointByName(self->model,mario_cart_ground_fl_joint[characterId]);
    self->ground[1]=ResolveJointByName(self->model,mario_cart_ground_fr_joint[characterId]);
    self->ground[2]=ResolveJointByName(self->model,mario_cart_ground_rl_joint[characterId]);
    self->ground[3]=ResolveJointByName(self->model,mario_cart_ground_rr_joint[characterId]);
    self->engine=ResolveJointByName(self->model,mario_cart_engine_joint[characterId]);
    self->body=ResolveJointByName(self->model,mario_cart_body_joint[characterId]);
    self->mufflerL=ResolveJointByName(self->model,mario_cart_muffler_l_joint[characterId]);
    self->mufflerR=ResolveJointByName(self->model,mario_cart_muffler_r_joint[characterId]);
    self->teresa=ResolveJointByName(self->model,mario_cart_teresa_null_joint[characterId]);
    if (special>=0) {
        self->info=ResolveJointByName(self->driver,KartDriver_InitFull_data_806CEDD8);
        self->head=ResolveJointByName(self->driver,KartDriver_InitFull_data_806CEDE8);
        self->handNull=ResolveJointByName(self->driver,KartDriver_InitFull_data_806CEDDC);
        self->handFinJoint=0;
        self->handGoo=ResolveJointByName(self->driver,KartDriver_InitFull_data_806CEDE0);
        self->handPa=ResolveJointByName(self->driver,KartDriver_InitFull_data_806CEDE4);
        self->fireJoint=0; self->headHappyJoint=0; self->headNormalJoint=0; self->headSadJoint=0;
    } else {
        self->info=ResolveJointByName(self->driver,mario_cart_info_null_joint[characterId]);
        self->head=ResolveJointByName(self->driver,chara_mario_head_null_joint[characterId]);
        self->handNull=ResolveJointByName(self->driver,chara_mario_r_hand_null_joint[characterId]);
        self->handFinJoint=ResolveJointByName(self->driver,chara_mario_hand_fin_joint[characterId]);
        if (self->chara==4) self->fireJoint=ResolveJointByName(self->driver,lbl_802EAEE0);
        else self->fireJoint=0;
        if (self->chara==12) {
            self->handGoo=0; self->handPa=0;
            self->headHappyJoint=ResolveJointByName(self->driver,sMametchiHappyHeadJoint);
            self->headNormalJoint=ResolveJointByName(self->driver,sMametchiNormalHeadJoint);
            self->headSadJoint=ResolveJointByName(self->driver,sMametchiSadHeadJoint);
        } else {
            self->handGoo=ResolveJointByName(self->driver,chara_mario_hand_goo_joint[characterId]);
            self->handPa=ResolveJointByName(self->driver,chara_mario_hand_pa_joint[characterId]);
            self->headHappyJoint=0; self->headNormalJoint=0; self->headSadJoint=0;
        }
    }
    self->itemBus=(struct ItemEffectBus *)new EffectBus(self);
    if (mode==2 || mode==3) self->positionJoint=ResolveJointByName(self->model,mario_cart_position_joint[characterId]);
    else self->positionJoint=0;
    if (self->chara==11) {
        if (mode==2 || mode==3) self->suspensionJoint=(struct HSD_JObj *)ResolveJointByName(self->model,sWaluigiSuspensionJoint);
        else self->suspensionJoint=0;
    } else self->suspensionJoint=0;
    if (self->chara==10) {
        if (mode==2 || mode==3) {
            self->propellerJoint=(struct HSD_JObj *)ResolveJointByName(self->model,sMonsterKartPropellerJoint);
            self->wingJoint=(struct HSD_JObj *)ResolveJointByName(self->model,sMonsterKartWingJoint);
        } else { self->wingJoint=0; self->propellerJoint=0; }
    } else { self->wingJoint=0; self->propellerJoint=0; }
    self->baseRotZ=lbl_806D2540;
    if (self->chara==12) {
        if (mode==2 || mode==3) self->barJoint=ResolveJointByName(self->model,sMametchiKartBarJoint);
        else self->barJoint=0;
    } else self->barJoint=0;
    self->bouncePhase=lbl_806D2540;
    if (self->chara==3) {
        self->ponytailJoint=ResolveJointByName(self->driver,sPeachPonytailJoint);
        self->ponytail=new Normal3D((void *)sPeachPonytailModel,0);
        clNormal3D_SetScale(self->ponytail,lbl_806D2540,0,lbl_806D2570,lbl_806D2540,lbl_806D2574);
    } else { self->ponytailJoint=0; self->ponytail=0; }
    if (self->headHappyJoint) JObj_Hide(self->driver,self->headHappyJoint,0x10);
    if (self->headNormalJoint) JObj_Show(self->driver,self->headNormalJoint,0x10);
    if (self->headSadJoint) JObj_Hide(self->driver,self->headSadJoint,0x10);
    self->engineRestY=KartDriver_GetJointByIdx(self,8)->value;
    self->bodyRestY=KartDriver_GetJointByIdx(self,9)->value;
    self->sway=lbl_806D2570; self->swayPhase=lbl_806D2540;
    if (g_raceCamera) {
        if (mode==2 || mode==3) self->shadow=new Normal3D((void *)shadowFar[characterId],0);
        else self->shadow=new Normal3D((void *)shadowNear[characterId],0);
        void *camera=g_raceCamera;
        SceneRender_CmdB_8aa20(camera,Archive_GetRootJObj(self->shadow));
    } else self->shadow=0;
    self->accessory=new Normal3D((void *)lbl_802EAD0C,0);
    if (self->accessory) {
        self->showAccessory=0; self->a178=0;
        self->bazookaItemJoint=ResolveJointByName(self->accessory,lbl_802EAD20);
        self->bazookaBananaJoint=ResolveJointByName(self->accessory,lbl_802EAD44);
        self->bazookaPoisonBananaJoint=ResolveJointByName(self->accessory,lbl_802EAD60);
        self->bazookaDashMushroomJoint=ResolveJointByName(self->accessory,lbl_802EAD80);
        self->bazookaKillerJoint=ResolveJointByName(self->accessory,lbl_802EADA0);
    }
    if (self->forceDraw==1) {
        self->fAllDisp=(struct KartHelper *)new HUD28();
        self->mslDisp=(struct KartHelper *)new HUD16();
        HUD28 *h28=(HUD28 *)self->fAllDisp;
        if (h28) { h28->x=lbl_806D264C; h28->y=lbl_806D2650; }
        HUD16 *h16=(HUD16 *)self->mslDisp;
        if (h16) { h16->x=lbl_806D2654; h16->y=lbl_806D2658; }
    } else { self->fAllDisp=0; self->mslDisp=0; }
    self->tireFX=new TireFX(characterId,mode,self->wheel[0],self->wheel[1],self->wheel[2],self->wheel[3]);
    if (self->tireFX) KartTireFX_SetVisibleAll4Wheels(self->tireFX,0);
    self->effectState=new EffectState(self);
    self->tail=new DriverTail(self);
    if (self->forceDraw!=0) { self->rubDisp=(struct KartHelper *)new HUD12(); self->rubStar=(struct KartHelper *)new HUD36(); }
    else { self->rubDisp=0; self->rubStar=0; }
    self->rubDispId=-1;
    return 1;
}


#pragma use_lmw_stmw reset
#pragma cplusplus off
/* ---- KartDriver_Dtor (0x80045950) ---- */
#include "game/types/c_region.h"
C_REGION_BEGIN
/*
 * KartDriver destructor (0x80045950, 0x200). Releases the kart's scene
 * objects, effect slots and polymorphic helpers, unbinds the race slot and
 * frees the driver when called as a deleting destructor (flags > 0).
 * Compiled as C++ (the helpers are deleted through their virtual dtor).
 */
C_REGION_END
#pragma cplusplus on

#include "game/types/KartHelper.h"

#include "game/types/KartDriver.h"

extern "C" {
HSD_JObj *Archive_GetRootJObj(void *obj);
void ISESlot_Dtor(void *slot, int flags);
void KartTireFX_Dtor(void *fx, int flags);
void MemoryManager_TimedFree(void *p);
void Object_DtorWithGXSync(void *obj, int flags);
void SceneRender_CmdA_8a9e8(void *camera, void *jobj);
void dtor_80091284(void *obj, int flags);
void __dt__12HomingMarkerFv(void *obj, int flags);

extern void *g_raceCamera;
}

static inline void KartDriver_DetachModel(KartDriver *self)
{
    void *camera = g_raceCamera;
    if (camera != 0 && self->shadow != 0) {
        SceneRender_CmdA_8a9e8(camera, Archive_GetRootJObj(self->shadow));
    }
}

#pragma exceptions on

extern "C" KartDriver *KartDriver_Dtor(KartDriver *self, short flags)
{
    int i;

    if (self != 0) {
        KartDriver_DetachModel(self);
        Object_DtorWithGXSync(self->lodFar, 1);
        Object_DtorWithGXSync(self->lodMid, 1);
        Object_DtorWithGXSync(self->model, 1);
        Object_DtorWithGXSync(self->driver, 1);
        Object_DtorWithGXSync(self->animation, 1);
        Object_DtorWithGXSync(self->other, 1);
        __dt__12HomingMarkerFv(self->driver_29C, 1);
        dtor_80091284(self->itemBus, 1);
        Object_DtorWithGXSync(self->shadow, 1);
        KartTireFX_Dtor(self->tireFX, 1);
        MemoryManager_TimedFree(self->effectState);
        Object_DtorWithGXSync(self->ponytail, 1);
        MemoryManager_TimedFree(self->tail);
        delete self->fAllDisp;
        delete self->mslDisp;
        delete self->rubDisp;
        delete self->rubStar;
        for (i = 0; i < 10; i++) {
            ISESlot_Dtor(self->seSlots[i], 1);
        }
        for (i = 0; i < 49; i++) {
            Object_DtorWithGXSync(self->parts[i], 1);
        }
        Object_DtorWithGXSync(self->accessory, 1);
        self->accessory = 0;
        RaceSlot_SetDriverPtr((int)(unsigned long)self->raceSlot, 0);
        if (flags > 0) {
            MemoryManager_TimedFree(self);
        }
    }
    return self;
}


#pragma cplusplus on
/* ---- DisplayStruct_Init (0x80045B50) ---- */
/* DisplayStruct_Init @ 0x80045B50..0x80045E20: constructor of the 0x380
 * byte kart display block that KartDriver_New_Full.c forwards to. Field
 * names are offsets until the layout is known. */
#include "game/types/size_t.h"
void *operator new(size_t size);
void operator delete(void *ptr);

extern "C" {
extern const float lbl_806D2540; /* 0.0f */
extern const float lbl_806D2570; /* 1.0f */
extern const float lbl_806D25CC; /* 60.0f */
}

class ISESlot {
public:
    ISESlot();
    unsigned char data[0x24];
};

struct DisplayStruct {
    int f0;
    int f4;
    int f8;
    int fC;
    int f10;
    int f14;
    int f18;
    int f1C;
    int f20;
    int words[49]; /* 0x24 */
    int fE8;
    int fEC;
    int fF0;
    int fF4;
    int fF8;
    int fFC;
    int f100;
    int f104;
    unsigned char pad_108[0x4];
    int f10C;
    unsigned char pad_110[0x4];
    int f114;
    int f118;
    int f11C;
    int f120;
    int f124;
    int f128;
    int f12C;
    unsigned char pad_130[0x20];
    int f150;
    int f154;
    int f158;
    int f15C;
    int f160;
    int f164;
    int f168;
    int f16C;
    float f170;
    unsigned char pad_174[0x44];
    int f1B8;
    unsigned char pad_1BC[0x4];
    float f1C0;
    float f1C4;
    float f1C8;
    float f1CC;
    float f1D0;
    float f1D4;
    float f1D8;
    float f1DC;
    float f1E0;
    float f1E4;
    int f1E8;
    int f1EC;
    int f1F0;
    unsigned char pad_1F4[0x10];
    char f204;
    char f205;
    unsigned char pad_206[0x12];
    int f218;
    unsigned char pad_21C[0x14];
    char f230;
    unsigned char pad_231[0x7];
    int f238;
    int f23C;
    int f240;
    char f244;
    unsigned char pad_245[0x3];
    int f248;
    unsigned char pad_24C[0x50];
    int f29C;
    unsigned char pad_2A0[0x4];
    int f2A4;
    char f2A8;
    signed char f2A9;
    unsigned char pad_2AA[0x2];
    int f2AC;
    char f2B0;
    char f2B1;
    char f2B2;
    char f2B3;
    int f2B4;
    char f2B8;
    unsigned char pad_2B9[0x7];
    int f2C0;
    signed char f2C4;
    char f2C5;
    unsigned char pad_2C6[0x2];
    int f2C8;
    int f2CC;
    char f2D0;
    unsigned char pad_2D1[0x3];
    float f2D4;
    int f2D8;
    ISESlot *slots[10]; /* 0x2DC */
    int f304;
    int f308;
    unsigned char pad_30C[0x20];
    int f32C;
    unsigned char pad_330[0x8];
    float f338;
    float f33C;
    float f340;
    int f344;
    char f348;
    unsigned char pad_349[0x1];
    short f34A;
    unsigned char pad_34C[0xC];
    int f358;
    int f35C;
    int f360;
    int f364;
    char f368;
    unsigned char pad_369[0x3];
    float f36C;
    int f370;
    unsigned char pad_374[0x8];
    float f37C;

    void Init();
};

void DisplayStruct::Init()
{
    int i;
    int j;

    f0 = 0;
    f4 = 0;
    f8 = 0;
    fC = 0;
    f10 = 0;
    f14 = 0;
    f29C = 0;
    fE8 = 0;
    fEC = 0;
    fF0 = 0;
    fF4 = 0;
    fF8 = 0;
    fFC = 0;
    f100 = 0;
    f104 = 0;
    f10C = 0;
    f114 = 0;
    f118 = 0;
    f11C = 0;
    f120 = 0;
    f124 = 0;
    f128 = 0;
    f12C = 0;
    f158 = 0;
    f15C = 0;
    f160 = 0;
    f154 = 0;
    f164 = 0;
    f170 = lbl_806D2540;
    f168 = 0;
    f16C = 0;
    f1B8 = 0;
    f20 = 0;
    f150 = 0;
    f1C0 = lbl_806D2540;
    f1C4 = lbl_806D2540;
    f1C8 = lbl_806D2540;
    f1CC = lbl_806D2540;
    f37C = lbl_806D2570;
    f1D0 = lbl_806D2540;
    f1D4 = lbl_806D2540;
    f1D8 = lbl_806D2540;
    f1DC = lbl_806D2540;
    f1E0 = lbl_806D2540;
    f1E4 = lbl_806D25CC;
    f1F0 = 0;
    f204 = 1;
    f2A4 = 0;
    f2A8 = 0;
    f2A9 = -1;
    f1EC = f1F0;
    f218 = -1;
    f230 = 1;
    f2B0 = 0;
    f2B3 = 0;
    f2B1 = 0;
    f2B2 = 0;
    f2B4 = 0;
    f2B8 = 0;
    f2C8 = -1;
    f2C0 = -1;
    f205 = 0;
    f2C4 = -1;
    f2C5 = 0;
    f2AC = -1;
    f240 = 0x3E7;
    f244 = 0;
    f23C = 0;
    f248 = 0;
    f238 = 0;
    f2CC = 0;
    f2D0 = 0;
    f2D4 = lbl_806D2570;
    f2D8 = 5;
    f338 = lbl_806D2540;
    f33C = lbl_806D2540;
    f340 = lbl_806D2540;
    f348 = 0;
    f304 = 0;
    f308 = 0;
    f18 = 0;
    f1C = 0;
    f32C = 0;
    f344 = 0;
    f34A = 0;
    f358 = -1;
    f35C = 0;
    f360 = 0;
    f364 = 0;
    f1E8 = -1;
    f368 = 0;
    f36C = lbl_806D2540;
    f370 = -1;
    for (j = 0; j < 10; j++) {
        slots[j] = new ISESlot();
    }
    for (i = 0; i < 49; i++) {
        words[i] = 0;
    }
}

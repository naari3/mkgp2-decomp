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
extern void __assert(char *file, int line, char *expr);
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
void ISESlot_StopEffect(void *slot, int a, int b);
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
void SetAnimState(AnimStateObj *self, int state, int param, unsigned char loop,
                  float speed, float blendIn, float blendOut, float weight)
{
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
void ISESlot_StopEffect(void *slot, int a, int b);
void ItemEffectState_Init(void *state, int id);
void HomingMarker_SetTarget(void *p, int v);
void HomingMarker_Stop(void *p);

extern const float lbl_806D2570;
unsigned char Input_IsItemButtonPressed(void *input);
void RenderObj_UseItem(KartDriver *kart, int a, int b);

int ItemHandler_Star(KartDriver *kart, void *input)
{
    if (kart->starLocked == 1) {
        return;
    }
    if (Input_IsItemButtonPressed(input)) {
        RenderObj_UseItem(kart, 0, 0);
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
void ISESlot_StopEffect(void *slot, int a, int b);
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
void ISESlot_StopEffect(void *slot, int a, int b);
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
void ISESlot_StopEffect(void *slot, int a, int b);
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
void ISESlot_StopEffect(void *slot, int a, int b);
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
void ISESlot_StopEffect(void *slot, int a, int b);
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
void ISESlot_StopEffect(void *slot, int a, int b);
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
typedef struct KartDriver KartMovement;

void KartMovement_SetRemainingLaps(KartMovement *km, int laps) {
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

unsigned int KartMovement_CanReceiveItem(KartMovement *km, unsigned char param_2) {
    int state = km->currentState;
    if (state == -1) return 0;
    if (state == -1) return 0;
    if (state == 0x17) return 0;
    if (state == 0x1c) return 0;
    if (km->refusesItems == 1) return 0;
    if ((param_2 != 0) && (km->noItems == 1)) return 0;
    return 1;
}

unsigned int GetAnimState(KartMovement *km) {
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


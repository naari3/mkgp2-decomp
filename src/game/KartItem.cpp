/* The kart driver's items and set-up, .text 0x8003DCD4..0x80045E20: the item
 * handlers and effect state, then KartDriver::InitFull's parts (item use,
 * reactions, joints, the per-frame item state machine, the constructor),
 * the destructor and the display block constructor. One unit: the parts
 * share one float literal pool (tools/float_pool_bounds.py).
 * The state machine calls ItemHandler_Star out of line: five compiled-out
 * assertions there (ASSUMED) make it too heavy to auto-inline (four were
 * enough while the HomingMarker calls were free functions). */
/* The kart driver's C++ member objects (KartDriver::InitFull constructs
 * them) are declared first, so the C parts below find the tags defined. */
#include "game/HomingMarker.h"
#include "game/GameIds.h"
#include "game/ItemObjectManager.h"
#include "game/types/clCarObject.h"
#include "game/types/ISESlot.h"
#include "game/mapeffect/WeatherSystem.h"
#include "game/miyazakishare/DListUtil.h"
#include "game/voice/RaceVoice.h"
/* Observed views only; external constructors own opaque allocation storage. */
struct KartDriver;
typedef struct KartDriver Driver; /* EffectBus.h names it Driver */
struct EffectState { unsigned char opaque[40]; EffectState(KartDriver*); };
/* clFAllDisp (game/types/clFAllDisp.h) is abstract there (a pure slot keeps
 * its table in place), so it cannot be new-ed here: HUD28 stands in. */
struct HUD28 { unsigned char pad00[8]; float x,y; unsigned char pad10[12]; HUD28(); };
#include "game/types/clMslDisp.h"
#include "game/types/clFAllDisp.h"
#include "game/types/clRubDisp.h"
#include "game/types/clRubStar.h"
#include "game/types/clNormal3D.h"
#include "game/types/EffectBus.h"
#include "game/types/KartTireFX.h"
#include "game/types/ItemUseStats.h"
#include "game/types/KartHelper.h"
#include "game/types/KartDriver.h"
extern "C" {

#include "game/PathCursor.h"


/* 0x8003DCD4: true if the XZ angle between the object's forward axis and
 * from->to is wider than the (-0.4f) cosine threshold. */
int JObj_IsForwardDotBelowThreshold(KartDriver *o, Vec3 *from, Vec3 *to)
{
    float *m;
    Vec3 fwd;
    Vec3 dir;

    if (o->model == 0 || o->driver == 0) {
        m = 0;
    } else {
        m = *o->model->GetJObjLocalMatrix();
    }
    fwd.x = m[2];
    fwd.y = 0.0f;
    fwd.z = m[10];
    dir.x = to->x - from->x;
    dir.y = 0.0f;
    dir.z = to->z - from->z;
    Vec3_Normalize(&fwd, &fwd);
    Vec3_Normalize(&dir, &dir);
    if (Vec3_Dot(&fwd, &dir) < (-0.4f)) {
        return 1;
    }
    return 0;
}

void JObj_Show(void *character, void *joint, unsigned int flags);
void JObj_Hide(void *character, void *joint, unsigned int flags);


/* JObj_SetExpressionByIndex @ 0x8003DDAC: show the bazooka accessory's
 * joint for the shot (banana, poison banana, dash mushroom or killer) and
 * hide the other three. */
int JObj_SetExpressionByIndex(KartDriver *self, int index)
{
    if (self->accessory == 0) {
        return 0;
    }
    switch (index) {
    case 0:
        if (self->bazookaBananaJoint) JObj_Show(self->accessory, self->bazookaBananaJoint, 0x10);
        if (self->bazookaPoisonBananaJoint) JObj_Hide(self->accessory, self->bazookaPoisonBananaJoint, 0x10);
        if (self->bazookaDashMushroomJoint) JObj_Hide(self->accessory, self->bazookaDashMushroomJoint, 0x10);
        if (self->bazookaKillerJoint) JObj_Hide(self->accessory, self->bazookaKillerJoint, 0x10);
        break;
    case 1:
        if (self->bazookaBananaJoint) JObj_Hide(self->accessory, self->bazookaBananaJoint, 0x10);
        if (self->bazookaPoisonBananaJoint) JObj_Show(self->accessory, self->bazookaPoisonBananaJoint, 0x10);
        if (self->bazookaDashMushroomJoint) JObj_Hide(self->accessory, self->bazookaDashMushroomJoint, 0x10);
        if (self->bazookaKillerJoint) JObj_Hide(self->accessory, self->bazookaKillerJoint, 0x10);
        break;
    case 2:
        if (self->bazookaBananaJoint) JObj_Hide(self->accessory, self->bazookaBananaJoint, 0x10);
        if (self->bazookaPoisonBananaJoint) JObj_Hide(self->accessory, self->bazookaPoisonBananaJoint, 0x10);
        if (self->bazookaDashMushroomJoint) JObj_Show(self->accessory, self->bazookaDashMushroomJoint, 0x10);
        if (self->bazookaKillerJoint) JObj_Hide(self->accessory, self->bazookaKillerJoint, 0x10);
        break;
    default:
        if (self->bazookaBananaJoint) JObj_Hide(self->accessory, self->bazookaBananaJoint, 0x10);
        if (self->bazookaPoisonBananaJoint) JObj_Hide(self->accessory, self->bazookaPoisonBananaJoint, 0x10);
        if (self->bazookaDashMushroomJoint) JObj_Hide(self->accessory, self->bazookaDashMushroomJoint, 0x10);
        if (self->bazookaKillerJoint) JObj_Show(self->accessory, self->bazookaKillerJoint, 0x10);
        break;
    }
    return 1;
}

/* AnimState_UpdateEquipped @ 0x8003DF8C: pose the equipped item on the
 * kart (with its draw-in spin) and fire it when the equip timer hits 30. */

typedef float Mtx[3][4];

#include "game/types/HSD_JObj.h"

#include "game/types/Vec3.h"

extern void __assert(const char *file, int line, const char *expr);
extern void HSD_JObjSetupMatrixSub(HSD_JObj *jobj);

static inline unsigned char HSD_JObjMtxIsDirty(HSD_JObj *jobj)
{
    unsigned char result;

    if (jobj == 0) {
        __assert("jobj.h", 0x25D, "jobj");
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
        __assert("jobj.h", 0x47C, "jobj");
    }
    HSD_JObjSetupMatrix(jobj);
    return jobj->mtx;
}

#include "game/types/KartDriver.h"
#include "game/types/KartHelper.h"

void ItemEffectState_Init(void *state, int id);

static inline void ClearCurrentItem(KartDriver *kart)
{
    if (kart->iseActive == 1) {
        kart->seSlots[kart->currentISESlot]->Deactivate();
    }
    kart->refusesItems = 0;
    kart->iseActive = 0;
    kart->effectPhase = 0;
    kart->currentISESlot = -1;
    kart->currentItemId = -1;
    kart->throwBack = 0;
    if (kart->effectState != 0) {
        ItemEffectState_Init(kart->effectState, -1);
    }
    kart->showAccessory = 0;
    kart->homingMarker->SetTarget(0);
    kart->homingMarker->Stop();
    if (kart->fAllDisp != 0) {
        kart->fAllDisp->active = 0;
    }
    if (kart->mslDisp != 0) {
        kart->mslDisp->active = 0;
    }
    kart->homingMarker->Stop();
}

extern void PSMTXCopy(const Mtx src, Mtx dst);
extern void PSMTXRotRad(Mtx m, char axis, float rad);
extern void PSMTXConcat(const Mtx a, const Mtx b, Mtx ab);
extern void Object_BindMatrixSource(void *obj, Mtx m, int flag);
extern void Object_DriveAnimMatrix(void *obj);
#ifdef __MWERKS__
extern void ItemObject_WritePositionTo(void *obj, Vec3 v);
#else
/* The definition takes these structs by address; see docs/notes/port_abi.md. */
extern void ItemObject_WritePositionTo(void *, Vec3 *);
static inline void ItemObject_WritePositionTo_ByValue(void *obj, Vec3 v) { ItemObject_WritePositionTo(obj, &v); }
#define ItemObject_WritePositionTo ItemObject_WritePositionTo_ByValue
#endif
extern void ItemObject_SetDirection(void *obj, Vec3 v); /* by value, as ItemTracker.c defines it */
extern void ItemObject_SetOwner(void *obj, int a, KartDriver *kart);
extern void ItemObject_SetHomingTarget(void *obj, KartDriver *kart);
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
        m[0][3] = m[1][3] = m[2][3] = 0.0f;
        PSMTXRotRad(rot, 'Y', 0.017453292f * -kart->spinAngle);
        PSMTXConcat(rot, m, m);
        if (kart->spinFrame > 1 && kart->spinFrame < 11) {
            if ((kart->spinAngle += 20.0f) >= 200.0f) {
                kart->spinAngle = 200.0f;
            }
        } else if (kart->spinFrame > 26 && kart->spinFrame < 40) {
            if ((kart->spinAngle -= 14.285714f) <= 0.0f) {
                kart->spinAngle = 0.0f;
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
    if (kart->equipTimer != 0) {
        kart->equipTimer--;
        if (kart->equipTimer == 0) {
            ClearCurrentItem(kart);
            kart->currentState = 0;
            kart->animLoop = 1;
            kart->returnBlend = 1.2f;
        }
        if (kart->equipTimer == 30) {
            int id = 0;
            int alias = 0xFF;
            void *obj;
            float (*muzzleMtx)[4];
            Vec3 pos;
            Vec3 dir;

            if (kart->currentItemId == ITEM_BANANA_HOU_2) {
                id = 0x35;
                alias = 0x35;
            } else if (kart->currentItemId == ITEM_DOKU_BANANA_HOU_2) {
                id = 0x36;
                alias = 0x36;
            } else if (kart->currentItemId == ITEM_KINOKO_HOU_2) {
                id = 0x49;
                alias = 0x49;
            } else if (kart->currentItemId == ITEM_KILLER_2) {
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
            dir.y = 0.0f;
            dir.z = m[2][2];
            Vec3_Normalize(&dir, &dir);
            ItemObject_WritePositionTo(obj, pos);
            ItemObject_SetDirection(obj, dir);
            ItemObject_SetOwner(obj, kart->contextSlot, kart);
            if (kart->itemKind == 6 && kart->homingMarker->IsLockedOn() && kart->effectState != 0 &&
                ItemEffectMgr_GetPickedSlot(kart->effectState) != 0) {
                ItemObject_SetHomingTarget(obj, ItemEffectMgr_GetPickedSlot(kart->effectState)->kart);
            }
        }
    }
    return 1;
}


#include "game/types/KartDriver.h"

/* 0x8003E41C: switch to animation state `state` (-1 = none) and play the
 * sound effect tied to states 0x17 and 0x1C. */
void SetAnimState(void *obj, int state, int param, unsigned char loop,
                  float speed, float blendIn, float blendOut, float weight)
{
    KartDriver *self = (KartDriver *)obj;
    float *m;
    int prev;

    if (state != -1 && self->parts[state] == 0) {
        return;
    }
    prev = self->currentState;
    if (prev == 0) {
        self->previousState = prev + self->hitDir;
    } else if (prev == -1) {
        self->previousState = prev + self->hitDir;
    } else {
        self->previousState = prev;
    }
    self->currentState = state;
    self->animLoop = loop;
    self->dt = speed;
    self->blendStep = blendIn;
    self->speed = blendOut;
    self->frameEnd = weight;
    self->stateBlend = 0.0f;
    self->returnBlend = 0.0f;
    self->animFrame = 0.0f;
    self->animParam = param;
    self->stageTimer = 0.0f;
    self->itemResult = 10;
    self->stageLength = (-1.0f);
    self->stageArmed = 1;
    m = *self->model->GetJObjLocalMatrix();
    if (state == 0x17) {
        SoundMgr_PlaySE(0x68);
        SoundMgr_SetPosXYZ(0x68, m[3], m[7], m[11]);
    } else if (state == 0x1C) {
        SoundMgr_PlaySE(0x69);
        SoundMgr_SetPosXYZ(0x69, m[3], m[7], m[11]);
    }
}

/* ItemHandler_Star @ 0x8003E540: per-frame handler while the kart holds a
 * star; counts the star down and clears the held item when it runs out. */

#include "game/types/KartDriver.h"
#include "game/types/KartHelper.h"


unsigned char Input_IsItemButtonPressed(void *input);
int RenderObj_UseItem(struct KartDriver *kart, unsigned char force, unsigned char throwBack);

/* ASSUMED: compiled-out assertions (the conditions cannot be recovered);
 * with five the state machine no longer auto-inlines this handler. The
 * state machine is big, so its inline limit is halved to 256
 * (tools/inltrace.py): with the assertions this handler's estimate is 257,
 * ClearCurrentItem (162) included. Four were enough while the HomingMarker
 * calls in ClearCurrentItem were free functions (a member call weighs one
 * node less). The original probably had a few real statements or calls
 * here instead. */
#define KARTITEM_ASSERT(cond) ((void)0)

int ItemHandler_Star(KartDriver *kart, void *input)
{
    KARTITEM_ASSERT(kart != 0);
    KARTITEM_ASSERT(input != 0);
    KARTITEM_ASSERT(kart->starTime >= 0.0f);
    KARTITEM_ASSERT(kart->itemResult >= 0);
    KARTITEM_ASSERT(kart->starLocked <= 1);
    if (kart->starLocked == 1) {
        return;
    }
    if (Input_IsItemButtonPressed(input)) {
        RenderObj_UseItem(kart, 0, 0);
    }
    if (kart->itemResult > 10000) {
        if (--kart->itemResult == 10000) {
            kart->seSlots[kart->currentISESlot]->StopEffect(0, 1);
        }
    }
    if ((kart->starTime -= 1.0f) < 0.0f) {
        ClearCurrentItem(kart);
        kart->hitDir = 0;
    }
    return 1;
}

/* KartItem_TickEffectStage_a @ 0x8003E694: runs the repeating stage timer
 * of the held item effect, clearing the item when its uses run out. */

#include "game/types/KartDriver.h"
#include "game/types/KartHelper.h"


#include "game/types/ItemPick.h"


int KartItem_TickEffectStage_a(KartDriver *kart)
{
    if (kart->stageTimer <= 0.0f) {
        float scale = 0.0f;

        if (kart->stageLength < 0.0f) {
            if (kart->effectState != 0 && ItemEffectMgr_GetPickedSlot(kart->effectState) != 0) {
                scale = ItemEffectMgr_GetPickedSlot(kart->effectState)->index;
                kart->seSlots[kart->currentISESlot]->TickIfActiveNotBattle6(ItemEffectMgr_GetPickedSlot(kart->effectState)->kart, kart);
            }
        } else {
            scale = kart->stageLength;
        }
        kart->animFrame = 30.0f * scale + kart->dt;
        kart->seSlots[kart->currentISESlot]->StopEffect(0, 1);
    }
    kart->stageTimer = kart->stageTimer + kart->dt;
    if (kart->stageTimer >= 26.0f && kart->stageArmed == 1) {
        kart->stageArmed = 0;
        if (kart->itemResult > 0 && --kart->itemResult == 0) {
            ClearCurrentItem(kart);
            kart->frameEnd = 2.0f + kart->animFrame;
        }
    }
    if (kart->stageTimer >= 29.0f && kart->itemResult != 0) {
        kart->stageArmed = 1;
        kart->stageTimer = 0.0f;
    }
    return 1;
}

/* ItemHandler_Shell @ 0x8003E8BC: shell hit handler; waits out the initial
 * spin, then runs the stage timer like KartItem_TickEffectStage_a. */

#include "game/types/KartDriver.h"
#include "game/types/KartHelper.h"


#include "game/types/ItemPick.h"

int ItemHandler_Shell(KartDriver *kart)
{
    if (kart->animFrame < 10.0f) {
        kart->animFrame = kart->animFrame + kart->dt;
        if (kart->animFrame >= 10.0f) {
            kart->stageTimer = 0.0f;
        }
        return 1;
    }
    if (kart->stageTimer <= 0.0f) {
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
        kart->seSlots[kart->currentISESlot]->StopEffect(0, 1);
    }
    kart->stageTimer = kart->stageTimer + kart->dt;
    if (kart->stageTimer >= 16.0f && kart->stageArmed == 1) {
        kart->stageArmed = 0;
        if (kart->itemResult > 0 && --kart->itemResult == 0) {
            ClearCurrentItem(kart);
            kart->frameEnd = 2.0f + kart->animFrame;
        }
    }
    if (kart->stageTimer >= 19.0f && kart->itemResult != 0) {
        kart->stageArmed = 1;
        kart->stageTimer = 0.0f;
    }
    return 1;
}

/* KartItem_TickEffectStage_b @ 0x8003EB20: runs the repeating stage timer
 * of the held item effect, playing the hit sound for item kinds 4/5
 * and clearing the item when its uses run out. */

#include "game/types/KartDriver.h"
#include "game/types/KartHelper.h"


#include "game/types/Vec3f.h"

#include "game/types/ItemPick.h"


int KartItem_TickEffectStage_b(KartDriver *kart)
{
    if (kart->stageTimer <= 0.0f) {
        float scale = 0.0f;

        if (kart->stageLength < 0.0f) {
            if (kart->effectState != 0 && ItemEffectMgr_GetPickedSlot(kart->effectState) != 0) {
                scale = ItemEffectMgr_GetPickedSlot(kart->effectState)->index;
            }
        } else {
            scale = kart->stageLength;
        }
        kart->animFrame = 20.0f * scale + kart->dt;
        kart->seSlots[kart->currentISESlot]->StopEffect(0, 1);
    }
    kart->stageTimer = kart->stageTimer + kart->dt;
    if (kart->stageTimer >= 13.0f && kart->stageArmed == 1) {
        kart->stageArmed = 0;
        if (kart->currentItemId == ITEM_PIKOPIKO_HAMMER || kart->currentItemId == ITEM_PIKOPIKO_HAMMER_W) {
            float *mtx;
            Vec3f pos;

            SoundMgr_PlaySE(0xC0);
            if (kart->model == 0 || kart->driver == 0) {
                mtx = 0;
            } else {
                mtx = *kart->model->GetJObjLocalMatrix();
            }
            pos.x = mtx[3];
            pos.y = mtx[7];
            pos.z = mtx[11];
            SoundMgr_SetPos(0xC0, &pos);
        }
        if (kart->itemResult > 0 && --kart->itemResult == 0) {
            ClearCurrentItem(kart);
            kart->frameEnd = 2.0f + kart->animFrame;
        }
    }
    if (kart->stageTimer >= 19.0f && kart->itemResult != 0) {
        kart->stageArmed = 1;
        kart->stageTimer = 0.0f;
    }
    return 1;
}

/* KartItem_TickStunStateMachine @ 0x8003ED8C: steps the stun of the held
 * item effect and clears the item once the stun has run its course. */

#include "game/types/KartDriver.h"
#include "game/types/KartHelper.h"


int KartItem_TickStunStateMachine(KartDriver *kart)
{
    int slot = kart->currentISESlot;

    if (slot == -1) {
        return 0;
    }
    if (kart->effectPhase == 0 && kart->animFrame >= 14.0f) {
        kart->seSlots[slot]->StopEffect(0, 1);
        kart->effectPhase = 1;
    }
    if (kart->itemResult != 0 && kart->animFrame >= 190.0f) {
        kart->animFrame = 10.0f;
        kart->itemResult--;
    }
    if (kart->effectPhase == 1 && kart->animFrame >= 200.0f) {
        kart->seSlots[kart->currentISESlot]->SetItemLaunch(1);
        kart->effectPhase = 2;
        ClearCurrentItem(kart);
    }
    return 1;
}

/* KartItem_TickTrailingFx @ 0x8003EF20: steps the held item effect and keeps
 * its trailing sound effect following the kart until the item is cleared. */

#include "game/types/KartDriver.h"
#include "game/types/KartHelper.h"


#include "game/types/Vec3f.h"


int KartItem_TickTrailingFx(KartDriver *kart)
{
    int slot = kart->currentISESlot;
    int se;

    if (slot == -1) {
        return 0;
    }
    if (kart->effectPhase == 0 && kart->animFrame >= 5.0f) {
        kart->seSlots[slot]->StartCleanup(5);
        kart->effectPhase = 1;
    }
    se = ((kart->raceSlot & 0xF) << 27) | 0xB3;
    if (kart->effectPhase == 1) {
        float *mtx;
        Vec3f pos;

        if (!SoundMgr_IsActive(se)) {
            SoundMgr_PlaySE(se);
        }
        if (kart->model == 0 || kart->driver == 0) {
            mtx = 0;
        } else {
            mtx = *kart->model->GetJObjLocalMatrix();
        }
        pos.x = mtx[3];
        pos.y = mtx[7];
        pos.z = mtx[11];
        SoundMgr_SetPos(se, &pos);
    }
    if (kart->itemResult != 0 && kart->animFrame >= 85.0f) {
        kart->animFrame = 15.0f;
        kart->itemResult--;
    }
    if (kart->effectPhase == 1 && kart->animFrame >= 85.0f) {
        kart->seSlots[kart->currentISESlot]->SetItemLaunch(1);
        kart->effectPhase = 2;
        ClearCurrentItem(kart);
        SoundMgr_Stop(se);
    }
    return 1;
}

/* RenderObj_CleanupItem @ 0x8003F13C: once the held item effect has run
 * long enough, hand it to the ISE cleanup and clear the held item. */

#include "game/types/KartDriver.h"
#include "game/types/KartHelper.h"


int RenderObj_CleanupItem(KartDriver *kart, void *arg)
{
    if (kart->currentISESlot == -1) {
        return 0;
    }
    if (kart->animFrame >= 9.0f) {
        if (kart->iseActive == 1) {
            if (kart->itemKind == 6 && kart->homingMarker->IsLockedOn() && kart->effectState != 0 &&
                ItemEffectMgr_GetPickedSlot(kart->effectState) != 0) {
                kart->seSlots[kart->currentISESlot]->TickIfActiveNotBattle6(ItemEffectMgr_GetPickedSlot(kart->effectState)->kart, kart);
                RaceVoice_SetHomingTarget(kart->raceSlot, ItemEffectMgr_GetPickedSlot(kart->effectState)->kart->raceSlot);
            }
            kart->seSlots[kart->currentISESlot]->StartCleanup((int)arg);
        }
        kart->iseActive = 0;
        ClearCurrentItem(kart);
    }
    return 1;
}

#include "game/types/KartDriver.h"

extern struct clCarObject *GetPlayerCarObject(void *item);
#include "game/car.h"

/* 0x8003F2D8: pass a parameter to the player car's render object and ISE. */
void KartItem_BroadcastParamToCarAndISE(KartDriver *item, int param)
{
    clCarObject *car = GetPlayerCarObject(item);
    void *target;

    if (car != 0) {
        target = car->GetDriver()->rubStar;
        if (target != 0) {
            ((clRubStar *)target)->OnItem(param, item);
        }
    }
    if (item->localPlayer && item->rubDisp != 0) {
        if (item->rubDispId == -1) {
            ((clRubDisp *)item->rubDisp)->Show(param);
        }
        item->rubDispId = param;
    }
}

/*
 * Small KartItem / RenderObj field accessors, 0x8003F364..0x8003F418.
 */

void RenderObj_ToggleLapSegment(KartDriver *obj, int segment)
{
    if (segment == -1) {
        obj->lapSegment = (obj->lapSegment + 1) % 2;
    } else {
        obj->lapSegment = segment;
    }
}

void KartItem_SetRankIcon(KartDriver *obj, int value)
{
    obj->rankIcon = value;
}

void KartItem_SetPlayerName(KartDriver *obj, unsigned short *src)
{
    if (src == 0) {
        obj->playerName[0] = 0;
        return;
    }
    obj->playerName[0] = src[0];
    obj->playerName[1] = src[1];
    obj->playerName[2] = src[2];
    obj->playerName[3] = src[3];
    obj->playerName[4] = src[4];
    obj->playerName[5] = 0;
}

void KartItem_SetGoalReached(KartDriver *obj, unsigned char value)
{
    obj->goalReached = value;
}

void *KartItem_GetCurrentISESlot(KartDriver *obj)
{
    if (obj->currentISESlot < 0) {
        return 0;
    }
    return obj->seSlots[obj->currentISESlot];
}

void KartItem_SetParticipantIndex(KartDriver *obj, int value)
{
    obj->participantIndex = value;
}

/*
 * Kart rank-slot registration, 0x8003F418..0x8003F518.
 */

int RankSlot_AppendOrUpdate(unsigned char kart, int slotIndex, int character, void *name,
                            unsigned char flag18, unsigned char flag19, int icon, unsigned char enabled,
                            float value20, float value24, int index);


int KartItem_GetOrAssignId(KartDriver *kart) {
    if (kart->rankFixed == 1) {
        return kart->rank;
    }
    kart->rank = RankSlot_AppendOrUpdate(kart->localPlayer, kart->slot, kart->chara, kart->playerName, 0, 0,
                                             kart->rankIcon, 1, 0.0f, 0.0f, kart->rank);
    kart->rankFixed = 1;
    return kart->rank;
}

int KartMovement_CalcFinishPosition(KartDriver *kart, unsigned char finished) {
    if (kart->rankFixed == 1) {
        return kart->rank;
    }
    kart->rank = RankSlot_AppendOrUpdate(kart->localPlayer, kart->slot, kart->chara, kart->playerName, 0, 0,
                                             kart->rankIcon, finished, 0.0f, 0.0f, -1);
    kart->rankFixed = 1;
    return kart->rank;
}

#include "game/types/KartDriver.h"

/* The kart's movement side is the KartDriver itself. */

void KartMovement_SetRemainingLaps(KartDriver *km, int laps) {
    km->lap = (laps < 0) ? 0 : laps;
}


float KartMovement_GetVelocityMagnitude(KartDriver *km) {
    return Vec3_Magnitude((Vec3 *)km->velocity);
}

/* Merged from 2 per-TU views by tools/struct_merge.py: members are
 * the ones some TU accesses; the size is the largest any view declared. */

extern int g_kartStartSlot;

float *KartMovement_GetVelocityPtr(KartDriver *kart) {
    return kart->velocity;
}

int KartItem_SetVelocity(KartDriver *kart, float *vec) {
    if (vec == 0) {
        return 0;
    }
    kart->velocity[0] = vec[0];
    kart->velocity[1] = vec[1];
    kart->velocity[2] = vec[2];
    return 1;
}

int KartItem_IsAtStartSlot(KartDriver *kart) {
    if (kart->raceSlot != g_kartStartSlot) {
        return 0;
    }
    kart->homingMarker->Draw();
    return 1;
}

#include "game/types/KartDriver.h"


/* The kart item side is the KartDriver itself. */
void KartItem_TriggerStateAction(KartDriver *item) {
    item->homingMarker->Update();
}

#include "game/types/KartDriver.h"

/* The kart's movement side is the KartDriver itself. */

unsigned int KartMovement_CanReceiveItem(KartDriver *km, unsigned char checkNoItems) {
    int state = km->currentState;
    if (state == -1) return 0;
    if (state == -1) return 0;
    if (state == 0x17) return 0;
    if (state == 0x1c) return 0;
    if (km->refusesItems == 1) return 0;
    if ((checkNoItems != 0) && (km->noItems == 1)) return 0;
    return 1;
}

unsigned int GetAnimState(KartDriver *km) {
    return km->currentState;
}

/*
 * Cancel the held item and queue the default animation, 0x8003F668..0x8003F77C.
 */


static inline void CancelCurrentItem(KartDriver *kart) {
    int slot = kart->currentISESlot;

    if (slot != -1) {
        if (kart->iseActive == 1) {
            kart->seSlots[slot]->Deactivate();
        }
        kart->refusesItems = 0;
        kart->iseActive = 0;
        kart->effectPhase = 0;
        kart->currentISESlot = -1;
        kart->currentItemId = -1;
        kart->throwBack = 0;
        if (kart->effectState != 0) {
            ItemEffectState_Init(kart->effectState, -1);
        }
        kart->showAccessory = 0;
        kart->homingMarker->SetTarget(0);
        kart->homingMarker->Stop();
        if (kart->fAllDisp != 0) {
            kart->fAllDisp->active = 0;
        }
        if (kart->mslDisp != 0) {
            kart->mslDisp->active = 0;
        }
        kart->homingMarker->Stop();
    }
    SetAnimState(kart, -1, 0, 1, 1.0f, 1.0f, 0.1f, (-1.0f));
    kart->hitDir = 0;
}


int KartItem_CancelAndQueueDefault(KartDriver *kart) {
    if (kart->hitDir == 0) {
        return 0;
    }
    CancelCurrentItem(kart);
    return 1;
}

/* ---- KartDriver::InitFull (0x8003F77C) ---- */
/* 31 TUs merged by tools/merge_tus.py, .text 0x8003f77c..0x80045950.
 * Each section is the preprocessed original TU with its names suffixed _pN
 * (tools/extab_user_renames.json maps the symbols back). */
/* ==== pool (tools/data2c.py) ==== */
/* The unit's .rodata (0x802E9F80..0x802EAF00), still as objects cut by value
 * (tools/data2c.py). The functions reach them through the unit's .rodata
 * anchor. */
/* element type read off the values (all floats), not from code */
#include "game/speed_curves.h"
/* The model file tables. Their strings are literals: the compiler places an
 * initializer's literals in .rodata while it parses it, which is where the
 * target has them (0x802EA37C..0x802EAC60). */
static unsigned char KartDriver_InitFull_data_803F5928[120] = { 0x3D, 0x32, 0x4E, 0x3E, 0x6D, 0x3F, 0x33, 0x6C, 0x52, 0x50, 0x39, 0x40, 0x3A, 0x2B, 0x5D, 0x5C, 0x5B, 0x2D, 0x2C, 0x46, 0x4A, 0x08, 0x71, 0x72, 0x69, 0x5A, 0x2E, 0x2F, 0x30, 0x31, 0x74, 0x54, 0x6E, 0x73, 0x29, 0x59, 0x17, 0x1A, 0x1C, 0x1B, 0x19, 0x1D, 0x22, 0x23, 0x55, 0x5E, 0x3C, 0x24, 0x5F, 0x60, 0x02, 0x01, 0x44, 0x43, 0x26, 0x25, 0x4D, 0x15, 0x78, 0x0A, 0x56, 0x0C, 0x42, 0x1F, 0x41, 0x12, 0x6F, 0x14, 0x3B, 0x1E, 0x75, 0x0B, 0x51, 0x0D, 0x4C, 0x20, 0x38, 0x09, 0x77, 0x11, 0x7A, 0x16, 0x47, 0x03, 0x58, 0x18, 0x48, 0x10, 0x37, 0x06, 0x34, 0x13, 0x2A, 0x0E, 0x76, 0x04, 0x05, 0x61, 0x27, 0x6B, 0x28, 0x6A, 0x07, 0x79, 0x0F, 0x21, 0x4F, 0x53, 0x65, 0x4B, 0x57, 0x45, 0x70, 0x67, 0x66, 0x62, 0x68, 0x63, 0x00, 0x00 };
static char *mario_shadow_dat[13] = {
    "mario_shadow.dat",
    "luigi_shadow.dat",
    "wario_shadow.dat",
    "peach_shadow.dat",
    "koopa_shadow.dat",
    "kinopio_shadow.dat",
    "donkey_shadow.dat",
    "yoshi_shadow.dat",
    "pacman_shadow.dat",
    "mspacman_shadow.dat",
    "monster_shadow.dat",
    "waluigi_shadow.dat",
    "mametch_shadow.dat"
};
static char *mario_sp_shadow_dat[13] = {
    "mario_sp_shadow.dat",
    "luigi_sp_shadow.dat",
    "wario_sp_shadow.dat",
    "peach_sp_shadow.dat",
    "koopa_sp_shadow.dat",
    "kinopio_sp_shadow.dat",
    "donkey_sp_shadow.dat",
    "yoshi_sp_shadow.dat",
    "pacman_sp_shadow.dat",
    "mspacman_sp_shadow.dat",
    "monster_sp_shadow.dat",
    "waluigi_sp_shadow.dat",
    "mametch_sp_shadow.dat"
};
static char *mario_b_handle_dat[13][4] = {
    "mario_b_handle.dat",
    "mario_b_tamb_cen.dat",
    "mario_b_tamb_l.dat",
    "mario_b_tamb_r.dat",
    "luigi_b_handle.dat",
    "luigi_b_tamb_cen.dat",
    "luigi_b_tamb_l.dat",
    "luigi_b_tamb_r.dat",
    "wario_b_handle.dat",
    "wario_b_tamb_cen.dat",
    "wario_b_tamb_l.dat",
    "wario_b_tamb_r.dat",
    "peach_b_handle.dat",
    "peach_b_tamb_cen.dat",
    "peach_b_tamb_l.dat",
    "peach_b_tamb_r.dat",
    "koopa_b_handle.dat",
    "koopa_b_tamb_cen.dat",
    "koopa_b_tamb_l.dat",
    "koopa_b_tamb_r.dat",
    "kinopio_b_handle.dat",
    "kinopio_b_tamb_cen.dat",
    "kinopio_b_tamb_l.dat",
    "kinopio_b_tamb_r.dat",
    "donkey_b_handle.dat",
    "donkey_b_tamb_cen.dat",
    "donkey_b_tamb_l.dat",
    "donkey_b_tamb_r.dat",
    "yoshi_b_handle.dat",
    "yoshi_b_tamb_cen.dat",
    "yoshi_b_tamb_l.dat",
    "yoshi_b_tamb_r.dat",
    "pacman_b_handle.dat",
    "pacman_b_tamb_cen.dat",
    "pacman_b_tamb_l.dat",
    "pacman_b_tamb_r.dat",
    "mspacman_b_handle.dat",
    "mspacman_b_tamb_cen.dat",
    "mspacman_b_tamb_l.dat",
    "mspacman_b_tamb_r.dat",
    "monster_b_handle.dat",
    "monster_b_tamb_cen.dat",
    "monster_b_tamb_l.dat",
    "monster_b_tamb_r.dat",
    "waluigi_b_handle.dat",
    "waluigi_b_tamb_cen.dat",
    "waluigi_b_tamb_l.dat",
    "waluigi_b_tamb_r.dat",
    "mametch_b_handle.dat",
    "mametch_b_tamb_cen.dat",
    "mametch_b_tamb_l.dat",
    "mametch_b_tamb_r.dat"
};
static void *robo_mario_handle_dat[49] = {
    (void *)"robo_mario_handle.dat",
    (void *)"robo_mario_item_handle.dat",
    (void *)"robo_mario_item_handle.dat",
    0,
    0,
    (void *)"robo_mario_tamb_cen.dat",
    (void *)"robo_mario_item_pa_tamb.dat",
    (void *)"robo_mario_item_goo_tamb.dat",
    0,
    0,
    (void *)"robo_mario_tamb_l.dat",
    (void *)"robo_mario_item_pa_tamb_l.dat",
    (void *)"robo_mario_item_goo_tamb_l.dat",
    0,
    0,
    (void *)"robo_mario_tamb_r.dat",
    (void *)"robo_mario_item_pa_tamb_r.dat",
    (void *)"robo_mario_item_goo_tamb_r.dat",
    0,
    0,
    0,
    0,
    0,
    (void *)"robo_mario_item_attack.dat",
    (void *)"robo_mario_jump.dat",
    (void *)"robo_mario_item_jump.dat",
    0,
    0,
    (void *)"robo_mario_item_b_attack.dat",
    (void *)"robo_mario_turbo_lv1.dat",
    (void *)"robo_mario_item_turbo_lv1.dat",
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
    (void *)"robo_mario_hyouji_b.dat",
    (void *)"robo_mario_bone_a.dat",
    (void *)"robo_mario_bone_b.dat",
    0,
    0,
    (void *)&robo_mario_handle_dat,
    0,
    0,
    0,
    0,
    0,
    (void *)"robo_mario_hyouji_w.dat",
    (void *)"robo_mario_bone_a.dat",
    (void *)"robo_mario_bone_b.dat",
    0,
    0,
    (void *)&robo_mario_handle_dat,
    0,
    0,
    0,
    0
};
/* The robot driver's joint names KartDriver::InitFull looks up. */
const char *g_jointNameInfo = "chara_robo_mario_info_null_joint";
const char *g_jointNameHandNull = "chara_robo_mario_r_hand_null_joint";
const char *g_jointNameHandGoo = "chara_robo_mario_hand_goo_joint";
const char *g_jointNameHandPa = "chara_robo_mario_hand_pa_joint";
const char *g_jointNameHead = "chara_robo_mario_head_null_joint";
/* The strings of KartDriver::InitFull, file-local so that the function reaches
 * them through the unit's .rodata anchor. */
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
/* [32]: four more zero bytes end the unit's .rodata (0x802EAEFC); kept here so the
 * section keeps its size */


#include "game/ItemClassTable.h"
extern float g_kartAnimUseItemSpeed;
extern float g_kartAnimUseItemBlendIn;
extern float g_kartAnimUseItemBlendOut;
extern float g_kartAnimUseItemWeight;
extern float g_kartAnimUseCat0BSpeed;
extern float g_kartAnimUseCat0BBlendIn;
extern float g_kartAnimUseCat0BBlendOut;
extern float g_kartAnimUseCat0BWeight;
extern float g_kartAnimUseCat01Speed;
extern float g_kartAnimUseCat01BlendIn;
extern float g_kartAnimUseCat01BlendOut;
extern float g_kartAnimUseCat01Weight;
extern float g_kartAnimUseCat09Speed;
extern float g_kartAnimUseCat09BlendIn;
extern float g_kartAnimUseCat09BlendOut;
extern float g_kartAnimUseCat09Weight;
/* 0x8003E41C (game/SetAnimState.c): every kart view below passes its kart. */
void SetAnimState(void *self, int state, int param, unsigned char loop,
float speed, float blendIn, float blendOut, float weight);

int RenderObj_UseItem(KartDriver *kart, unsigned char force, unsigned char throwBack) {
    ItemClassRow *data;
    ItemUseStats *stats;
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
        stats->banana++;
        break;
    case 2:
    case 3:
    case 4:
    case 10:
    case 11:
        stats->shell++;
        break;
    case 5:
    case 6:
    case 8:
        stats->cat5_6_8++;
        break;
    case 7:
    case 9:
        stats->cat7_9++;
        break;
    }
    if (throwBack == 1 && data->canThrowBackward == 0) {
        throwBack = 0;
    }
    if (throwBack == 1) {
        kart->itemKind = -1;
    } else if (kart->currentItemId == ITEM_BANANA_HOU_2) {
        kart->itemKind = 6;
    } else if (kart->currentItemId == ITEM_DOKU_BANANA_HOU_2) {
        kart->itemKind = 6;
    } else if (kart->currentItemId == ITEM_KINOKO_HOU_2) {
        kart->itemKind = 6;
    } else {
        kart->itemKind = data->equipEffect;
    }
    if (kart->currentItemId == ITEM_BIYOYON_PUNCH) {
        SetAnimState(kart, 0x2D, (int)data, 0, 1.0f, 0.1f, 0.1f, 95.0f);
    } else if (kart->currentItemId == ITEM_NINNIKU) {
        SetAnimState(kart, 0x2E, (int)data, 0, 1.0f, 0.1f, 0.1f, 25.0f);
    } else if (kart->currentItemId == ITEM_ONARA) {
        SetAnimState(kart, 0x2F, (int)data, 0, 1.0f, 0.1f, 0.1f, 25.0f);
    } else if (kart->currentItemId == ITEM_PRINCESS_DRINK) {
        SetAnimState(kart, 0x2D, (int)data, 0, 1.0f, 0.1f, 0.1f, 25.0f);
    } else if (kart->currentItemId == ITEM_NIKU) {
        SetAnimState(kart, 0x2D, (int)data, 0, 1.0f, 0.1f, 0.1f, 25.0f);
    } else if (kart->currentItemId == ITEM_KILLER_2) {
        SetAnimState(kart, 0x2E, (int)data, 0, 1.0f, 0.1f, 0.1f, 50.0f);
    } else if (kart->currentItemId == ITEM_HONOO_NO_MOTO) {
        SetAnimState(kart, 0x2F, (int)data, 0, 1.0f, 0.1f, 0.1f, 85.0f);
    } else if (kart->currentItemId == ITEM_OISII_BANANA) {
        SetAnimState(kart, 0x2F, (int)data, 0, 1.0f, 0.1f, 0.1f, 25.0f);
    } else if (kart->currentItemId == ITEM_CONGA) {
        SetAnimState(kart, 0x30, (int)data, 0, 1.0f, 0.1f, 0.1f, 215.0f);
    } else if (kart->currentItemId == ITEM_MONSTER_ESA) {
        SetAnimState(kart, 0x2D, (int)data, 0, 1.0f, 0.1f, 0.1f, 25.0f);
    } else if (kart->currentItemId == ITEM_BERO) {
        SetAnimState(kart, 0x2D, (int)data, 0, 1.0f, 0.1f, 0.1f, 95.0f);
    } else if (throwBack == 1) {
        SetAnimState(kart, 0x1C, (int)data, 0, g_kartAnimUseItemSpeed, g_kartAnimUseItemBlendIn, g_kartAnimUseItemBlendOut, g_kartAnimUseItemWeight);
    } else if (kart->currentItemId == ITEM_TARU) {
        SetAnimState(kart, 0x2D, (int)data, 0, 1.0f, 0.1f, 0.1f, 25.0f);
    } else if (data->category == 5) {
        SetAnimState(kart, 0x17, (int)data, 0, g_kartAnimUseItemSpeed, g_kartAnimUseItemBlendIn, g_kartAnimUseItemBlendOut, g_kartAnimUseItemWeight);
    } else if (data->category == 6) {
        SetAnimState(kart, 0x1C, (int)data, 0, g_kartAnimUseItemSpeed, g_kartAnimUseItemBlendIn, g_kartAnimUseItemBlendOut, g_kartAnimUseItemWeight);
    } else if (data->category == 7) {
        SetAnimState(kart, 0x1C, (int)data, 0, g_kartAnimUseItemSpeed, g_kartAnimUseItemBlendIn, g_kartAnimUseItemBlendOut, g_kartAnimUseItemWeight);
    } else if (data->category == 0xB) {
        SetAnimState(kart, 0x1D, (int)data, 0, g_kartAnimUseCat0BSpeed, g_kartAnimUseCat0BBlendIn, g_kartAnimUseCat0BBlendOut, g_kartAnimUseCat0BWeight);
    } else if (data->category == 1) {
        SetAnimState(kart, 0x28, (int)data, 0, g_kartAnimUseCat01Speed, g_kartAnimUseCat01BlendIn, g_kartAnimUseCat01BlendOut, g_kartAnimUseCat01Weight);
    } else if (data->category == 3) {
        SetAnimState(kart, 0x26, (int)data, 0, g_kartAnimUseItemSpeed, g_kartAnimUseItemBlendIn, g_kartAnimUseItemBlendOut, g_kartAnimUseItemWeight);
    } else if (data->category == 9) {
        SetAnimState(kart, 0x27, (int)data, 0, g_kartAnimUseCat09Speed, g_kartAnimUseCat09BlendIn, g_kartAnimUseCat09BlendOut, g_kartAnimUseCat09Weight);
    } else {
        SetAnimState(kart, 0x17, (int)data, 0, g_kartAnimUseItemSpeed, g_kartAnimUseItemBlendIn, g_kartAnimUseItemBlendOut, g_kartAnimUseItemWeight);
    }
    if (kart->currentItemId == ITEM_KLAXON) {
        if (kart->starLocked == 1) {
            kart->starLocked = 0;
            kart->starTime = 60.0f;
        }
        kart->itemResult = 0x2716;
    } else {
        kart->hitDir = 0;
    }
    if (kart->currentItemId == ITEM_HAMMER_L) {
        kart->itemResult = 20;
    } else if (kart->currentItemId == ITEM_HAMMER_M) {
        kart->itemResult = 20;
    } else if (kart->currentItemId == ITEM_KINOKO_HAMMER) {
        kart->itemResult = 20;
    } else if (kart->currentItemId == ITEM_PIKOPIKO_HAMMER) {
        kart->itemResult = 20;
    } else if (kart->currentItemId == ITEM_PIKOPIKO_HAMMER_W) {
        kart->itemResult = 20;
    } else if (kart->currentItemId == ITEM_10T_HAMMER) {
        kart->itemResult = 20;
    } else if (kart->currentItemId == ITEM_MONSTER_HAMMER) {
        kart->itemResult = 20;
    } else if (kart->currentItemId == ITEM_HARISEN) {
        kart->itemResult = 20;
    } else if (kart->currentItemId == ITEM_BIYOYON_PUNCH) {
        kart->itemResult = 20;
    } else if (kart->currentItemId == ITEM_BERO) {
        kart->itemResult = 20;
    } else if (kart->currentItemId == ITEM_DENGEKI_STICK) {
        kart->itemResult = 20;
    } else if (kart->currentItemId == ITEM_FRYING_PAN) {
        kart->itemResult = 20;
    } else if (kart->currentItemId == ITEM_CONGA) {
        kart->itemResult = 2;
    } else if (kart->currentItemId == ITEM_HONOO_NO_MOTO) {
        kart->itemResult = 3;
    } else if (kart->currentItemId == ITEM_DODEKA_ENPITU) {
        kart->itemResult = 10;
    } else if (kart->currentItemId == ITEM_SPANNER) {
        kart->itemResult = 10;
    }
    kart->spinAngle = 0.0f;
    if (kart->currentItemId == ITEM_KILLER_2) {
        kart->spinFrame = 0;
    } else {
        kart->spinFrame = -1;
    }
    if (kart->currentItemId == ITEM_DENGEKI_STICK) {
        kart->seSlots[kart->currentISESlot]->StopEffect(1, 1);
    }
    if (data->category == 9) {
        kart->equipTimer = 0x2C;
    }
    if (data->category == 5) {
        kart->chargeIconPending = 1;
    }
    if (throwBack == 1) {
        kart->throwBack = 1;
    } else {
        kart->throwBack = 0;
    }
    if (kart->currentItemId == ITEM_MAGIC_HAND) {
        kart->noItems = 1;
    } else if (kart->currentItemId == ITEM_HEART) {
        kart->noItems = 1;
    } else if (kart->currentItemId == ITEM_KYUUSYUU_KINOKO) {
        kart->noItems = 1;
    } else if (kart->currentItemId == ITEM_HANSYA_SHIELD) {
        kart->noItems = 1;
    } else {
        kart->noItems = 0;
    }
    kart->refusesItems = 1;
    RaceVoice_OnItemUse(kart->raceSlot, kart->currentItemId);
    return 1;
}

extern float g_kartAnimHoldShellSpeed;
extern float g_kartAnimHoldShellBlendIn;
extern float g_kartAnimHoldShellBlendOut;
extern float g_kartAnimHoldShellWeight;
static inline int GetItemKind(int id) {
    return ItemClass_LookupBounded(id)->category;
}

int KartMovement_EquipItem(KartDriver *kart, int item) {
    ItemUseStats *state;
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
    state->equipped = 1;
    state->itemId = item;
    slot = kart->currentISESlot;
    if (slot != -1) {
        if (kart->iseActive == 1) {
            kart->seSlots[slot]->Deactivate();
        }
        kart->refusesItems = 0;
        kart->iseActive = 0;
        kart->effectPhase = 0;
        kart->currentISESlot = -1;
        kart->currentItemId = -1;
        kart->throwBack = 0;
        if (kart->effectState != 0) {
            ItemEffectState_Init(kart->effectState, -1);
        }
        kart->showAccessory = 0;
        kart->homingMarker->SetTarget(0);
        kart->homingMarker->Stop();
        if (kart->fAllDisp != 0) {
            kart->fAllDisp->active = 0;
        }
        if (kart->mslDisp != 0) {
            kart->mslDisp->active = 0;
        }
        kart->homingMarker->Stop();
    }
    for (slot = 0; slot < 10; slot++) {
        if (!kart->seSlots[slot]->IsActive()) {
            break;
        }
    }
    if (slot >= 10) {
        SetAnimState(kart, -1, 0, 1, 1.0f, 1.0f, 0.1f, (-1.0f));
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
    kart->a2BC = (-1.0f);
    kart->chargeIconPending = 0;
    kart->seSlots[slot]->Init(kart, kart->slot, kart->contextSlot, item);
    SetAnimState(kart, 1, 0, 1, g_kartAnimHoldShellSpeed, g_kartAnimHoldShellBlendIn, g_kartAnimHoldShellBlendOut, g_kartAnimHoldShellWeight);
    if (kart->chara == 2 && kart->currentItemId == ITEM_ONARA) {
        kart->hitDir = 3;
        kart->face = 0;
    } else if (kart->chara == 2 && kart->currentItemId == ITEM_HANAKUSO_BAKUDAN) {
        kart->hitDir = 4;
        kart->face = 2;
    } else if (kart->chara == 6 && kart->currentItemId == ITEM_JUMBO_BANANA) {
        kart->hitDir = 3;
        kart->face = 1;
    } else if (kart->chara == 7 && kart->currentItemId == ITEM_BERO) {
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
        if (kart->currentItemId == ITEM_BANANA_HOU_2) {
            JObj_SetExpressionByIndex(kart, 0);
        } else if (kart->currentItemId == ITEM_DOKU_BANANA_HOU_2) {
            JObj_SetExpressionByIndex(kart, 1);
        } else if (kart->currentItemId == ITEM_KINOKO_HOU_2) {
            JObj_SetExpressionByIndex(kart, 2);
        } else if (kart->currentItemId == ITEM_KILLER_2) {
            JObj_SetExpressionByIndex(kart, 3);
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
        if (kart->currentItemId == ITEM_KILLER_2) {
            kart->fAllDisp->active = 1;
        }
    }
    if (kart->mslDisp != 0) {
        if ((GetItemKind(kart->currentItemId) == 5 || GetItemKind(kart->currentItemId) == 9) &&
            kart->currentItemId != ITEM_KILLER_2 && (signed char)effect == -1) {
            kart->mslDisp->active = 1;
        }
    }
    kart->chargeIconPending = 0;
    return 1;
}


int KartItem_CancelIfNotForced(KartDriver *kart) {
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

int KartMovement_GetCurrentItemId(KartDriver *km) {
    return km->currentItemId;
}

#include "game/types/CharacterEntry.h"
extern float g_kartAnimJumpSpeed;
extern float g_kartAnimJumpBlendIn;
extern float g_kartAnimJumpBlendOut;
extern float g_kartAnimJumpWeight;
extern float g_kartAnimWallHitSpeed;
extern float g_kartAnimWallHitBlendIn;
extern float g_kartAnimWallHitBlendOut;
extern float g_kartAnimWallHitWeight;
extern float g_kartAnimKnockdownSpeed;
extern float g_kartAnimKnockdownBlendIn;
extern float g_kartAnimKnockdownBlendOut;
extern float g_kartAnimKnockdownWeight;
CharacterEntry *GetCharacterDataEntry(int id);

void KartMovement_ResetOnTimeout(KartDriver *kart) {
    if (kart->iseActive == 1) {
        kart->seSlots[kart->currentISESlot]->Deactivate();
    }
    kart->refusesItems = 0;
    kart->iseActive = 0;
    kart->effectPhase = 0;
    kart->currentISESlot = -1;
    kart->currentItemId = -1;
    kart->throwBack = 0;
    if (kart->effectState != 0) {
        ItemEffectState_Init(kart->effectState, -1);
    }
    kart->showAccessory = 0;
    kart->homingMarker->SetTarget(0);
    kart->homingMarker->Stop();
    if (kart->fAllDisp != 0) {
        kart->fAllDisp->active = 0;
    }
    if (kart->mslDisp != 0) {
        kart->mslDisp->active = 0;
    }
    kart->homingMarker->Stop();
    kart->currentState = 0x2B;
    kart->animFrame = 0.0f;
    kart->dt = 1.0f;
    kart->finished = 1;
    kart->face = GetCharacterDataEntry(kart->chara)->timeoutAnim;
    if (kart->headHappyJoint != 0) {
        JObj_Hide(kart->driver, kart->headHappyJoint, 0x10);
    }
    if (kart->headNormalJoint != 0) {
        JObj_Hide(kart->driver, kart->headNormalJoint, 0x10);
    }
    if (kart->headSadJoint != 0) {
        JObj_Show(kart->driver, kart->headSadJoint, 0x10);
    }
}
void KartMovement_ResetOnGoal(KartDriver *kart) {
    if (kart->iseActive == 1) {
        kart->seSlots[kart->currentISESlot]->Deactivate();
    }
    kart->refusesItems = 0;
    kart->iseActive = 0;
    kart->effectPhase = 0;
    kart->currentISESlot = -1;
    kart->currentItemId = -1;
    kart->throwBack = 0;
    if (kart->effectState != 0) {
        ItemEffectState_Init(kart->effectState, -1);
    }
    kart->showAccessory = 0;
    kart->homingMarker->SetTarget(0);
    kart->homingMarker->Stop();
    if (kart->fAllDisp != 0) {
        kart->fAllDisp->active = 0;
    }
    if (kart->mslDisp != 0) {
        kart->mslDisp->active = 0;
    }
    kart->homingMarker->Stop();
    kart->currentState = 0x2A;
    kart->animLoop = 0;
    kart->animFrame = 0.0f;
    kart->dt = 1.0f;
    kart->finished = 1;
    kart->face = GetCharacterDataEntry(kart->chara)->goalAnim;
    if (kart->headHappyJoint != 0) {
        JObj_Show(kart->driver, kart->headHappyJoint, 0x10);
    }
    if (kart->headNormalJoint != 0) {
        JObj_Hide(kart->driver, kart->headNormalJoint, 0x10);
    }
    if (kart->headSadJoint != 0) {
        JObj_Hide(kart->driver, kart->headSadJoint, 0x10);
    }
}
int ItemHit_CommonKnockdown(KartDriver *kart) {
    if (kart->currentState != 0) {
        return 0;
    }
    if (kart->hitDir != 0) {
        return 0;
    }
    SetAnimState(kart, 0x25, 0, 1, g_kartAnimKnockdownSpeed, g_kartAnimKnockdownBlendIn, g_kartAnimKnockdownBlendOut, g_kartAnimKnockdownWeight);
    return 1;
}
int SetAnimWallHitA(KartDriver *kart) {
    if (kart->currentState != 0) {
        return 0;
    }
    if (kart->wallHitTimer != 0) {
        return 0;
    }
    if (kart->currentItemId == ITEM_ONARA) {
        return 0;
    }
    if (kart->hitDir == 0) {
        SetAnimState(kart, 0x21, 0, 1, g_kartAnimWallHitSpeed, g_kartAnimWallHitBlendIn, g_kartAnimWallHitBlendOut, 30.0f + g_kartAnimWallHitWeight);
    } else if (kart->hitDir == 3) {
        SetAnimState(kart, 0x23, 0, 1, g_kartAnimWallHitSpeed, g_kartAnimWallHitBlendIn, g_kartAnimWallHitBlendOut, g_kartAnimWallHitWeight);
    } else if (kart->hitDir == 4) {
        SetAnimState(kart, 0x24, 0, 1, g_kartAnimWallHitSpeed, g_kartAnimWallHitBlendIn, g_kartAnimWallHitBlendOut, g_kartAnimWallHitWeight);
    } else {
        SetAnimState(kart, 0x22, 0, 1, g_kartAnimWallHitSpeed, g_kartAnimWallHitBlendIn, g_kartAnimWallHitBlendOut, 30.0f + g_kartAnimWallHitWeight);
    }
    kart->animFrame = 30.0f;
    kart->wallHitTimer = 0x3C;
    return 1;
}
int SetAnimWallHitB(KartDriver *kart) {
    if (kart->currentState != 0) {
        return 0;
    }
    if (kart->wallHitTimer != 0) {
        return 0;
    }
    if (kart->currentItemId == ITEM_ONARA) {
        return 0;
    }
    if (kart->hitDir == 0) {
        SetAnimState(kart, 0x21, 0, 1, g_kartAnimWallHitSpeed, g_kartAnimWallHitBlendIn, g_kartAnimWallHitBlendOut, g_kartAnimWallHitWeight);
    } else if (kart->hitDir == 3) {
        SetAnimState(kart, 0x23, 0, 1, g_kartAnimWallHitSpeed, g_kartAnimWallHitBlendIn, g_kartAnimWallHitBlendOut, g_kartAnimWallHitWeight);
    } else if (kart->hitDir == 4) {
        SetAnimState(kart, 0x24, 0, 1, g_kartAnimWallHitSpeed, g_kartAnimWallHitBlendIn, g_kartAnimWallHitBlendOut, g_kartAnimWallHitWeight);
    } else {
        SetAnimState(kart, 0x22, 0, 1, g_kartAnimWallHitSpeed, g_kartAnimWallHitBlendIn, g_kartAnimWallHitBlendOut, g_kartAnimWallHitWeight);
    }
    kart->animFrame = 0.0f;
    kart->wallHitTimer = 0x3C;
    return 1;
}
int SetAnimSpin(KartDriver *kart) {
    if (kart->currentState != 0) {
        return 0;
    }
    if (kart->hitDir == 0) {
        SetAnimState(kart, 0x18, 0, 1, g_kartAnimJumpSpeed, g_kartAnimJumpBlendIn, g_kartAnimJumpBlendOut, g_kartAnimJumpWeight);
    } else if (kart->hitDir == 3) {
        SetAnimState(kart, 0x1A, 0, 1, g_kartAnimJumpSpeed, g_kartAnimJumpBlendIn, g_kartAnimJumpBlendOut, g_kartAnimJumpWeight);
    } else if (kart->hitDir == 4) {
        SetAnimState(kart, 0x1B, 0, 1, g_kartAnimJumpSpeed, g_kartAnimJumpBlendIn, g_kartAnimJumpBlendOut, g_kartAnimJumpWeight);
    } else {
        SetAnimState(kart, 0x19, 0, 1, g_kartAnimJumpSpeed, g_kartAnimJumpBlendIn, g_kartAnimJumpBlendOut, g_kartAnimJumpWeight);
    }
    return 1;
}

typedef unsigned char u8;
typedef int s32;
#include "game/types/Quat.h"
#include "game/types/Vec3.h"
typedef struct HSD_JObj HSD_JObj;
#include "game/types/HSD_JObj.h"
struct HSD_JObj;
struct ItemEffectBus;
struct KartHelper;
typedef KartDriver KartDriver;
/* The C view of KartDriver (game/types/KartDriver.h). Its clNormal3D, HomingMarker,
 * EffectState, ItemUseStats and KartTireFX pointers are void * here: those are C++
 * types the later C++ part defines, and a tag first declared in C mode cannot
 * be defined there. */
extern float g_kartAnimFireballHitSpeed;
extern float g_kartAnimFireballHitBlendIn;
extern float g_kartAnimFireballHitBlendOut;
extern float g_kartAnimFireballHitWeight;
extern float g_kartAnimHitSideSpeed;
extern float g_kartAnimHitSideBlendIn;
extern float g_kartAnimHitSideBlendOut;
extern float g_kartAnimHitSideWeight;
extern float g_kartAnimHitFrontSpeed;
extern float g_kartAnimHitFrontBlendIn;
extern float g_kartAnimHitFrontBlendOut;
extern float g_kartAnimHitFrontWeight;

int KartReaction_Front(KartDriver *self) {
    if (self->animLoop == 0) {
        return 0;
    }
    if (self->currentState != 0) {
        return 0;
    }
    if (self->currentItemId == ITEM_ONARA) {
        return 0;
    }
    SetAnimState(self, 0x16, 0, 1, g_kartAnimHitFrontSpeed, g_kartAnimHitFrontBlendIn, g_kartAnimHitFrontBlendOut, g_kartAnimHitFrontWeight);
    return 1;
}
int KartReaction_Side(KartDriver *self) {
    if (self->animLoop == 0) {
        return 0;
    }
    if (self->currentState != 0) {
        return 0;
    }
    if (self->currentItemId == ITEM_ONARA) {
        return 0;
    }
    SetAnimState(self, 0x15, 0, 1, g_kartAnimHitSideSpeed, g_kartAnimHitSideBlendIn, g_kartAnimHitSideBlendOut, g_kartAnimHitSideWeight);
    return 1;
}
int KartReaction_Rear(KartDriver *self) {
    if (self->animLoop == 0) {
        return 0;
    }
    if (self->currentItemId == ITEM_ONARA) {
        return 0;
    }
    SetAnimState(self, 0x14, 0, 1, g_kartAnimFireballHitSpeed, g_kartAnimFireballHitBlendIn, g_kartAnimFireballHitBlendOut, g_kartAnimFireballHitWeight);
    return 1;
}

struct HSD_JObj;
struct ItemEffectBus;
struct KartHelper;
typedef float Mtx[3][4];
extern float (*KartDriver_GetJointByIdx_p6(KartDriver *self, int idx))[4];
static inline float (*KartDriver_GetRootMtx(KartDriver *self))[4] {
    if (self->model == 0 || self->driver == 0) {
        return 0;
    }
    return self->model->GetJObjLocalMatrix();
}
void KartDriver_GetJointPosition(KartDriver *self, int idx, float *out) {
    float(*mtx)[4];
    if (idx == -1) {
        mtx = KartDriver_GetRootMtx(self);
    } else {
        mtx = KartDriver_GetJointByIdx_p6(self, idx);
    }
    out[0] = mtx[0][3];
    out[1] = mtx[1][3];
    out[2] = mtx[2][3];
}

extern float (*KartDriver_GetJointByIdx_p7(KartDriver *self, int idx))[4];
extern void PSMTX44Identity(float m[4][4]);
void KartDriver_GetJointMatrix4x3(KartDriver *self, int idx, float out[4][4]) {
    float(*m)[4] = KartDriver_GetJointByIdx_p7(self, idx);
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

typedef struct HSD_AObj HSD_AObj;
typedef struct HSD_DObj HSD_DObj;
typedef struct HSD_RObj HSD_RObj;
static inline unsigned char HSD_JObjMtxIsDirty_p8(HSD_JObj *jobj) {
    unsigned char result;
    if (jobj == 0) {
        __assert("jobj.h", 0x25D, "jobj");
    }
    result = 0;
    if (!(jobj->flags & 0x00800000) && (jobj->flags & 0x40)) {
        result = 1;
    }
    return result;
}
static inline float (*JointMatrix_p8(HSD_JObj *jobj))[4] {
    return jobj == 0 ? 0 : HSD_JObjGetMtxPtr(jobj);
}

float (*KartDriver_GetJointByIdx_p8(KartDriver *driver, int idx))[4] {
    if (idx == 0) {
        return JointMatrix_p8(driver->wheel[0]);
    }
    if (idx == 1) {
        return JointMatrix_p8(driver->wheel[1]);
    }
    if (idx == 2) {
        return JointMatrix_p8(driver->wheel[2]);
    }
    if (idx == 3) {
        return JointMatrix_p8(driver->wheel[3]);
    }
    if (idx == 4) {
        return JointMatrix_p8((HSD_JObj *)driver->ground[0]);
    }
    if (idx == 5) {
        return JointMatrix_p8((HSD_JObj *)driver->ground[1]);
    }
    if (idx == 6) {
        return JointMatrix_p8((HSD_JObj *)driver->ground[2]);
    }
    if (idx == 7) {
        return JointMatrix_p8((HSD_JObj *)driver->ground[3]);
    }
    if (idx == 8) {
        return JointMatrix_p8(driver->engine);
    }
    if (idx == 9) {
        return JointMatrix_p8(driver->body);
    }
    if (idx == 12) {
        return JointMatrix_p8(driver->handNull);
    }
    if (idx == 13) {
        return JointMatrix_p8(driver->teresa);
    }
    if (idx == 14) {
        return JointMatrix_p8(driver->info);
    }
    if (idx == 15) {
        return JointMatrix_p8(driver->head);
    }
    if (idx == 16 && driver->fireJoint != 0) {
        return JointMatrix_p8(driver->fireJoint);
    }
    if (idx == 10) {
        return JointMatrix_p8(driver->mufflerL);
    }
    if (idx == 11) {
        return JointMatrix_p8(driver->mufflerR);
    }
    return 0;
}

struct HSD_JObj;
struct ItemEffectBus;
struct KartHelper;
void *KartDriver_GetKartRootMtx(KartDriver *self) {
    if (self->model == 0 || self->driver == 0) {
        return 0;
    }
    return self->model->GetJObjLocalMatrix();
}

struct HSD_JObj;
struct ItemEffectBus;
struct KartHelper;
extern void HSD_JObjSetMtxDirtySub(HSD_JObj *jobj);
static inline int HSD_JObjMtxIsDirty_i(HSD_JObj *jobj) {
    unsigned char result;
    if (!jobj) {
        __assert("jobj.h", 0x25d, "jobj");
    }
    result = 0;
    if (!(jobj->flags & 0x00800000) && (jobj->flags & 0x40)) {
        result = 1;
    }
    return result;
}
static inline void HSD_JObjSetTranslateY(HSD_JObj *jobj, float y) {
    if (!jobj) {
        __assert("jobj.h", 0x3c6, "jobj");
    }
    jobj->translate.y = y;
    if (!(jobj->flags & 0x02000000)) {
        if (jobj != 0 && !HSD_JObjMtxIsDirty_i(jobj)) {
            HSD_JObjSetMtxDirtySub(jobj);
        }
    }
}
int KartDriver::SetWheel3TranslateY(float y) {
    HSD_JObj *jobj;
    if (this->model == 0 || this->driver == 0) {
        return 0;
    }
    jobj = this->wheel[3];
    if (jobj != 0) {
        HSD_JObjSetTranslateY(jobj, y);
    }
    return 1;
}

struct HSD_JObj;
struct ItemEffectBus;
struct KartHelper;
int KartDriver::SetWheel2TranslateY(float y) {
    HSD_JObj *jobj;
    if (this->model == 0 || this->driver == 0) {
        return 0;
    }
    jobj = this->wheel[2];
    if (jobj != 0) {
        HSD_JObjSetTranslateY(jobj, y);
    }
    return 1;
}

struct HSD_JObj;
struct ItemEffectBus;
struct KartHelper;
int KartDriver::SetWheel1TranslateY(float y) {
    HSD_JObj *jobj;
    if (this->model == 0 || this->driver == 0) {
        return 0;
    }
    jobj = this->wheel[1];
    if (jobj != 0) {
        HSD_JObjSetTranslateY(jobj, y);
    }
    return 1;
}

struct HSD_JObj;
struct ItemEffectBus;
struct KartHelper;
int KartDriver::SetWheel0TranslateY(float y) {
    HSD_JObj *jobj;
    if (this->model == 0 || this->driver == 0) {
        return 0;
    }
    jobj = this->wheel[0];
    if (jobj != 0) {
        HSD_JObjSetTranslateY(jobj, y);
    }
    return 1;
}

struct HSD_JObj;
struct ItemEffectBus;
struct KartHelper;
static inline void HSD_JObjSetRotationY(HSD_JObj *jobj, float y) {
    if (!jobj) {
        __assert("jobj.h", 0x2b8, "jobj");
    }
    if (jobj->flags & 0x20000) {
        __assert("jobj.h", 0x2b9, KartDriver_InitFull_rodata_802EADBC);
    }
    jobj->rotate.y = y;
    if (!(jobj->flags & 0x02000000)) {
        if (jobj != 0 && !HSD_JObjMtxIsDirty(jobj)) {
            HSD_JObjSetMtxDirtySub(jobj);
        }
    }
}

int KartDriver::SetEulerY_4Joints_LastMirrored(float y) {
    if (this->model == 0 || this->driver == 0) {
        return 0;
    }
    if (this->wheel[0] != 0) {
        HSD_JObjSetRotationY(this->wheel[0], y);
    }
    if (this->wheel[1] != 0) {
        HSD_JObjSetRotationY(this->wheel[1], y);
    }
    if (this->suspensionJoint != 0) {
        HSD_JObjSetRotationY(this->suspensionJoint, y);
    }
    if (this->wingJoint != 0) {
        HSD_JObjSetRotationY(this->wingJoint, -y);
    }
    return 1;
}

struct HSD_JObj;
struct ItemEffectBus;
struct KartHelper;
static inline void HSD_JObjSetScaleUniform(HSD_JObj *jobj, float s) {
    if (!jobj) {
        __assert("jobj.h", 0x316, "jobj");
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
int KartDriver_SetUniformScale_4Wheels(KartDriver *self, float s) {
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

struct HSD_JObj;
struct ItemEffectBus;
struct KartHelper;
int KartDriver::TriggerSlotC3Action(float value) {
    if (this->model == 0 || this->driver == 0) {
        return 0;
    }
    if (this->tireFX != 0) {
        this->tireFX->AddYaw(value);
    }
    return 1;
}

struct HSD_JObj;
struct ItemEffectBus;
struct KartHelper;
int KartDriver::AddTirePitch(float value) {
    if (this->model == 0 || this->driver == 0) {
        return 0;
    }
    if (this->tireFX != 0) {
        this->tireFX->AddPitch(value);
    }
    return 1;
}

struct HSD_JObj;
struct ItemEffectBus;
struct KartHelper;
int KartDriver::AddTireSpin(float value) {
    if (this->model == 0 || this->driver == 0) {
        return 0;
    }
    if (this->tireFX != 0) {
        this->tireFX->AddSpinBoth(value);
    }
    return 1;
}

struct HSD_JObj;
struct ItemEffectBus;
struct KartHelper;
int KartDriver::SetTireYaw(float value) {
    if (this->model == 0 || this->driver == 0) {
        return 0;
    }
    if (this->tireFX != 0) {
        this->tireFX->SetYaw(value);
    }
    return 1;
}

struct HSD_JObj;
struct ItemEffectBus;
struct KartHelper;
static inline void HSD_JObjSetRotationZ(HSD_JObj *jobj, float z) {
    if (!jobj) {
        __assert("jobj.h", 0x2cc, "jobj");
    }
    if (jobj->flags & 0x20000) {
        __assert("jobj.h", 0x2cd, KartDriver_InitFull_rodata_802EADBC);
    }
    jobj->rotate.z = z;
    if (!(jobj->flags & 0x02000000)) {
        if (jobj != 0 && !HSD_JObjMtxIsDirty(jobj)) {
            HSD_JObjSetMtxDirtySub(jobj);
        }
    }
}
int KartDriver::SetTirePitchAndPropeller(float pitch) {
    HSD_JObj *jobj;
    if (this->model == 0 || this->driver == 0) {
        return 0;
    }
    if (this->tireFX != 0) {
        this->tireFX->SetPitch(pitch);
    }
    jobj = this->propellerJoint;
    if (jobj != 0) {
        HSD_JObjSetRotationZ(jobj, this->baseRotZ + pitch);
    }
    return 1;
}

struct HSD_JObj;
struct ItemEffectBus;
struct KartHelper;
int KartDriver_SetRightTireStage(KartDriver *self, int value) {
    if (self->model == 0 || self->driver == 0) {
        return 0;
    }
    if (self->tireFX != 0) {
        self->tireFX->SetRightStage(value);
    }
    return 1;
}

struct HSD_JObj;
struct ItemEffectBus;
struct KartHelper;
int KartDriver_SetLeftTireStage(KartDriver *self, int value) {
    if (self->model == 0 || self->driver == 0) {
        return 0;
    }
    if (self->tireFX != 0) {
        self->tireFX->SetLeftStage(value);
    }
    return 1;
}

struct HSD_JObj;
struct ItemEffectBus;
struct KartHelper;
int KartDriver_SetTiresVisible(KartDriver *self, int value) {
    if (self->model == 0 || self->driver == 0) {
        return 0;
    }
    if (self->tireFX != 0) {
        self->tireFX->SetVisibleAll4Wheels(value);
    }
    return 1;
}

void *KartDriver_GetJObjRootIfReady(KartDriver *self) {
    void *root = self->model;
    if (root == 0 || self->driver == 0) {
        return 0;
    }
    return root;
}

#include "game/types/Vec.h"
#include "game/ItemEffectBusPrivate.h"
struct HSD_JObj;
struct ItemEffectBus;
struct KartHelper;
extern void *GetCourseScene3D(void);
extern void CObj_GetEyePosition(void *scene, Vec *out);
extern void Object_GetJObjPositionVec(void *obj, Vec *out);
extern float PSVECSquareDistance(const Vec *a, const Vec *b);
#include "game/Cull_SphereInFrustum.h"
extern unsigned char IsRaceStarted(void);
extern void Object_RenderJObjTree(void *obj, int flags);
inline unsigned char KartDriver::IsHidden() {
    return (this->itemBus->mask & 0x8000000000ULL) == 0 ? 0 : 1;
}

int KartDriver::Render(int mode) {
    Vec pos;
    Vec camPos;
    float dist;
    if (this->localPlayer == 0 && IsHidden() == 1) {
        return 1;
    }
    if (this->visible == 0) {
        return 0;
    }
    if (this->model == 0 || this->driver == 0) {
        return 0;
    }
    CObj_GetEyePosition(GetCourseScene3D(), &camPos);
    Object_GetJObjPositionVec(this->model, &pos);
    dist = PSVECSquareDistance(&pos, &camPos);
    if (dist >= 2560000.0f) {
        return 1;
    }
    if (!Cull_SphereInFrustum(&pos, 11.0f)) {
        return 1;
    }
    if (!IsRaceStarted()) {
        if (mode == 0 || mode == 1 || mode == 4) {
            Object_RenderJObjTree(this->model, 7);
            if (this->tireFX != 0) {
                this->tireFX->ApplyAndRender();
            }
        }
    } else if (this->lodFar != 0 && dist >= 78400.0f) {
        if (mode == 0 || mode == 1 || mode == 4) {
            Object_BindMatrixSource(this->lodFar, this->matrixSource, 0);
            Object_DriveAnimMatrix(this->lodFar);
            Object_RenderJObjTree(this->lodFar, 7);
        }
    } else if (this->lodMid != 0 && dist >= 40000.0f) {
        if (mode == 0 || mode == 1 || mode == 4) {
            Object_BindMatrixSource(this->lodMid, this->matrixSource, 0);
            Object_DriveAnimMatrix(this->lodMid);
            Object_RenderJObjTree(this->lodMid, 7);
        }
    } else {
        if (mode == 0 || mode == 1 || mode == 4) {
            Object_RenderJObjTree(this->model, 7);
        }
        if (mode == 0 || mode == 2) {
            if (this->tireFX != 0) {
                this->tireFX->ApplyAndRender();
            }
        }
    }
    if (mode == 0 || mode == 1 || mode == 3) {
        Object_RenderJObjTree(this->driver, 7);
        if (this->accessory != 0 && this->showAccessory != 0) {
            Object_RenderJObjTree(this->accessory, 7);
        }
        if (this->ponytailJoint != 0 && this->ponytail != 0) {
            Object_RenderJObjTree(this->ponytail, 7);
        }
        if (this->fAllDisp != 0) {
            ((clFAllDisp *)this->fAllDisp)->Update();
        }
        if (this->mslDisp != 0) {
            ((clMslDisp *)this->mslDisp)->Draw();
        }
    }
    return 1;
}

} /* extern "C" */

extern "C"{
int KartDriver_Render_p26(void *driver, int mode, int context);
}
#define SCOPEDTIMER_DIVISOR 1000000.0f
#include "game/types/ScopedTimer.h"
extern "C" void KartDriver_RenderTimed(void *driver, int mode, int context) {
    ScopedTimer timer(23);
    KartDriver_Render_p26(driver, mode, context);
}

#include "game/types/Vec3f.h"
extern "C"{
void C_MTXTrans(Mtx, float, float, float);
void C_MTXConcat(const Mtx, const Mtx, Mtx);
void PSMTXCopy(const Mtx, Mtx);
HSD_JObj *Archive_GetRootJObj(void *);
void ObjectTree_BlendOrCopy_Timed(void *, HSD_JObj *, HSD_JObj *, float, HSD_JObj *);
void clNormal3D_Exec(void *);
/* _p27/_p28 below: both are defined in this merged unit; called by their own
 * names the compiler would inline them, which the original separate TUs
 * could not. tools/extab_user_renames.json links them to the real symbols. */
void KartDriver_SetEulerY_4Joints_LastMirrored_p27(KartDriver *, float);
void ItemEffectMgr_TickPickLowestTimer(void *);
void Object_StartAnim(void *, float, float, float);
float (*CObj_GetViewMatrix_Cached(void *))[4];
extern unsigned char g_finalLapCoinJumpEnabled;
#include "game/KartJointData.h"
}
/* ScopedTimer: the class of the KartDriver_RenderTimed section (one weak destructor per unit) */
static inline unsigned char MatrixDirty(HSD_JObj *joint) {
    unsigned int flags;
    unsigned char dirty;
    if (!joint) __assert("jobj.h", 0x25D, "jobj");
    flags = joint->flags;
    dirty = 0;
    if (!(flags & 0x00800000) && (flags & 0x40)) dirty = 1;
    return dirty;
}
static inline float (*JointMatrix_p27(HSD_JObj *joint))[4] {
    if (!joint) __assert("jobj.h", 0x47C, "jobj");
    if (joint && MatrixDirty(joint)) HSD_JObjSetupMatrixSub(joint);
    return joint->mtx;
}
static inline void SetJointY(HSD_JObj *joint, float value) {
    if (!joint) __assert("jobj.h", 0x3C6, "jobj");
    joint->translate.y = value;
    if (!(joint->flags & 0x02000000) && joint && !MatrixDirty(joint))
        HSD_JObjSetMtxDirtySub(joint);
}
extern "C" int RenderObj_ItemStateMachine(KartDriver *obj, int arg, float steering, float spin) {
    float neutralFrame;
    if (!obj->model || !obj->driver) return 0;
    if (obj->visible == 0) return 0;
    if (obj->visible > 0) --obj->visible;
    if (obj->noItemsClearPending == 1) {
        obj->noItemsClearPending = 0;
        obj->noItems = 0;
    }
    ItemUseStats *stats = obj->itemStats;
    stats->used = 0;
    stats->equipped = 0;
    C_MTXTrans(obj->matrix, 0.0f, 0.0f, 0.0f);
    C_MTXConcat(obj->matrixSource, obj->matrix, obj->matrix);
    Object_DriveAnimMatrix(obj->model);
    if (obj->steering > steering) {
        if ((obj->steering -= g_kartSteerStep) < steering) obj->steering = steering;
    } else {
        if ((obj->steering += g_kartSteerStep) > steering) obj->steering = steering;
    }
    obj->steering = steering;
    if (obj->smoothSteering > steering) {
        if ((obj->smoothSteering -= g_kartSteerStep) < steering) obj->smoothSteering = steering;
    } else {
        if ((obj->smoothSteering += g_kartSteerStep) > steering) obj->smoothSteering = steering;
    }
    if ((-0.26f) < obj->smoothSteering && obj->smoothSteering < 0.26f) {
        if (obj->turnBlend < 0.0f) {
            if ((obj->turnBlend += 0.045f) > 0.0f) obj->turnBlend = 0.0f;
        } else if (obj->turnBlend > 0.0f) {
            if ((obj->turnBlend -= 0.045f) < 0.0f) obj->turnBlend = 0.0f;
        }
    } else if (obj->smoothSteering < 0.0f) {
        float limit = -1.0f;
        float value = obj->turnBlend - 0.045f;
        obj->turnBlend = value;
        if (value < limit) obj->turnBlend = -1.0f;
    } else {
        float limit = 1.0f;
        float step = 0.045f;
        float value = obj->turnBlend + step;
        obj->turnBlend = value;
        if (value > limit) obj->turnBlend = 1.0f;
    }
    neutralFrame = 30.0f * (2.0f - (1.0f + obj->turnBlend));
    if (!obj->freezeAnim) {
        if (obj->currentState == 42 || obj->currentState == 43) {
            clNormal3D *anim = obj->parts[obj->currentState];
            ScopedTimer timer(24);
            obj->animation->DriveAnimAndSkin(obj->animFrame, 0.0f, anim);
            { ObjectTree_BlendOrCopy_Timed(obj->driver, Archive_GetRootJObj(obj->animation), Archive_GetRootJObj(obj->driver), 0.0f, 0); };
            float end;
            if (obj->currentState == 42)
                end = GetCharacterDataEntry(obj->chara)->endFrame42;
            else
                end = GetCharacterDataEntry(obj->chara)->endFrame43;
            if ((obj->animFrame += obj->dt) >= end) obj->animFrame = 0.0f;
        } else if (obj->currentState == 1) {
            ScopedTimer timer(24);
            obj->animation->DriveAnimAndSkin(neutralFrame, 0.0f, obj->parts[obj->hitDir]);
            if (obj->localPlayer) {
                obj->other->DriveAnimAndSkin((-1.0f), 0.0f, obj->parts[0]);
                { ObjectTree_BlendOrCopy_Timed(obj->driver, Archive_GetRootJObj(obj->other), Archive_GetRootJObj(obj->animation), obj->returnBlend, Archive_GetRootJObj(obj->driver)); };
            } else {
                { ObjectTree_BlendOrCopy_Timed(obj->driver, Archive_GetRootJObj(obj->animation), Archive_GetRootJObj(obj->driver), 0.0f, 0); };
            };
            if ((obj->returnBlend += obj->speed) >= 1.0f) {
                obj->currentState = 0;
                obj->animLoop = 1;
            }
        } else if (obj->currentState != 0) {
            if (obj->currentState != -1 && obj->animFrame < obj->frameEnd) {
                ScopedTimer timer(24);
                obj->animation->DriveAnimAndSkin(obj->animFrame, 0.0f, obj->parts[obj->currentState]);
                obj->animFrame += obj->dt;
                if (obj->stateBlend < 1.0f) {
                    ScopedTimer blendTimer(24);
                    if (obj->localPlayer) {
                        obj->other->DriveAnimAndSkin((-1.0f), 0.0f, obj->parts[obj->previousState]);
                        { ObjectTree_BlendOrCopy_Timed(obj->driver, Archive_GetRootJObj(obj->other), Archive_GetRootJObj(obj->animation), obj->stateBlend, Archive_GetRootJObj(obj->driver)); };
                    } else {
                        { ObjectTree_BlendOrCopy_Timed(obj->driver, Archive_GetRootJObj(obj->animation), Archive_GetRootJObj(obj->driver), 0.0f, 0); };
                    };
                    obj->stateBlend += obj->blendStep;
                } else {
                    ScopedTimer copyTimer(24);
                    clNormal3D_Exec(obj->parts[obj->currentState]);
                    obj->other->DriveAnimAndSkin(obj->animFrame, 0.0f, obj->parts[obj->currentState]);
                    { ObjectTree_BlendOrCopy_Timed(obj->driver, Archive_GetRootJObj(obj->other), Archive_GetRootJObj(obj->driver), 0.0f, 0); };
                }
            } else {
                ScopedTimer timer(24);
                obj->animation->DriveAnimAndSkin(neutralFrame, 0.0f, obj->parts[obj->turnBank + obj->hitDir]);
                if (obj->localPlayer) {
                    obj->other->DriveAnimAndSkin((-1.0f), 0.0f, obj->parts[obj->currentState]);
                    { ObjectTree_BlendOrCopy_Timed(obj->driver, Archive_GetRootJObj(obj->other), Archive_GetRootJObj(obj->animation), obj->returnBlend, Archive_GetRootJObj(obj->driver)); };
                } else {
                    { ObjectTree_BlendOrCopy_Timed(obj->driver, Archive_GetRootJObj(obj->animation), Archive_GetRootJObj(obj->driver), 0.0f, 0); };
                };
                obj->returnBlend += obj->speed;
                if (obj->returnBlend >= 1.0f) {
                    obj->currentState = 0;
                    obj->animLoop = 1;
                }
            }
        } else {
            if (-0.26f < obj->turnBlend && obj->turnBlend < 0.26f && -0.26f < steering && steering < 0.26f) {
                obj->turnBank = 5;
                if ((obj->animFrame += obj->animStep) > 60.0f) obj->animFrame = 0.0f;
                ScopedTimer timer(24);
                obj->animation->DriveAnimAndSkin(obj->animFrame, 0.0f, obj->parts[5 + obj->hitDir]);
                if (obj->turnTransition < 1.0f) {
                    ScopedTimer blendTimer(24);
                    if (obj->localPlayer) {
                        obj->other->DriveAnimAndSkin((-1.0f), 0.0f, obj->parts[obj->hitDir]);
                        { ObjectTree_BlendOrCopy_Timed(obj->driver, Archive_GetRootJObj(obj->other), Archive_GetRootJObj(obj->animation), obj->turnTransition, Archive_GetRootJObj(obj->driver)); };
                    } else {
                        { ObjectTree_BlendOrCopy_Timed(obj->driver, Archive_GetRootJObj(obj->animation), Archive_GetRootJObj(obj->driver), 0.0f, 0); };
                    };
                    float limit = 1.0f;
                    float step = 0.1f;
                    float value = obj->turnTransition + step;
                    obj->turnTransition = value;
                    if (value >= limit) obj->turnTransition = 1.0f;
                } else {
                    ScopedTimer copyTimer(24);
                    { ObjectTree_BlendOrCopy_Timed(obj->driver, Archive_GetRootJObj(obj->animation), Archive_GetRootJObj(obj->driver), 0.0f, 0); };
                }
            } else if (0.9f < obj->turnBlend) {
                obj->turnBank = 10;
                if ((obj->animFrame += obj->animStep) > 60.0f) obj->animFrame = 0.0f;
                ScopedTimer timer(24);
                obj->animation->DriveAnimAndSkin(obj->animFrame, 0.0f, obj->parts[10 + obj->hitDir]);
                if (obj->turnTransition < 1.0f) {
                    ScopedTimer blendTimer(24);
                    if (obj->localPlayer) {
                        obj->other->DriveAnimAndSkin((-1.0f), 0.0f, obj->parts[obj->hitDir]);
                        { ObjectTree_BlendOrCopy_Timed(obj->driver, Archive_GetRootJObj(obj->other), Archive_GetRootJObj(obj->animation), obj->turnTransition, Archive_GetRootJObj(obj->driver)); };
                    } else {
                        { ObjectTree_BlendOrCopy_Timed(obj->driver, Archive_GetRootJObj(obj->animation), Archive_GetRootJObj(obj->driver), 0.0f, 0); };
                    };
                    float limit = 1.0f;
                    float step = 0.1f;
                    float value = obj->turnTransition + step;
                    obj->turnTransition = value;
                    if (value >= limit) obj->turnTransition = 1.0f;
                } else {
                    ScopedTimer copyTimer(24);
                    { ObjectTree_BlendOrCopy_Timed(obj->driver, Archive_GetRootJObj(obj->animation), Archive_GetRootJObj(obj->driver), 0.0f, 0); };
                }
            } else if (obj->turnBlend < (-0.9f)) {
                obj->turnBank = 15;
                if ((obj->animFrame += obj->animStep) > 60.0f) obj->animFrame = 0.0f;
                ScopedTimer timer(24);
                obj->animation->DriveAnimAndSkin(obj->animFrame, 0.0f, obj->parts[15 + obj->hitDir]);
                if (obj->turnTransition < 1.0f) {
                    ScopedTimer blendTimer(24);
                    if (obj->localPlayer) {
                        obj->other->DriveAnimAndSkin((-1.0f), 0.0f, obj->parts[obj->hitDir]);
                        { ObjectTree_BlendOrCopy_Timed(obj->driver, Archive_GetRootJObj(obj->other), Archive_GetRootJObj(obj->animation), obj->turnTransition, Archive_GetRootJObj(obj->driver)); };
                    } else {
                        { ObjectTree_BlendOrCopy_Timed(obj->driver, Archive_GetRootJObj(obj->animation), Archive_GetRootJObj(obj->driver), 0.0f, 0); };
                    };
                    float limit = 1.0f;
                    float step = 0.1f;
                    float value = obj->turnTransition + step;
                    obj->turnTransition = value;
                    if (value >= limit) obj->turnTransition = 1.0f;
                } else {
                    ScopedTimer copyTimer(24);
                    { ObjectTree_BlendOrCopy_Timed(obj->driver, Archive_GetRootJObj(obj->animation), Archive_GetRootJObj(obj->driver), 0.0f, 0); };
                }
            } else {
                ScopedTimer timer(24);
                obj->animation->DriveAnimAndSkin(neutralFrame, 0.0f, obj->parts[obj->hitDir]);
                if (obj->turnTransition > 0.0f) {
                    ScopedTimer blendTimer(24);
                    if (obj->localPlayer) {
                        obj->other->DriveAnimAndSkin((-1.0f), 0.0f, obj->parts[obj->turnBank + obj->hitDir]);
                        { ObjectTree_BlendOrCopy_Timed(obj->driver, Archive_GetRootJObj(obj->other), Archive_GetRootJObj(obj->animation), 1.0f - obj->turnTransition, Archive_GetRootJObj(obj->driver)); };
                    } else {
                        { ObjectTree_BlendOrCopy_Timed(obj->driver, Archive_GetRootJObj(obj->animation), Archive_GetRootJObj(obj->driver), 0.0f, 0); };
                    };
                    float limit = 0.0f;
                    float step = 0.1f;
                    float value = obj->turnTransition - step;
                    obj->turnTransition = value;
                    if (value <= limit) {
                        obj->turnTransition = 0.0f;
                        obj->turnBank = 0;
                    }
                } else {
                    ScopedTimer copyTimer(24);
                    { ObjectTree_BlendOrCopy_Timed(obj->driver, Archive_GetRootJObj(obj->animation), Archive_GetRootJObj(obj->driver), 0.0f, 0); };
                }
            }
        }
    }
    if (obj->positionJoint) {
        const float(*matrix)[4];
        if (!obj->positionJoint)
            matrix = 0;
        else
            matrix = JointMatrix_p27(obj->positionJoint);
        obj->driver->SetAnimBinding((float(*)[4])matrix, 0);
    }
    Object_DriveAnimMatrix(obj->driver);
    if (obj->lastFace != obj->face) {
        if (obj->face == 2) {
            if (obj->handGoo) JObj_Hide(obj->driver, obj->handGoo, 16);
            if (obj->handPa) JObj_Hide(obj->driver, obj->handPa, 16);
            if (obj->handFinJoint) JObj_Show(obj->driver, obj->handFinJoint, 16);
        } else if (obj->face == 1) {
            if (obj->handGoo) JObj_Hide(obj->driver, obj->handGoo, 16);
            if (obj->handPa) JObj_Show(obj->driver, obj->handPa, 16);
            if (obj->handFinJoint) JObj_Hide(obj->driver, obj->handFinJoint, 16);
        } else {
            if (obj->handGoo) JObj_Show(obj->driver, obj->handGoo, 16);
            if (obj->handPa) JObj_Hide(obj->driver, obj->handPa, 16);
            if (obj->handFinJoint) JObj_Hide(obj->driver, obj->handFinJoint, 16);
        }
        obj->lastFace = obj->face;
    }
    if (obj->currentState != 42 && obj->currentState != 43 && obj->hitDir == 0) obj->face = 0;
    obj->swayPhase += 98.67f;
    float swayY = obj->sway * LUT_Sin12Bit(obj->swayPhase);
    swayY = 0.2f * swayY;
    steering = swayY + obj->engineRestY;
    SetJointY(obj->engine, steering);
    swayY = obj->sway * LUT_Sin12Bit(obj->swayPhase);
    swayY = 0.08f * swayY;
    steering = swayY + obj->bodyRestY;
    SetJointY(obj->body, steering);
    if (obj->model && obj->driver && obj->tireFX) obj->tireFX->AddSpinBoth(spin);
    KartDriver_SetEulerY_4Joints_LastMirrored_p27(obj, 0.6f * obj->steering);
    signed char itemType = ItemClass_LookupBounded(obj->currentItemId)->equipEffect;
    if (obj->currentItemId == ITEM_BANANA_HOU_2)
        itemType = 6;
    else if (obj->currentItemId == ITEM_DOKU_BANANA_HOU_2)
        itemType = 6;
    else if (obj->currentItemId == ITEM_KINOKO_HOU_2)
        itemType = 6;
    if (obj->effectState) ItemEffectMgr_TickPickLowestTimer(obj->effectState);
    if (obj->currentItemId >= 0 && itemType == 6 && obj->effectState) {
        if (!ItemEffectMgr_GetPickedSlot(obj->effectState)) {
            obj->homingMarker->SetTarget(0);
            obj->homingMarker->Start();
        } else if (((int *)ItemEffectMgr_GetPickedSlot(obj->effectState))[3] <= 1) {
            int id = ((int *)ItemEffectMgr_GetPickedSlot(obj->effectState))[0];
            if ((unsigned int)id == 0xFFFFFFFFU) {
                obj->homingMarker->SetTarget(0);
                obj->homingMarker->Stop();
            } else {
                obj->homingMarker->SetTarget((void *)id);
                obj->homingMarker->Start();
            }
        }
    }
    if (obj->throwBack == 1)
        RenderObj_CleanupItem((KartDriver *)obj, (void *)6);
    else if (obj->currentItemId == ITEM_KLAXON)
        ItemHandler_Star((KartDriver *)obj, (void *)arg);
    else if (obj->currentState == 0x2D && obj->currentItemId == ITEM_BIYOYON_PUNCH)
        ItemHandler_Shell((KartDriver *)obj);
    else if (obj->currentState == 0x2E && obj->currentItemId == ITEM_NINNIKU)
        RenderObj_CleanupItem((KartDriver *)obj, (void *)5);
    else if (obj->currentState == 0x2F && obj->currentItemId == ITEM_ONARA)
        RenderObj_CleanupItem((KartDriver *)obj, (void *)5);
    else if (obj->currentState == 0x2D && obj->currentItemId == ITEM_PRINCESS_DRINK)
        RenderObj_CleanupItem((KartDriver *)obj, (void *)5);
    else if (obj->currentState == 0x2D && obj->currentItemId == ITEM_NIKU)
        RenderObj_CleanupItem((KartDriver *)obj, (void *)5);
    else if (obj->currentState == 0x2F && obj->currentItemId == ITEM_HONOO_NO_MOTO)
        KartItem_TickTrailingFx((KartDriver *)obj);
    else if (obj->currentState == 0x2D && obj->currentItemId == ITEM_TARU)
        RenderObj_CleanupItem((KartDriver *)obj, (void *)5);
    else if (obj->currentState == 0x2F && obj->currentItemId == ITEM_OISII_BANANA)
        RenderObj_CleanupItem((KartDriver *)obj, (void *)5);
    else if (obj->currentState == 0x30 && obj->currentItemId == ITEM_CONGA)
        KartItem_TickStunStateMachine((KartDriver *)obj);
    else if (obj->currentState == 0x2D && obj->currentItemId == ITEM_MONSTER_ESA)
        RenderObj_CleanupItem((KartDriver *)obj, (void *)5);
    else if (obj->currentState == 0x2D && obj->currentItemId == ITEM_BERO)
        KartItem_TickEffectStage_a((KartDriver *)obj);
    else if (obj->currentState == 0x17)
        RenderObj_CleanupItem((KartDriver *)obj, (void *)5);
    else if (obj->currentState == 0x1C)
        RenderObj_CleanupItem((KartDriver *)obj, (void *)6);
    else if (obj->currentState == 0x26)
        RenderObj_CleanupItem((KartDriver *)obj, (void *)3);
    else if (obj->currentState == 0x1D)
        RenderObj_CleanupItem((KartDriver *)obj, (void *)5);
    else if (obj->currentState == 0x28)
        KartItem_TickEffectStage_b((KartDriver *)obj);
    for (int i = 0; i < 10; ++i) {
        if (obj->seSlots[i]->IsActive() == 1) obj->seSlots[i]->FrameUpdate();
    }
    if (obj->shadow) {
        if (!(obj->itemBus->mask & 0x8000000000ULL) &&
            (!obj->localPlayer || !g_finalLapCoinJumpEnabled)) {
            Object_BindMatrixSource(obj->shadow, obj->matrixSource, 0);
        } else {
            Mtx matrix;
            PSMTXCopy(obj->matrixSource, matrix);
            matrix[1][3] += 100000.0f;
            obj->shadow->SetAnimBinding(matrix, 0);
        }
        Object_DriveAnimMatrix(obj->shadow);
    }
    if (obj->barJoint) {
        obj->bouncePhase += 10.0f;
        double bounce = __fabs(4.5f * LUT_Sin12Bit(obj->bouncePhase));
        steering = (float)bounce;
        HSD_JObj *joint = obj->barJoint;
        if (!joint) __assert("jobj.h", 0x2A4, "jobj");
        if (joint->flags & 0x20000) __assert("jobj.h", 0x2A5, KartDriver_InitFull_rodata_802EADBC);
        joint->rotate.x = (float)(0.017453292519943295 * steering);
        if (!(joint->flags & 0x02000000) && joint && !MatrixDirty(joint)) HSD_JObjSetMtxDirtySub(joint);
    }
    if (obj->propellerJoint) obj->baseRotZ += 0.1f;
    if (obj->ponytailJoint && obj->ponytail) {
        if ((int)obj->ponytail->GetAnimFrame() % 30 == 0) {
            int frame = 0;
            float speed = Vec3_Magnitude((Vec3 *)&obj->velocity);
            if (speed > 0.6f)
                frame = 90;
            else if (speed > 0.4f)
                frame = 60;
            else if (speed > 0.2f)
                frame = 30;
            Object_StartAnim(obj->ponytail, (float)frame, 1.0f, (float)(frame + 30));
        }
        obj->ponytail->SetAnimBinding(JointMatrix_p27(obj->ponytailJoint), 0);
        clNormal3D_Exec(obj->ponytail);
        Object_DriveAnimMatrix(obj->ponytail);
    }
    AnimState_UpdateEquipped((KartDriver *)obj);
    if (obj->wallHitTimer != 0) --obj->wallHitTimer;
    if (obj->fAllDisp) ((clFAllDisp *)obj->fAllDisp)->Draw();
    if (obj->mslDisp) {
        if (obj->mslDisp->active == 1) {
            float(*matrix)[4];
            if (!obj->model || !obj->driver)
                matrix = 0;
            else
                matrix = obj->model->GetJObjLocalMatrix();
            Vec3f forward;
            forward.x = matrix[0][0];
            forward.y = 0.0f;
            forward.z = matrix[2][0];
            float(*view)[4] = CObj_GetViewMatrix_Cached(GetCourseScene3D());
            Vec3_Normalize(&forward, &forward);
            Vec3f camera;
            camera.x = view[0][2];
            camera.y = 0.0f;
            camera.z = -view[2][2];
            Vec3_Normalize(&camera, &camera);
            float dot = Vec3_Dot((Vec3 *)&camera, (Vec3 *)&forward);
            if (dot > 0.25f) dot = 0.25f;
            if (dot < (-0.25f)) dot = (-0.25f);
            clMslDisp *overlay = (clMslDisp *)obj->mslDisp;
            overlay->x = (float)((int)(560.0f * dot) + 310);
            overlay->y = (float)((int)(120.0f * (float)__fabs(dot)) + 180);
        }
        ((clMslDisp *)obj->mslDisp)->Update();
    }
    if (obj->rubDispId != -1) ((clRubDisp *)obj->rubDisp)->Update();
    if (obj->rubStar) ((clRubStar *)obj->rubStar)->Update();
    return 1;
}


extern "C"{
int RenderObj_ItemStateMachine_p28(void *obj, int arg, float a, float b);
}
/* ScopedTimer: the class of the KartDriver_RenderTimed section (one weak destructor per unit) */
extern "C" int RenderObj_ItemStateMachine_Timed(void *obj, int arg, float a, float b) {
    ScopedTimer timer(22);
    return RenderObj_ItemStateMachine_p28(obj, arg, a, b);
}


#include "game/types/KartDriver.h"
#include "game/types/KartModelFiles.h"
#include "game/types/CharacterEntry.h"
#include "game/types/JointMatrix.h"
extern "C" {
extern int g_cupId,g_roundIndex; 
extern const char *g_jointNameInfo,*g_jointNameHandNull,*g_jointNameHandGoo,*g_jointNameHandPa,*g_jointNameHead;
int HeapStats_DumpForTag(const char *,int);
KartModelFiles *GetKartModelNameEntry(int,int);
void *GetRaceContextPtr(void);
int RaceContextSlot_AllocDriver(void *,int,int,void*,KartDriver*,int);
int RaceSlot_SetDriverPtr(int,KartDriver*);
HSD_JObj *ResolveJointByName(clNormal3D*,const char*);
JointMatrix *KartDriver_GetJointByIdx(KartDriver*,int);
#include "game/shadow.h"
#include "game/types/clShadow.h"
int clNormal3D_SetAnimLoop(clNormal3D*,float,clNormal3D*,float,float,float);
}
extern "C"{
extern int g_kartStartSlot; extern void *g_raceCamera;
extern const char *chara_mario_head_null_joint[];
extern const char *mario_cart_ground_fl_joint[];
extern const char *mario_cart_ground_fr_joint[];
extern const char *mario_cart_ground_rl_joint[];
extern const char *mario_cart_ground_rr_joint[];
extern const char *mario_cart_info_null_joint[];
extern const char *mario_cart_muffler_l_joint[];
extern const char *mario_cart_muffler_r_joint[];
extern const char *mario_cart_position_joint[];
extern const char *mario_cart_teresa_null_joint[];

}
extern "C" int KartDriver_Init(KartDriver *self, int id, int characterId, float (*matrix)[4], int slot, int unused, int mode) {
    int heap = HeapStats_DumpForTag("driver", 0);
    KartModelFiles *model = GetKartModelNameEntry(characterId, mode);
    CharacterEntry *character = GetCharacterDataEntry(characterId);
    self->slot = id;
    self->chara = characterId;
    self->model = new clNormal3D((const char *)model->full, 0);
    self->driver = new clNormal3D((const char *)character->file, 0);
    self->animation = new clNormal3D((const char *)character->anim, 0);
    self->other = new clNormal3D((const char *)character->other, 0);
    self->rank = slot;
    self->raceSlot = slot;
    if (!self->model || !self->driver || !self->animation || !self->other) return 0;
    RaceSlot_SetDriverPtr(self->raceSlot, self);
    if ((int)(unsigned long)self->raceSlot == g_kartStartSlot)
        self->localPlayer = 1;
    else
        self->localPlayer = 0;
    self->matrixSource = matrix;
    self->contextSlot = RaceContextSlot_AllocDriver(GetRaceContextPtr(), id, characterId, matrix, self, slot);
    Object_BindMatrixSource(self->model, matrix, 0);
    Object_BindMatrixSource(self->driver, matrix, 0);
    self->driver->DriveAnimAndSkin(0.0f, 1.0f, 0);
    for (int i = 0; i < 49; ++i) {
        if (i == 0)
            self->parts[i] = new clNormal3D((const char *)character->motion[i], 0);
        else
            self->parts[i] = 0;
    }
    self->freezeAnim = 1;
    self->animation->DriveAnimAndSkin(30.0f, 0.0f, self->parts[0]);
    ObjectTree_BlendOrCopy_Timed(self->driver, Archive_GetRootJObj(self->animation), Archive_GetRootJObj(self->driver), 0.0f, 0);
    HeapStats_DumpForTag("model", heap);
    self->wheel[0] = (struct HSD_JObj *)ResolveJointByName(self->model, mario_cart_tire_fl_joint[characterId]);
    self->wheel[1] = (struct HSD_JObj *)ResolveJointByName(self->model, mario_cart_tire_fr_joint[characterId]);
    self->wheel[2] = (struct HSD_JObj *)ResolveJointByName(self->model, mario_cart_tire_rl_joint[characterId]);
    self->wheel[3] = (struct HSD_JObj *)ResolveJointByName(self->model, mario_cart_tire_rr_joint[characterId]);
    self->ground[0] = ResolveJointByName(self->model, mario_cart_ground_fl_joint[characterId]);
    self->ground[1] = ResolveJointByName(self->model, mario_cart_ground_fr_joint[characterId]);
    self->ground[2] = ResolveJointByName(self->model, mario_cart_ground_rl_joint[characterId]);
    self->ground[3] = ResolveJointByName(self->model, mario_cart_ground_rr_joint[characterId]);
    self->engine = ResolveJointByName(self->model, mario_cart_engine_joint[characterId]);
    self->body = ResolveJointByName(self->model, mario_cart_body_joint[characterId]);
    self->mufflerL = ResolveJointByName(self->model, mario_cart_muffler_l_joint[characterId]);
    self->mufflerR = ResolveJointByName(self->model, mario_cart_muffler_r_joint[characterId]);
    self->teresa = ResolveJointByName(self->model, mario_cart_teresa_null_joint[characterId]);
    self->info = ResolveJointByName(self->driver, mario_cart_info_null_joint[characterId]);
    self->head = ResolveJointByName(self->driver, chara_mario_head_null_joint[characterId]);
    self->handNull = ResolveJointByName(self->driver, chara_mario_r_hand_null_joint[characterId]);
    self->handFinJoint = 0;
    self->fireJoint = 0;
    self->positionJoint = 0;
    self->suspensionJoint = 0;
    self->propellerJoint = 0;
    self->baseRotZ = 0.0f;
    self->wingJoint = 0;
    self->barJoint = 0;
    self->bouncePhase = 0.0f;
    if (self->chara == 12) {
        self->handGoo = 0;
        self->handPa = 0;
        self->headHappyJoint = ResolveJointByName(self->driver, sMametchiHappyHeadJoint);
        self->headNormalJoint = ResolveJointByName(self->driver, sMametchiNormalHeadJoint);
        self->headSadJoint = ResolveJointByName(self->driver, sMametchiSadHeadJoint);
    } else {
        self->handGoo = ResolveJointByName(self->driver, chara_mario_hand_goo_joint[characterId]);
        self->handPa = ResolveJointByName(self->driver, chara_mario_hand_pa_joint[characterId]);
        self->headHappyJoint = 0;
        self->headNormalJoint = 0;
        self->headSadJoint = 0;
    }
    self->itemBus = (struct ItemEffectBus *)new EffectBus(self);
    if (mode == 2 || mode == 3)
        self->positionJoint = ResolveJointByName(self->model, mario_cart_position_joint[characterId]);
    else
        self->positionJoint = 0;
    if (self->chara == 11) {
        if (mode == 2 || mode == 3)
            self->suspensionJoint = (struct HSD_JObj *)ResolveJointByName(self->model, sWaluigiSuspensionJoint);
        else
            self->suspensionJoint = 0;
    } else
        self->suspensionJoint = 0;
    if (self->chara == 10) {
        if (mode == 2 || mode == 3) {
            self->propellerJoint = (struct HSD_JObj *)ResolveJointByName(self->model, sMonsterKartPropellerJoint);
            self->wingJoint = (struct HSD_JObj *)ResolveJointByName(self->model, sMonsterKartWingJoint);
        } else {
            self->wingJoint = 0;
            self->propellerJoint = 0;
        }
    } else {
        self->wingJoint = 0;
        self->propellerJoint = 0;
    }
    self->baseRotZ = 0.0f;
    if (self->chara == 12) {
        if (mode == 2 || mode == 3)
            self->barJoint = ResolveJointByName(self->model, sMametchiKartBarJoint);
        else
            self->barJoint = 0;
    } else
        self->barJoint = 0;
    self->bouncePhase = 0.0f;
    if (self->chara == 3) {
        self->ponytailJoint = ResolveJointByName(self->driver, sPeachPonytailJoint);
        self->ponytail = new clNormal3D((const char *)"peach_pony.dat", 0);
        clNormal3D_SetAnimLoop(self->ponytail, 0.0f, 0, 1.0f, 0.0f, 30.0f);
    } else {
        self->ponytailJoint = 0;
        self->ponytail = 0;
    }
    if (self->headHappyJoint) JObj_Hide(self->driver, self->headHappyJoint, 0x10);
    if (self->headNormalJoint) JObj_Show(self->driver, self->headNormalJoint, 0x10);
    if (self->headSadJoint) JObj_Hide(self->driver, self->headSadJoint, 0x10);
    self->engineRestY = KartDriver_GetJointByIdx(self, 8)->value;
    self->bodyRestY = KartDriver_GetJointByIdx(self, 9)->value;
    self->sway = 1.0f;
    self->swayPhase = 0.0f;
    if (g_raceCamera) {
        self->shadow = new clNormal3D((const char *)(*(const char *(*)[]) & mario_shadow_dat)[characterId], 0);
        void *camera = g_raceCamera;
        ((clShadow *)camera)->AddObject(Archive_GetRootJObj(self->shadow));
    } else
        self->shadow = 0;
    self->accessory = 0;
    self->fAllDisp = 0;
    self->mslDisp = 0;
    self->tireFX = new KartTireFX(characterId, mode, self->wheel[0], self->wheel[1], self->wheel[2], self->wheel[3]);
    if (self->tireFX) self->tireFX->SetVisibleAll4Wheels(0);
    self->effectState = 0;
    self->itemStats = new ItemUseStats(self);
    self->rubDisp = 0;
    self->rubStar = 0;
    self->rubDispId = -1;
    return 1;
}

#define shadowNear ((const char **)mario_shadow_dat)
#define shadowFar ((const char **)mario_sp_shadow_dat)
#define overrideTbl ((const char *(*)[4])mario_b_handle_dat)
#define specialEntries ((CharacterEntry *)s_specialCharacterEntries)
static inline clNormal3D *LoadNormal(const char **resource) { return new clNormal3D((const char *)*resource,0); }
static inline void BlendRoots(KartDriver *self, HSD_JObj *to) {
    ObjectTree_BlendOrCopy_Timed(self->driver, Archive_GetRootJObj(self->animation), to, 0.0f, 0);
}
int KartDriver::InitFull(int id,int characterId,float (*matrix)[4],int slot,int a22C,int mode) {
    VoiceSystem_BindKartDriver(slot,id,characterId,this);
    int special=-1;
    if (g_cupId==CUP_RB_CHALLENGE && id==6) { characterId=CHARA_MARIO; special=(g_roundIndex>=4) ? 1 : 0; }
    int heap=HeapStats_DumpForTag("driver",0);
    KartModelFiles *model; CharacterEntry *character;
    if (special>=0) {
        model=GetKartModelNameEntry(characterId,1);
        character=&specialEntries[special];
    } else {
        model=GetKartModelNameEntry(characterId,mode);
        character=GetCharacterDataEntry(characterId);
    }
    this->slot=id; this->chara=characterId;
    this->model=new clNormal3D((const char *)model->full,0);
    this->driver=new clNormal3D((const char *)character->file,0);
    this->animation=new clNormal3D((const char *)character->anim,0);
    this->other=new clNormal3D((const char *)character->other,0);
    this->homingMarker=new HomingMarker(this);
    this->a22C=a22C; this->rank=slot; this->raceSlot=slot; this->lapSegment=0;
    if (!this->model || !this->driver || !this->animation || !this->other) return 0;
    if (mode==2 || mode==3) { this->lodMid=0; this->lodFar=0; }
    else { this->lodMid=new clNormal3D((const char *)model->mid,0); this->lodFar=new clNormal3D((const char *)model->low,0); }
    RaceSlot_SetDriverPtr(this->raceSlot,this);
    if ((int)(unsigned long)this->raceSlot==g_kartStartSlot) this->localPlayer=1; else this->localPlayer=0;
    this->matrixSource=matrix;
    this->contextSlot=RaceContextSlot_AllocDriver(GetRaceContextPtr(),id,characterId,matrix,this,slot);
    Object_BindMatrixSource(this->model,matrix,0);
    Object_BindMatrixSource(this->driver,matrix,0);
    this->driver->DriveAnimAndSkin(0.0f, 1.0f, 0);
    for (int i=0;i<49;++i) {
        if (g_cupId!=CUP_WC_CHALLENGE) {
            if (character->motion[i]) this->parts[i]=new clNormal3D((const char *)character->motion[i],0);
            else this->parts[i]=0;
        } else {
            if (i==0) this->parts[i]=new clNormal3D((const char *)overrideTbl[characterId][0],0);
            else if (i==5) this->parts[i]=new clNormal3D((const char *)overrideTbl[characterId][1],0);
            else if (i==10) this->parts[i]=new clNormal3D((const char *)overrideTbl[characterId][2],0);
            else if (i==15) this->parts[i]=new clNormal3D((const char *)overrideTbl[characterId][3],0);
            else if (character->motion[i]) this->parts[i]=new clNormal3D((const char *)character->motion[i],0);
            else this->parts[i]=0;
        }
    }
    this->animation->DriveAnimAndSkin(30.0f, 0.0f, this->parts[0]);
    BlendRoots(this,Archive_GetRootJObj(this->driver));
    HeapStats_DumpForTag("model",heap);
    this->wheel[0]=(struct HSD_JObj *)ResolveJointByName(this->model,mario_cart_tire_fl_joint[characterId]);
    this->wheel[1]=(struct HSD_JObj *)ResolveJointByName(this->model,mario_cart_tire_fr_joint[characterId]);
    this->wheel[2]=(struct HSD_JObj *)ResolveJointByName(this->model,mario_cart_tire_rl_joint[characterId]);
    this->wheel[3]=(struct HSD_JObj *)ResolveJointByName(this->model,mario_cart_tire_rr_joint[characterId]);
    this->ground[0]=ResolveJointByName(this->model,mario_cart_ground_fl_joint[characterId]);
    this->ground[1]=ResolveJointByName(this->model,mario_cart_ground_fr_joint[characterId]);
    this->ground[2]=ResolveJointByName(this->model,mario_cart_ground_rl_joint[characterId]);
    this->ground[3]=ResolveJointByName(this->model,mario_cart_ground_rr_joint[characterId]);
    this->engine=ResolveJointByName(this->model,mario_cart_engine_joint[characterId]);
    this->body=ResolveJointByName(this->model,mario_cart_body_joint[characterId]);
    this->mufflerL=ResolveJointByName(this->model,mario_cart_muffler_l_joint[characterId]);
    this->mufflerR=ResolveJointByName(this->model,mario_cart_muffler_r_joint[characterId]);
    this->teresa=ResolveJointByName(this->model,mario_cart_teresa_null_joint[characterId]);
    if (special>=0) {
        this->info=ResolveJointByName(this->driver,g_jointNameInfo);
        this->head=ResolveJointByName(this->driver,g_jointNameHead);
        this->handNull=ResolveJointByName(this->driver,g_jointNameHandNull);
        this->handFinJoint=0;
        this->handGoo=ResolveJointByName(this->driver,g_jointNameHandGoo);
        this->handPa=ResolveJointByName(this->driver,g_jointNameHandPa);
        this->fireJoint=0; this->headHappyJoint=0; this->headNormalJoint=0; this->headSadJoint=0;
    } else {
        this->info=ResolveJointByName(this->driver,mario_cart_info_null_joint[characterId]);
        this->head=ResolveJointByName(this->driver,chara_mario_head_null_joint[characterId]);
        this->handNull=ResolveJointByName(this->driver,chara_mario_r_hand_null_joint[characterId]);
        this->handFinJoint=ResolveJointByName(this->driver,chara_mario_hand_fin_joint[characterId]);
        if (this->chara==4) this->fireJoint=ResolveJointByName(this->driver,"chara_koopa_fire_null_joint");
        else this->fireJoint=0;
        if (this->chara==12) {
            this->handGoo=0; this->handPa=0;
            this->headHappyJoint=ResolveJointByName(this->driver,sMametchiHappyHeadJoint);
            this->headNormalJoint=ResolveJointByName(this->driver,sMametchiNormalHeadJoint);
            this->headSadJoint=ResolveJointByName(this->driver,sMametchiSadHeadJoint);
        } else {
            this->handGoo=ResolveJointByName(this->driver,chara_mario_hand_goo_joint[characterId]);
            this->handPa=ResolveJointByName(this->driver,chara_mario_hand_pa_joint[characterId]);
            this->headHappyJoint=0; this->headNormalJoint=0; this->headSadJoint=0;
        }
    }
    this->itemBus=(struct ItemEffectBus *)new EffectBus(this);
    if (mode==2 || mode==3) this->positionJoint=ResolveJointByName(this->model,mario_cart_position_joint[characterId]);
    else this->positionJoint=0;
    if (this->chara==11) {
        if (mode==2 || mode==3) this->suspensionJoint=(struct HSD_JObj *)ResolveJointByName(this->model,sWaluigiSuspensionJoint);
        else this->suspensionJoint=0;
    } else this->suspensionJoint=0;
    if (this->chara==10) {
        if (mode==2 || mode==3) {
            this->propellerJoint=(struct HSD_JObj *)ResolveJointByName(this->model,sMonsterKartPropellerJoint);
            this->wingJoint=(struct HSD_JObj *)ResolveJointByName(this->model,sMonsterKartWingJoint);
        } else { this->wingJoint=0; this->propellerJoint=0; }
    } else { this->wingJoint=0; this->propellerJoint=0; }
    this->baseRotZ=0.0f;
    if (this->chara==12) {
        if (mode==2 || mode==3) this->barJoint=ResolveJointByName(this->model,sMametchiKartBarJoint);
        else this->barJoint=0;
    } else this->barJoint=0;
    this->bouncePhase=0.0f;
    if (this->chara==3) {
        this->ponytailJoint=ResolveJointByName(this->driver,sPeachPonytailJoint);
        this->ponytail=new clNormal3D((const char *)"peach_pony.dat",0);
        clNormal3D_SetAnimLoop(this->ponytail,0.0f,0,1.0f,0.0f,30.0f);
    } else { this->ponytailJoint=0; this->ponytail=0; }
    if (this->headHappyJoint) JObj_Hide(this->driver,this->headHappyJoint,0x10);
    if (this->headNormalJoint) JObj_Show(this->driver,this->headNormalJoint,0x10);
    if (this->headSadJoint) JObj_Hide(this->driver,this->headSadJoint,0x10);
    this->engineRestY=KartDriver_GetJointByIdx(this,8)->value;
    this->bodyRestY=KartDriver_GetJointByIdx(this,9)->value;
    this->sway=1.0f; this->swayPhase=0.0f;
    if (g_raceCamera) {
        if (mode==2 || mode==3) this->shadow=new clNormal3D((const char *)shadowFar[characterId],0);
        else this->shadow=new clNormal3D((const char *)shadowNear[characterId],0);
        void *camera=g_raceCamera;
        ((clShadow *)camera)->AddObject(Archive_GetRootJObj(this->shadow));
    } else this->shadow=0;
    this->accessory=new clNormal3D((const char *)lbl_802EAD0C,0);
    if (this->accessory) {
        this->showAccessory=0; this->equipTimer=0;
        this->bazookaItemJoint=ResolveJointByName(this->accessory,lbl_802EAD20);
        this->bazookaBananaJoint=ResolveJointByName(this->accessory,lbl_802EAD44);
        this->bazookaPoisonBananaJoint=ResolveJointByName(this->accessory,lbl_802EAD60);
        this->bazookaDashMushroomJoint=ResolveJointByName(this->accessory,lbl_802EAD80);
        this->bazookaKillerJoint=ResolveJointByName(this->accessory,lbl_802EADA0);
    }
    if (this->localPlayer==1) {
        this->fAllDisp=(struct KartHelper *)new HUD28();
        this->mslDisp=(struct KartHelper *)new clMslDisp();
        HUD28 *h28=(HUD28 *)this->fAllDisp;
        if (h28) { h28->x=390.0f; h28->y=350.0f; }
        clMslDisp *h16=(clMslDisp *)this->mslDisp;
        if (h16) { h16->x=310.0f; h16->y=180.0f; }
    } else { this->fAllDisp=0; this->mslDisp=0; }
    this->tireFX=new KartTireFX(characterId,mode,this->wheel[0],this->wheel[1],this->wheel[2],this->wheel[3]);
    if (this->tireFX) this->tireFX->SetVisibleAll4Wheels(0);
    this->effectState=new EffectState(this);
    this->itemStats=new ItemUseStats(this);
    if (this->localPlayer!=0) { this->rubDisp=(struct KartHelper *)new clRubDisp(); this->rubStar=(struct KartHelper *)new clRubStar(); }
    else { this->rubDisp=0; this->rubStar=0; }
    this->rubDispId=-1;
    return 1;
}

/* ---- KartDriver_Dtor (0x80045950) ---- */
/*
 * KartDriver destructor (0x80045950, 0x200). Releases the kart's scene
 * objects, effect slots and polymorphic helpers, unbinds the race slot and
 * frees the driver when called as a deleting destructor (flags > 0).
 * Compiled as C++ (the helpers are deleted through their virtual dtor).
 */

#include "game/types/KartHelper.h"

#include "game/types/KartDriver.h"

extern "C" {
#include "game/MemoryManager_Alloc.h"
void Object_DtorWithGXSync(void *obj, int flags);
void ItemEffectBus_Dtor(void *obj, int flags);

extern void *g_raceCamera;
}

inline void KartDriver::DetachModel()
{
    void *camera = g_raceCamera;
    if (camera != 0 && shadow != 0) {
        ((clShadow *)camera)->DeleteObject(Archive_GetRootJObj(shadow));
    }
}


KartDriver::~KartDriver()
{
    int i;

    DetachModel();
    Object_DtorWithGXSync(lodFar, 1);
    Object_DtorWithGXSync(lodMid, 1);
    Object_DtorWithGXSync(model, 1);
    Object_DtorWithGXSync(driver, 1);
    Object_DtorWithGXSync(animation, 1);
    Object_DtorWithGXSync(other, 1);
    delete homingMarker;
    ItemEffectBus_Dtor(itemBus, 1);
    Object_DtorWithGXSync(shadow, 1);
    delete tireFX;
    MemoryManager_TimedFree(effectState);
    Object_DtorWithGXSync(ponytail, 1);
    MemoryManager_TimedFree(itemStats);
    delete fAllDisp;
    delete mslDisp;
    delete rubDisp;
    delete rubStar;
    for (i = 0; i < 10; i++) {
        delete seSlots[i];
    }
    for (i = 0; i < 49; i++) {
        Object_DtorWithGXSync(parts[i], 1);
    }
    Object_DtorWithGXSync(accessory, 1);
    accessory = 0;
    RaceSlot_SetDriverPtr((int)(unsigned long)raceSlot, 0);
}

/* ---- KartDriver::Init (0x80045B50, DisplayStruct_Init) ---- */
/* Clears the members; both constructors below run it first. */
#include "game/types/size_t.h"
void *operator new(size_t size);


#include "game/types/ISESlot.h"
#include "sysdolphin/baselib/jobj.h"

void KartDriver::Init()
{
    int i;
    int j;

    model = 0;
    lodMid = 0;
    lodFar = 0;
    driver = 0;
    animation = 0;
    other = 0;
    homingMarker = 0;
    wheel[0] = 0;
    wheel[1] = 0;
    wheel[2] = 0;
    wheel[3] = 0;
    ground[0] = 0;
    ground[1] = 0;
    ground[2] = 0;
    ground[3] = 0;
    engine = 0;
    mufflerL = 0;
    mufflerR = 0;
    handNull = 0;
    teresa = 0;
    info = 0;
    head = 0;
    fireJoint = 0;
    headHappyJoint = 0;
    headNormalJoint = 0;
    headSadJoint = 0;
    positionJoint = 0;
    suspensionJoint = 0;
    baseRotZ = 0.0f;
    propellerJoint = 0;
    wingJoint = 0;
    wallHitTimer = 0;
    ponytail = 0;
    ponytailJoint = 0;
    steering = 0.0f;
    smoothSteering = 0.0f;
    turnBlend = 0.0f;
    dt = 0.0f;
    animStep = 1.0f;
    blendStep = 0.0f;
    stateBlend = 0.0f;
    speed = 0.0f;
    returnBlend = 0.0f;
    animFrame = 0.0f;
    frameEnd = 60.0f;
    currentState = 0;
    animLoop = 1;
    hitDir = 0;
    face = 0;
    lastFace = -1;
    previousState = currentState;
    contextSlot = -1;
    unk230 = 1;
    refusesItems = 0;
    iseActive = 0;
    noItems = 0;
    noItemsClearPending = 0;
    effectPhase = 0;
    goalReached = 0;
    currentISESlot = -1;
    currentItemId = -1;
    throwBack = 0;
    itemKind = -1;
    finished = 0;
    participantIndex = -1;
    lap = 0x3E7;
    rankFixed = 0;
    rank = 0;
    raceSlot = 0;
    effectsEnabled = 0;
    coins = 0;
    localPlayer = 0;
    turnTransition = 1.0f;
    turnBank = 5;
    velocity[0] = 0.0f;
    velocity[1] = 0.0f;
    velocity[2] = 0.0f;
    chargeIconPending = 0;
    itemBus = 0;
    hitReaction = 0;
    shadow = 0;
    accessory = 0;
    effectState = 0;
    itemStats = 0;
    playerName[0] = 0;
    rankIcon = -1;
    fAllDisp = 0;
    mslDisp = 0;
    itemSelect = 0;
    visible = -1;
    freezeAnim = 0;
    spinAngle = 0.0f;
    spinFrame = -1;
    for (j = 0; j < 10; j++) {
        seSlots[j] = new ISESlot();
    }
    for (i = 0; i < 49; i++) {
        parts[i] = 0;
    }
}

/* The two constructors (KartDriver_New_Full, KartDriver_New_Empty). The
 * full one then builds the models and parts in KartDriver::InitFull. */
KartDriver::KartDriver(int disp, int chara, void *start, int slot, int a22C, int mode)
{
    Init();
    InitFull(disp, chara, (float (*)[4])start, slot, a22C, mode);
}

KartDriver::KartDriver()
{
    Init();
}

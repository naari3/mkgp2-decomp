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
#include "game/types/clCamera.h"
#include "game/types/ItemClassRow.h"
#include "game/MtxTranslationInline.h"
#include "game/Scene3D.h"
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
#include "game/types/RearTargetPicker.h"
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
extern "C" {
#include "game/clGame.h"
}
#include "game/types/KartAnimId.h"
#include "game/types/KartDriver.h"
extern "C" {

#include "game/PathCursor.h"


/* 0x8003DCD4: true if the XZ angle between the object's forward axis and
 * from->to is wider than the (-0.4f) cosine threshold. */
unsigned char KartDriver::IsForwardDotBelowThreshold(Vec *from, Vec *to) {
    float *m;
    Vec fwd;
    Vec dir;

    if (model == 0 || driver == 0) {
        m = 0;
    } else {
        m = *model->GetJObjLocalMatrix();
    }
    fwd.x = m[2];
    fwd.y = 0.0f;
    fwd.z = m[10];
    dir.x = to->x - from->x;
    dir.y = 0.0f;
    dir.z = to->z - from->z;
    PSVECNormalize(&fwd, &fwd);
    PSVECNormalize(&dir, &dir);
    if (PSVECDotProduct(&fwd, &dir) < (-0.4f)) {
        return 1;
    }
    return 0;
}

#include "game/clNormal3D.h"


/* JObj_SetExpressionByIndex @ 0x8003DDAC: show the bazooka accessory's
 * joint for the shot (banana, poison banana, dash mushroom or killer) and
 * hide the other three. */
int KartDriver::SetExpressionByIndex(int index) {
    if (accessory == 0) {
        return 0;
    }
    switch (index) {
    case 0:
        if (bazookaBananaJoint) accessory->ShowJObj(bazookaBananaJoint, JOBJ_HIDDEN);
        if (bazookaPoisonBananaJoint) accessory->HideJObj(bazookaPoisonBananaJoint, JOBJ_HIDDEN);
        if (bazookaDashMushroomJoint) accessory->HideJObj(bazookaDashMushroomJoint, JOBJ_HIDDEN);
        if (bazookaKillerJoint) accessory->HideJObj(bazookaKillerJoint, JOBJ_HIDDEN);
        break;
    case 1:
        if (bazookaBananaJoint) accessory->HideJObj(bazookaBananaJoint, JOBJ_HIDDEN);
        if (bazookaPoisonBananaJoint) accessory->ShowJObj(bazookaPoisonBananaJoint, JOBJ_HIDDEN);
        if (bazookaDashMushroomJoint) accessory->HideJObj(bazookaDashMushroomJoint, JOBJ_HIDDEN);
        if (bazookaKillerJoint) accessory->HideJObj(bazookaKillerJoint, JOBJ_HIDDEN);
        break;
    case 2:
        if (bazookaBananaJoint) accessory->HideJObj(bazookaBananaJoint, JOBJ_HIDDEN);
        if (bazookaPoisonBananaJoint) accessory->HideJObj(bazookaPoisonBananaJoint, JOBJ_HIDDEN);
        if (bazookaDashMushroomJoint) accessory->ShowJObj(bazookaDashMushroomJoint, JOBJ_HIDDEN);
        if (bazookaKillerJoint) accessory->HideJObj(bazookaKillerJoint, JOBJ_HIDDEN);
        break;
    default:
        if (bazookaBananaJoint) accessory->HideJObj(bazookaBananaJoint, JOBJ_HIDDEN);
        if (bazookaPoisonBananaJoint) accessory->HideJObj(bazookaPoisonBananaJoint, JOBJ_HIDDEN);
        if (bazookaDashMushroomJoint) accessory->HideJObj(bazookaDashMushroomJoint, JOBJ_HIDDEN);
        if (bazookaKillerJoint) accessory->ShowJObj(bazookaKillerJoint, JOBJ_HIDDEN);
        break;
    }
    return 1;
}

/* AnimState_UpdateEquipped @ 0x8003DF8C: pose the equipped item on the
 * kart (with its draw-in spin) and fire it when the equip timer hits 30. */

typedef float Mtx[3][4];

#include "game/types/HSD_JObj.h"

#include "game/types/Vec.h"

#include "sysdolphin/baselib/debug.h"
#include "sysdolphin/baselib/jobj.h"

static inline unsigned char HSD_JObjMtxIsDirty(HSD_JObj *jobj)
{
    unsigned char result;

    if (jobj == 0) {
        __assert("jobj.h", 0x25D, "jobj");
    }
    result = 0;
    if (!(jobj->flags & JOBJ_USER_DEFINED_MTX) && (jobj->flags & JOBJ_MTX_DIRTY)) {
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

#include "game/ItemEffectState.h"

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
        RearTargetPicker_Init(kart->effectState, -1);
    }
    kart->showAccessory = 0;
    kart->homingMarker->SetTarget(0);
    kart->homingMarker->Stop();
    if (kart->fAllDisp != 0) {
        kart->fAllDisp->active = 0;
    }
    if (kart->mslDisp != 0) {
        kart->mslDisp->flag = 0;
    }
    kart->homingMarker->Stop();
}

#include "game/types/mtx_fns.h"
/* The definition takes these structs by address; see docs/notes/port_abi.md. */
#include "game/ItemObjectAccess.h"
static inline void ItemObject_WritePositionTo_ByValue(struct ItemObject *obj, Vec v) { ItemObject_WritePositionTo(obj, &v); }
#define ItemObject_WritePositionTo ItemObject_WritePositionTo_ByValue
#include "game/ItemTracker.h"
#include "game/types/RearTarget.h"

int KartDriver::UpdateEquipped() {
    float (*bodyMtx)[4];
    HSD_JObj *jobj;
    Mtx m;

    if (this->accessory == 0) {
        return 0;
    }
    jobj = this->handNull;
    if (jobj == 0) {
        return 0;
    }
    if (this->showAccessory == 0) {
        return 0;
    }
    bodyMtx = jobj == 0 ? 0 : HSD_JObjGetMtxPtr(jobj);
    if (this->spinFrame >= 0) {
        Mtx rot;

        PSMTXCopy(this->matrixSource, m);
        m[0][3] = m[1][3] = m[2][3] = 0.0f;
        PSMTXRotRad(rot, 'Y', 0.017453292f * -this->spinAngle);
        PSMTXConcat(rot, m, m);
        if (this->spinFrame > 1 && this->spinFrame < 11) {
            if ((this->spinAngle += 20.0f) >= 200.0f) {
                this->spinAngle = 200.0f;
            }
        } else if (this->spinFrame > 26 && this->spinFrame < 40) {
            if ((this->spinAngle -= 14.285714f) <= 0.0f) {
                this->spinAngle = 0.0f;
            }
        }
        this->spinFrame++;
    } else {
        PSMTXCopy(this->matrixSource, m);
    }
    m[0][3] = bodyMtx[0][3];
    m[1][3] = bodyMtx[1][3];
    m[2][3] = bodyMtx[2][3];
    this->accessory->BindMatrixSource(m, 0);
    this->accessory->DriveAnimMatrix();
    if (this->equipTimer != 0) {
        this->equipTimer--;
        if (this->equipTimer == 0) {
            ClearCurrentItem(this);
            this->currentState = 0;
            this->animLoop = 1;
            this->returnBlend = 1.2f;
        }
        if (this->equipTimer == 30) {
            int id = 0;
            int alias = 0xFF;
            ItemObject *obj;
            float (*muzzleMtx)[4];
            Vec pos;
            Vec dir;

            if (this->currentItemId == ITEM_BANANA_HOU_2) {
                id = 0x35;
                alias = 0x35;
            } else if (this->currentItemId == ITEM_DOKU_BANANA_HOU_2) {
                id = 0x36;
                alias = 0x36;
            } else if (this->currentItemId == ITEM_KINOKO_HOU_2) {
                id = 0x49;
                alias = 0x49;
            } else if (this->currentItemId == ITEM_KILLER_2) {
                id = 0x70;
                alias = 0x70;
            }
            obj = ItemObject_SpawnWithAlias(id, alias);
            jobj = this->bazookaItemJoint;
            muzzleMtx = jobj == 0 ? 0 : HSD_JObjGetMtxPtr(jobj);
            Mtx_GetTranslation(&pos, muzzleMtx);
            dir.x = m[0][2];
            dir.y = 0.0f;
            dir.z = m[2][2];
            PSVECNormalize(&dir, &dir);
            ItemObject_WritePositionTo(obj, pos);
            ItemObject_SetDirection(obj, dir);
            ItemObject_SetOwner(obj, this->contextSlot, this);
            if (this->itemKind == ITEMTARGET_RANGED && this->homingMarker->IsLockedOn() && this->effectState != 0 &&
                RearTargetPicker_GetTarget(this->effectState) != 0) {
                ItemObject_SetHomingTarget(obj, RearTargetPicker_GetTarget(this->effectState)->kart);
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

    if (state != KARTANIM_NONE && self->parts[state] == 0) {
        return;
    }
    prev = self->currentState;
    if (prev == KARTANIM_HANDLE) {
        self->previousState = prev + self->hitDir;
    } else if (prev == KARTANIM_NONE) {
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
    self->stageLength = -1.0f;
    self->stageArmed = 1;
    m = *self->model->GetJObjLocalMatrix();
    if (state == KARTANIM_ITEM_ATTACK) {
        SoundMgr_PlaySE(0x68);
        SoundMgr_SetPosXYZ(0x68, m[3], m[7], m[11]);
    } else if (state == KARTANIM_ITEM_B_ATTACK) {
        SoundMgr_PlaySE(0x69);
        SoundMgr_SetPosXYZ(0x69, m[3], m[7], m[11]);
    }
}

/* ItemHandler_Star @ 0x8003E540: per-frame handler while the kart holds a
 * star; counts the star down and clears the held item when it runs out. */

#include "game/types/KartDriver.h"
#include "game/types/KartHelper.h"



/* ASSUMED: compiled-out assertions (the conditions cannot be recovered);
 * with five the state machine no longer auto-inlines this handler. The
 * state machine is big, so its inline limit is halved to 256
 * (tools/inltrace.py): with the assertions this handler's estimate is 257,
 * ClearCurrentItem (162) included. Four were enough while the HomingMarker
 * calls in ClearCurrentItem were free functions (a member call weighs one
 * node less). The original probably had a few real statements or calls
 * here instead. */
#define KARTITEM_ASSERT(cond) ((void)0)

int KartDriver::HandleStar(int buttons) {
    KARTITEM_ASSERT(this != 0);
    KARTITEM_ASSERT(buttons != 0);
    KARTITEM_ASSERT(this->starTime >= 0.0f);
    KARTITEM_ASSERT(this->itemResult >= 0);
    KARTITEM_ASSERT(this->starLocked <= 1);
    if (this->starLocked == 1) {
        return;
    }
    if (Input_IsItemButtonPressed(buttons)) {
        UseItem(0, 0);
    }
    if (this->itemResult > 10000) {
        if (--this->itemResult == 10000) {
            this->seSlots[this->currentISESlot]->StopEffect(0, 1);
        }
    }
    if ((this->starTime -= 1.0f) < 0.0f) {
        ClearCurrentItem(this);
        this->hitDir = 0;
    }
    return 1;
}

/* KartItem_TickEffectStage_a @ 0x8003E694: runs the repeating stage timer
 * of the held item effect, clearing the item when its uses run out. */

#include "game/types/KartDriver.h"
#include "game/types/KartHelper.h"


int KartDriver::TickEffectStage_a() {
    if (this->stageTimer <= 0.0f) {
        float scale = 0.0f;

        if (this->stageLength < 0.0f) {
            if (this->effectState != 0 && RearTargetPicker_GetTarget(this->effectState) != 0) {
                scale = RearTargetPicker_GetTarget(this->effectState)->side;
                this->seSlots[this->currentISESlot]->TickIfActiveNotBattle6(RearTargetPicker_GetTarget(this->effectState)->kart, this);
            }
        } else {
            scale = this->stageLength;
        }
        this->animFrame = 30.0f * scale + this->dt;
        this->seSlots[this->currentISESlot]->StopEffect(0, 1);
    }
    this->stageTimer = this->stageTimer + this->dt;
    if (this->stageTimer >= 26.0f && this->stageArmed == 1) {
        this->stageArmed = 0;
        if (this->itemResult > 0 && --this->itemResult == 0) {
            ClearCurrentItem(this);
            this->frameEnd = 2.0f + this->animFrame;
        }
    }
    if (this->stageTimer >= 29.0f && this->itemResult != 0) {
        this->stageArmed = 1;
        this->stageTimer = 0.0f;
    }
    return 1;
}

/* ItemHandler_Shell @ 0x8003E8BC: shell hit handler; waits out the initial
 * spin, then runs the stage timer like KartItem_TickEffectStage_a. */

#include "game/types/KartDriver.h"
#include "game/types/KartHelper.h"


int KartDriver::HandleShell() {
    if (this->animFrame < 10.0f) {
        this->animFrame = this->animFrame + this->dt;
        if (this->animFrame >= 10.0f) {
            this->stageTimer = 0.0f;
        }
        return 1;
    }
    if (this->stageTimer <= 0.0f) {
        float scale = 0.0f;

        if (this->stageLength < 0.0f) {
            if (this->effectState != 0 && RearTargetPicker_GetTarget(this->effectState) != 0) {
                int rank = RearTargetPicker_GetTarget(this->effectState)->side;

                if (rank == 1) {
                    rank = 2;
                } else if (rank == 2) {
                    rank = 1;
                }
                scale = rank;
            }
        } else {
            scale = this->stageLength;
        }
        this->animFrame = 20.0f * scale + 10.0f + this->dt;
        this->seSlots[this->currentISESlot]->StopEffect(0, 1);
    }
    this->stageTimer = this->stageTimer + this->dt;
    if (this->stageTimer >= 16.0f && this->stageArmed == 1) {
        this->stageArmed = 0;
        if (this->itemResult > 0 && --this->itemResult == 0) {
            ClearCurrentItem(this);
            this->frameEnd = 2.0f + this->animFrame;
        }
    }
    if (this->stageTimer >= 19.0f && this->itemResult != 0) {
        this->stageArmed = 1;
        this->stageTimer = 0.0f;
    }
    return 1;
}

/* KartItem_TickEffectStage_b @ 0x8003EB20: runs the repeating stage timer
 * of the held item effect, playing the hit sound for item kinds 4/5
 * and clearing the item when its uses run out. */

#include "game/types/KartDriver.h"
#include "game/types/KartHelper.h"




int KartDriver::TickEffectStage_b() {
    if (this->stageTimer <= 0.0f) {
        float scale = 0.0f;

        if (this->stageLength < 0.0f) {
            if (this->effectState != 0 && RearTargetPicker_GetTarget(this->effectState) != 0) {
                scale = RearTargetPicker_GetTarget(this->effectState)->side;
            }
        } else {
            scale = this->stageLength;
        }
        this->animFrame = 20.0f * scale + this->dt;
        this->seSlots[this->currentISESlot]->StopEffect(0, 1);
    }
    this->stageTimer = this->stageTimer + this->dt;
    if (this->stageTimer >= 13.0f && this->stageArmed == 1) {
        this->stageArmed = 0;
        if (this->currentItemId == ITEM_PIKOPIKO_HAMMER || this->currentItemId == ITEM_PIKOPIKO_HAMMER_W) {
            float *mtx;
            Vec pos;

            SoundMgr_PlaySE(0xC0);
            if (this->model == 0 || this->driver == 0) {
                mtx = 0;
            } else {
                mtx = *this->model->GetJObjLocalMatrix();
            }
            pos.x = mtx[3];
            pos.y = mtx[7];
            pos.z = mtx[11];
            SoundMgr_SetPos(0xC0, &pos);
        }
        if (this->itemResult > 0 && --this->itemResult == 0) {
            ClearCurrentItem(this);
            this->frameEnd = 2.0f + this->animFrame;
        }
    }
    if (this->stageTimer >= 19.0f && this->itemResult != 0) {
        this->stageArmed = 1;
        this->stageTimer = 0.0f;
    }
    return 1;
}

/* KartItem_TickStunStateMachine @ 0x8003ED8C: steps the stun of the held
 * item effect and clears the item once the stun has run its course. */

#include "game/types/KartDriver.h"
#include "game/types/KartHelper.h"


int KartDriver::TickStunStateMachine() {
    int slot = this->currentISESlot;

    if (slot == -1) {
        return 0;
    }
    if (this->effectPhase == 0 && this->animFrame >= 14.0f) {
        this->seSlots[slot]->StopEffect(0, 1);
        this->effectPhase = 1;
    }
    if (this->itemResult != 0 && this->animFrame >= 190.0f) {
        this->animFrame = 10.0f;
        this->itemResult--;
    }
    if (this->effectPhase == 1 && this->animFrame >= 200.0f) {
        this->seSlots[this->currentISESlot]->SetItemLaunch(1);
        this->effectPhase = 2;
        ClearCurrentItem(this);
    }
    return 1;
}

/* KartItem_TickTrailingFx @ 0x8003EF20: steps the held item effect and keeps
 * its trailing sound effect following the kart until the item is cleared. */

#include "game/types/KartDriver.h"
#include "game/types/KartHelper.h"




int KartDriver::TickTrailingFx() {
    int slot = this->currentISESlot;
    int se;

    if (slot == -1) {
        return 0;
    }
    if (this->effectPhase == 0 && this->animFrame >= 5.0f) {
        this->seSlots[slot]->StartCleanup(5);
        this->effectPhase = 1;
    }
    se = ((this->raceSlot & 0xF) << 27) | 0xB3;
    if (this->effectPhase == 1) {
        float *mtx;
        Vec pos;

        if (!SoundMgr_IsActive(se)) {
            SoundMgr_PlaySE(se);
        }
        if (this->model == 0 || this->driver == 0) {
            mtx = 0;
        } else {
            mtx = *this->model->GetJObjLocalMatrix();
        }
        pos.x = mtx[3];
        pos.y = mtx[7];
        pos.z = mtx[11];
        SoundMgr_SetPos(se, &pos);
    }
    if (this->itemResult != 0 && this->animFrame >= 85.0f) {
        this->animFrame = 15.0f;
        this->itemResult--;
    }
    if (this->effectPhase == 1 && this->animFrame >= 85.0f) {
        this->seSlots[this->currentISESlot]->SetItemLaunch(1);
        this->effectPhase = 2;
        ClearCurrentItem(this);
        SoundMgr_Stop(se);
    }
    return 1;
}

/* RenderObj_CleanupItem @ 0x8003F13C: once the held item effect has run
 * long enough, hand it to the ISE cleanup and clear the held item. */

#include "game/types/KartDriver.h"
#include "game/types/KartHelper.h"


int KartDriver::CleanupItem(int cleanupMode) {
    if (this->currentISESlot == -1) {
        return 0;
    }
    if (this->animFrame >= 9.0f) {
        if (this->iseActive == 1) {
            if (this->itemKind == ITEMTARGET_RANGED && this->homingMarker->IsLockedOn() && this->effectState != 0 &&
                RearTargetPicker_GetTarget(this->effectState) != 0) {
                this->seSlots[this->currentISESlot]->TickIfActiveNotBattle6(RearTargetPicker_GetTarget(this->effectState)->kart, this);
                RaceVoice_SetHomingTarget(this->raceSlot, RearTargetPicker_GetTarget(this->effectState)->kart->raceSlot);
            }
            this->seSlots[this->currentISESlot]->StartCleanup(cleanupMode);
        }
        this->iseActive = 0;
        ClearCurrentItem(this);
    }
    return 1;
}

#include "game/types/KartDriver.h"

#include "game/car.h"

/* 0x8003F2D8: pass a parameter to the player car's render object and ISE. */
void KartDriver::BroadcastParamToCarAndISE(int itemId) {
    clCarObject *car = GetPlayerCarObject();
    clRubStar *target;

    if (car != 0) {
        target = car->GetDriver()->rubStar;
        if (target != 0) {
            target->OnItem(itemId, this);
        }
    }
    if (this->localPlayer && this->rubDisp != 0) {
        if (this->rubDispId == -1) {
            this->rubDisp->Show(itemId);
        }
        this->rubDispId = itemId;
    }
}

/*
 * Small KartItem / RenderObj field accessors, 0x8003F364..0x8003F418.
 */

void KartDriver::ToggleLapSegment(int segment) {
    if (segment == -1) {
        lapSegment = (lapSegment + 1) % 2;
    } else {
        lapSegment = segment;
    }
}

void KartDriver::SetRankIcon(int value) {
    rankIcon = value;
}

void KartDriver::SetPlayerName(unsigned short *src) {
    if (src == 0) {
        playerName[0] = 0;
        return;
    }
    for (int i = 0; i < 5; i++) playerName[i] = src[i];
    playerName[5] = 0;
}

void KartDriver::SetGoalReached(unsigned char value) {
    goalReached = value;
}

ISESlot *KartDriver::GetCurrentISESlot() {
    if (currentISESlot < 0) {
        return 0;
    }
    return seSlots[currentISESlot];
}

void KartDriver::SetParticipantIndex(int value) {
    participantIndex = value;
}

/*
 * Kart rank-slot registration, 0x8003F418..0x8003F518.
 */


int KartDriver::RecordRank() {
    if (rankFixed == 1) {
        return rank;
    }
    rank = RankSlot_AppendOrUpdate(localPlayer, slot, chara, (struct RankSlotName *)playerName, 0, 0,
                                             rankIcon, 1, 0.0f, 0.0f, rank);
    rankFixed = 1;
    return rank;
}

int KartDriver::RecordFinishRank(unsigned char finished) {
    if (rankFixed == 1) {
        return rank;
    }
    rank = RankSlot_AppendOrUpdate(localPlayer, slot, chara, (struct RankSlotName *)playerName, 0, 0,
                                             rankIcon, finished, 0.0f, 0.0f, -1);
    rankFixed = 1;
    return rank;
}

#include "game/types/KartDriver.h"

/* The kart's movement side is the KartDriver itself. */

void KartDriver::SetRemainingLaps(int laps) {
    lap = (laps < 0) ? 0 : laps;
}


float KartDriver::GetVelocityMagnitude() {
    return PSVECMag((Vec *)velocity);
}

/* Merged from 2 per-TU views by tools/struct_merge.py: members are
 * the ones some TU accesses; the size is the largest any view declared. */


Vec *KartDriver::GetVelocityPtr() {
    return (Vec *)velocity;
}

int KartDriver::SetVelocity(Vec *vec) {
    if (vec == 0) {
        return 0;
    }
    velocity[0] = vec->x;
    velocity[1] = vec->y;
    velocity[2] = vec->z;
    return 1;
}

/* Only the kart in g_kartStartSlot (the cabinet's own) draws its marker. */
int KartDriver::DrawHomingMarker() {
    if (raceSlot != g_kartStartSlot) {
        return 0;
    }
    homingMarker->Draw();
    return 1;
}

#include "game/types/KartDriver.h"


/* The kart item side is the KartDriver itself. */
void KartDriver::UpdateHomingMarker() {
    homingMarker->Update();
}

#include "game/types/KartDriver.h"

/* The kart's movement side is the KartDriver itself. */

unsigned char KartDriver::CanReceiveItem(unsigned char checkNoItems) {
    int state = currentState;
    if (state == KARTANIM_NONE) return 0;
    if (state == KARTANIM_NONE) return 0;
    if (state == KARTANIM_ITEM_ATTACK) return 0;
    if (state == KARTANIM_ITEM_B_ATTACK) return 0;
    if (refusesItems == 1) return 0;
    if ((checkNoItems != 0) && (noItems == 1)) return 0;
    return 1;
}

int KartDriver::GetAnimState() {
    return currentState;
}

/*
 * Cancel the held item and queue the default animation, 0x8003F668..0x8003F77C.
 */


static inline void CancelCurrentItem(KartDriver *kart) {
    if (kart->currentISESlot != -1) {
        ClearCurrentItem(kart);
    }
    SetAnimState(kart, KARTANIM_NONE, 0, 1, 1.0f, 1.0f, 0.1f, -1.0f);
    kart->hitDir = 0;
}


int KartDriver::CancelAndQueueDefault() {
    if (this->hitDir == 0) {
        return 0;
    }
    CancelCurrentItem(this);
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
/* 118 item kinds (ITEM_*) in an order of their own, green shell, banana,
 * tornado, ..., then two zeros. Nothing reads it. */
static unsigned char s_unreadItemOrder[120] = { 0x3D, 0x32, 0x4E, 0x3E, 0x6D, 0x3F, 0x33, 0x6C, 0x52, 0x50, 0x39, 0x40, 0x3A, 0x2B, 0x5D, 0x5C, 0x5B, 0x2D, 0x2C, 0x46, 0x4A, 0x08, 0x71, 0x72, 0x69, 0x5A, 0x2E, 0x2F, 0x30, 0x31, 0x74, 0x54, 0x6E, 0x73, 0x29, 0x59, 0x17, 0x1A, 0x1C, 0x1B, 0x19, 0x1D, 0x22, 0x23, 0x55, 0x5E, 0x3C, 0x24, 0x5F, 0x60, 0x02, 0x01, 0x44, 0x43, 0x26, 0x25, 0x4D, 0x15, 0x78, 0x0A, 0x56, 0x0C, 0x42, 0x1F, 0x41, 0x12, 0x6F, 0x14, 0x3B, 0x1E, 0x75, 0x0B, 0x51, 0x0D, 0x4C, 0x20, 0x38, 0x09, 0x77, 0x11, 0x7A, 0x16, 0x47, 0x03, 0x58, 0x18, 0x48, 0x10, 0x37, 0x06, 0x34, 0x13, 0x2A, 0x0E, 0x76, 0x04, 0x05, 0x61, 0x27, 0x6B, 0x28, 0x6A, 0x07, 0x79, 0x0F, 0x21, 0x4F, 0x53, 0x65, 0x4B, 0x57, 0x45, 0x70, 0x67, 0x66, 0x62, 0x68, 0x63, 0x00, 0x00 };
static char *mario_shadow_dat[CHARA_COUNT] = {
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
static char *mario_sp_shadow_dat[CHARA_COUNT] = {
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
static char *mario_b_handle_dat[CHARA_COUNT][4] = {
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
static const char *robo_mario_handle_dat[49] = {
    "robo_mario_handle.dat",
    "robo_mario_item_handle.dat",
    "robo_mario_item_handle.dat",
    0,
    0,
    "robo_mario_tamb_cen.dat",
    "robo_mario_item_pa_tamb.dat",
    "robo_mario_item_goo_tamb.dat",
    0,
    0,
    "robo_mario_tamb_l.dat",
    "robo_mario_item_pa_tamb_l.dat",
    "robo_mario_item_goo_tamb_l.dat",
    0,
    0,
    "robo_mario_tamb_r.dat",
    "robo_mario_item_pa_tamb_r.dat",
    "robo_mario_item_goo_tamb_r.dat",
    0,
    0,
    0,
    0,
    0,
    "robo_mario_item_attack.dat",
    "robo_mario_jump.dat",
    "robo_mario_item_jump.dat",
    0,
    0,
    "robo_mario_item_b_attack.dat",
    "robo_mario_turbo_lv1.dat",
    "robo_mario_item_turbo_lv1.dat",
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
#include "game/types/CharacterData.h"
static CharacterData s_specialCharacterEntries[2] = {
    { 0, "robo_mario_hyouji_b.dat", "robo_mario_bone_a.dat", "robo_mario_bone_b.dat", 0, 0, robo_mario_handle_dat, 0.0f, 0, { 0 }, 0.0f, 0, { 0 } },
    { 0, "robo_mario_hyouji_w.dat", "robo_mario_bone_a.dat", "robo_mario_bone_b.dat", 0, 0, robo_mario_handle_dat, 0.0f, 0, { 0 }, 0.0f, 0, { 0 } },
};
/* The robot driver's joint names KartDriver::InitFull looks up. */
const char *g_jointNameInfo = "chara_robo_mario_info_null_joint";
const char *g_jointNameHandNull = "chara_robo_mario_r_hand_null_joint";
const char *g_jointNameHandGoo = "chara_robo_mario_hand_goo_joint";
const char *g_jointNameHandPa = "chara_robo_mario_hand_pa_joint";
const char *g_jointNameHead = "chara_robo_mario_head_null_joint";
/* The strings of KartDriver::InitFull, file-local so that the function reaches
 * them through the unit's .rodata anchor. */
static const char sBazookaModelFile[20] = "item_bazooka.dat";
static const char sBazookaItemJoint[36] = "item_bazooka_item_position_joint";
static const char sBazookaBananaJoint[28] = "item_bazooka_banana_joint";
static const char sBazookaPoisonBananaJoint[32] = "item_bazooka_doku_banana_joint";
static const char sBazookaDashMushroomJoint[32] = "item_bazooka_dash_kinoko_joint";
static const char sBazookaKillerJoint[28] = "item_bazooka_killer_joint";
extern const char sJObjNoQuatAssert[40] = "!(jobj->flags & JOBJ_USE_QUATERNION)";
static const char sMametchiHappyHeadJoint[32] = "hchara_mametch_haed_happy_joint";
static const char sMametchiNormalHeadJoint[32] = "chara_mametch_haed_normal_joint";
static const char sMametchiSadHeadJoint[32] = "chara_mametch_haed_sad_joint";
static const char sWaluigiSuspensionJoint[32] = "waluigi_cart_Suspension_joint";
static const char sMonsterKartPropellerJoint[32] = "monster_cart_propeller_joint";
static const char sMonsterKartWingJoint[24] = "monster_cart_wing_joint";
static const char sMametchiKartBarJoint[24] = "mametch_cart_bar_joint";


#include "game/ItemClassTable.h"
#include "game/KartJointData.h"

unsigned char KartDriver::UseItem(unsigned char force, unsigned char throwBack) {
    ItemClassRow *itemClass;
    ItemUseStats *stats;
    if (!force) {
        if (this->currentState == KARTANIM_JUMP) {
            return 0;
        }
        if (this->currentState == KARTANIM_ITEM_JUMP) {
            return 0;
        }
        if (this->currentState == KARTANIM_FART_JUMP) {
            return 0;
        }
        if (this->currentState == KARTANIM_PICK_JUMP) {
            return 0;
        }
        if (this->hitDir == 0) {
            return 0;
        }
        if (this->currentISESlot == -1) {
            return 0;
        }
    }
    itemClass = ItemClass_LookupBounded(this->currentItemId);
    stats = this->itemStats;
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
    if (throwBack == 1 && itemClass->canThrowBackward == 0) {
        throwBack = 0;
    }
    if (throwBack == 1) {
        this->itemKind = ITEMTARGET_NONE;
    } else if (this->currentItemId == ITEM_BANANA_HOU_2) {
        this->itemKind = ITEMTARGET_RANGED;
    } else if (this->currentItemId == ITEM_DOKU_BANANA_HOU_2) {
        this->itemKind = ITEMTARGET_RANGED;
    } else if (this->currentItemId == ITEM_KINOKO_HOU_2) {
        this->itemKind = ITEMTARGET_RANGED;
    } else {
        this->itemKind = itemClass->targetPick;
    }
    if (this->currentItemId == ITEM_BIYOYON_PUNCH) {
        SetAnimState(this, KARTANIM_BIYOYONPUNCH, (int)itemClass, 0, 1.0f, 0.1f, 0.1f, 95.0f);
    } else if (this->currentItemId == ITEM_NINNIKU) {
        SetAnimState(this, KARTANIM_ITEM_EAT, (int)itemClass, 0, 1.0f, 0.1f, 0.1f, 25.0f);
    } else if (this->currentItemId == ITEM_ONARA) {
        SetAnimState(this, KARTANIM_FART_ATTACK, (int)itemClass, 0, 1.0f, 0.1f, 0.1f, 25.0f);
    } else if (this->currentItemId == ITEM_PRINCESS_DRINK) {
        SetAnimState(this, KARTANIM_BIYOYONPUNCH, (int)itemClass, 0, 1.0f, 0.1f, 0.1f, 25.0f);
    } else if (this->currentItemId == ITEM_NIKU) {
        SetAnimState(this, KARTANIM_BIYOYONPUNCH, (int)itemClass, 0, 1.0f, 0.1f, 0.1f, 25.0f);
    } else if (this->currentItemId == ITEM_KILLER_2) {
        SetAnimState(this, KARTANIM_ITEM_EAT, (int)itemClass, 0, 1.0f, 0.1f, 0.1f, 50.0f);
    } else if (this->currentItemId == ITEM_HONOO_NO_MOTO) {
        SetAnimState(this, KARTANIM_FART_ATTACK, (int)itemClass, 0, 1.0f, 0.1f, 0.1f, 85.0f);
    } else if (this->currentItemId == ITEM_OISII_BANANA) {
        SetAnimState(this, KARTANIM_FART_ATTACK, (int)itemClass, 0, 1.0f, 0.1f, 0.1f, 25.0f);
    } else if (this->currentItemId == ITEM_CONGA) {
        SetAnimState(this, 0x30, (int)itemClass, 0, 1.0f, 0.1f, 0.1f, 215.0f);
    } else if (this->currentItemId == ITEM_MONSTER_ESA) {
        SetAnimState(this, KARTANIM_BIYOYONPUNCH, (int)itemClass, 0, 1.0f, 0.1f, 0.1f, 25.0f);
    } else if (this->currentItemId == ITEM_BERO) {
        SetAnimState(this, KARTANIM_BIYOYONPUNCH, (int)itemClass, 0, 1.0f, 0.1f, 0.1f, 95.0f);
    } else if (throwBack == 1) {
        SetAnimState(this, KARTANIM_ITEM_B_ATTACK, (int)itemClass, 0, g_kartAnimUseItemSpeed, g_kartAnimUseItemBlendIn, g_kartAnimUseItemBlendOut, g_kartAnimUseItemWeight);
    } else if (this->currentItemId == ITEM_TARU) {
        SetAnimState(this, KARTANIM_BIYOYONPUNCH, (int)itemClass, 0, 1.0f, 0.1f, 0.1f, 25.0f);
    } else if (itemClass->category == ITEMCAT_THROW) {
        SetAnimState(this, KARTANIM_ITEM_ATTACK, (int)itemClass, 0, g_kartAnimUseItemSpeed, g_kartAnimUseItemBlendIn, g_kartAnimUseItemBlendOut, g_kartAnimUseItemWeight);
    } else if (itemClass->category == ITEMCAT_PIE) {
        SetAnimState(this, KARTANIM_ITEM_B_ATTACK, (int)itemClass, 0, g_kartAnimUseItemSpeed, g_kartAnimUseItemBlendIn, g_kartAnimUseItemBlendOut, g_kartAnimUseItemWeight);
    } else if (itemClass->category == ITEMCAT_DROP) {
        SetAnimState(this, KARTANIM_ITEM_B_ATTACK, (int)itemClass, 0, g_kartAnimUseItemSpeed, g_kartAnimUseItemBlendIn, g_kartAnimUseItemBlendOut, g_kartAnimUseItemWeight);
    } else if (itemClass->category == ITEMCAT_DASH) {
        SetAnimState(this, KARTANIM_TURBO_LV1, (int)itemClass, 0, g_kartAnimTurboSpeed, g_kartAnimTurboBlendIn, g_kartAnimTurboBlendOut, g_kartAnimTurboWeight);
    } else if (itemClass->category == ITEMCAT_HAMMER) {
        SetAnimState(this, KARTANIM_HAMMER, (int)itemClass, 0, g_kartAnimHammerSpeed, g_kartAnimHammerBlendIn, g_kartAnimHammerBlendOut, g_kartAnimHammerWeight);
    } else if (itemClass->category == ITEMCAT_FOOD) {
        SetAnimState(this, KARTANIM_ABSORPTION, (int)itemClass, 0, g_kartAnimUseItemSpeed, g_kartAnimUseItemBlendIn, g_kartAnimUseItemBlendOut, g_kartAnimUseItemWeight);
    } else if (itemClass->category == ITEMCAT_CANNON) {
        SetAnimState(this, KARTANIM_BAZOOKA, (int)itemClass, 0, g_kartAnimBazookaSpeed, g_kartAnimBazookaBlendIn, g_kartAnimBazookaBlendOut, g_kartAnimBazookaWeight);
    } else {
        SetAnimState(this, KARTANIM_ITEM_ATTACK, (int)itemClass, 0, g_kartAnimUseItemSpeed, g_kartAnimUseItemBlendIn, g_kartAnimUseItemBlendOut, g_kartAnimUseItemWeight);
    }
    if (this->currentItemId == ITEM_KLAXON) {
        if (this->starLocked == 1) {
            this->starLocked = 0;
            this->starTime = 60.0f;
        }
        this->itemResult = 0x2716;
    } else {
        this->hitDir = 0;
    }
    if (this->currentItemId == ITEM_HAMMER_L) {
        this->itemResult = 20;
    } else if (this->currentItemId == ITEM_HAMMER_M) {
        this->itemResult = 20;
    } else if (this->currentItemId == ITEM_KINOKO_HAMMER) {
        this->itemResult = 20;
    } else if (this->currentItemId == ITEM_PIKOPIKO_HAMMER) {
        this->itemResult = 20;
    } else if (this->currentItemId == ITEM_PIKOPIKO_HAMMER_W) {
        this->itemResult = 20;
    } else if (this->currentItemId == ITEM_10T_HAMMER) {
        this->itemResult = 20;
    } else if (this->currentItemId == ITEM_MONSTER_HAMMER) {
        this->itemResult = 20;
    } else if (this->currentItemId == ITEM_HARISEN) {
        this->itemResult = 20;
    } else if (this->currentItemId == ITEM_BIYOYON_PUNCH) {
        this->itemResult = 20;
    } else if (this->currentItemId == ITEM_BERO) {
        this->itemResult = 20;
    } else if (this->currentItemId == ITEM_DENGEKI_STICK) {
        this->itemResult = 20;
    } else if (this->currentItemId == ITEM_FRYING_PAN) {
        this->itemResult = 20;
    } else if (this->currentItemId == ITEM_CONGA) {
        this->itemResult = 2;
    } else if (this->currentItemId == ITEM_HONOO_NO_MOTO) {
        this->itemResult = 3;
    } else if (this->currentItemId == ITEM_DODEKA_ENPITU) {
        this->itemResult = 10;
    } else if (this->currentItemId == ITEM_SPANNER) {
        this->itemResult = 10;
    }
    this->spinAngle = 0.0f;
    if (this->currentItemId == ITEM_KILLER_2) {
        this->spinFrame = 0;
    } else {
        this->spinFrame = -1;
    }
    if (this->currentItemId == ITEM_DENGEKI_STICK) {
        this->seSlots[this->currentISESlot]->StopEffect(1, 1);
    }
    if (itemClass->category == ITEMCAT_CANNON) {
        this->equipTimer = 0x2C;
    }
    if (itemClass->category == ITEMCAT_THROW) {
        this->chargeIconPending = 1;
    }
    if (throwBack == 1) {
        this->throwBack = 1;
    } else {
        this->throwBack = 0;
    }
    if (this->currentItemId == ITEM_MAGIC_HAND) {
        this->noItems = 1;
    } else if (this->currentItemId == ITEM_HEART) {
        this->noItems = 1;
    } else if (this->currentItemId == ITEM_KYUUSYUU_KINOKO) {
        this->noItems = 1;
    } else if (this->currentItemId == ITEM_HANSYA_SHIELD) {
        this->noItems = 1;
    } else {
        this->noItems = 0;
    }
    this->refusesItems = 1;
    RaceVoice_OnItemUse(this->raceSlot, this->currentItemId);
    return 1;
}

static inline int GetItemKind(int id) {
    return ItemClass_LookupBounded(id)->category;
}

unsigned char KartDriver::EquipItem(int item) {
    ItemUseStats *state;
    int slot;
    unsigned char effect;
    if (this->currentState != KARTANIM_HANDLE) {
        return 0;
    }
    if (this->currentItemId == item) {
        return 0;
    }
    if (this->finished == 1) {
        return 0;
    }
    state = this->itemStats;
    state->equipped = 1;
    state->itemId = item;
    slot = this->currentISESlot;
    if (slot != -1) {
        ClearCurrentItem(this);
    }
    for (slot = 0; slot < 10; slot++) {
        if (!this->seSlots[slot]->IsActive()) {
            break;
        }
    }
    if (slot >= 10) {
        SetAnimState(this, KARTANIM_NONE, 0, 1, 1.0f, 1.0f, 0.1f, -1.0f);
        this->hitDir = 0;
        return 0;
    }
    effect = ItemClass_LookupBounded(item)->targetPick;
    if (item == ITEM_BANANA_HOU_2) {
        effect = ITEMTARGET_RANGED;
    } else if (item == ITEM_DOKU_BANANA_HOU_2) {
        effect = ITEMTARGET_RANGED;
    } else if (item == ITEM_KINOKO_HOU_2) {
        effect = ITEMTARGET_RANGED;
    }
    this->starLocked = 1;
    this->refusesItems = 0;
    this->iseActive = 1;
    this->noItems = 0;
    this->effectPhase = 0;
    this->currentISESlot = slot;
    this->currentItemId = item;
    if (this->effectState != 0) {
        RearTargetPicker_Init(this->effectState, (signed char)effect);
    }
    this->a2BC = -1.0f;
    this->chargeIconPending = 0;
    this->seSlots[slot]->Init(this, this->slot, this->contextSlot, item);
    SetAnimState(this, KARTANIM_ITEM_HANDLE, 0, 1, g_kartAnimHoldShellSpeed, g_kartAnimHoldShellBlendIn, g_kartAnimHoldShellBlendOut, g_kartAnimHoldShellWeight);
    if (this->chara == CHARA_WARIO && this->currentItemId == ITEM_ONARA) {
        this->hitDir = 3;
        this->face = 0;
    } else if (this->chara == CHARA_WARIO && this->currentItemId == ITEM_HANAKUSO_BAKUDAN) {
        this->hitDir = 4;
        this->face = 2;
    } else if (this->chara == CHARA_DK && this->currentItemId == ITEM_JUMBO_BANANA) {
        this->hitDir = 3;
        this->face = 1;
    } else if (this->chara == CHARA_YOSHI && this->currentItemId == ITEM_BERO) {
        this->hitDir = 3;
        this->face = 0;
    } else if (ItemClass_LookupBounded(this->currentItemId)->throwType == 0) {
        this->hitDir = 1;
        this->face = 1;
    } else {
        this->hitDir = 2;
        this->face = 0;
    }
    if (GetItemKind(this->currentItemId) == 9) {
        if (this->currentItemId == ITEM_BANANA_HOU_2) {
            SetExpressionByIndex(0);
        } else if (this->currentItemId == ITEM_DOKU_BANANA_HOU_2) {
            SetExpressionByIndex(1);
        } else if (this->currentItemId == ITEM_KINOKO_HOU_2) {
            SetExpressionByIndex(2);
        } else if (this->currentItemId == ITEM_KILLER_2) {
            SetExpressionByIndex(3);
        }
        this->showAccessory = 1;
    }
    this->spinFrame = -1;
    if (this->fAllDisp != 0) {
        if (GetItemKind(this->currentItemId) == 6) {
            this->fAllDisp->active = 1;
        }
        if (GetItemKind(this->currentItemId) == 7) {
            this->fAllDisp->active = 1;
        }
        if (this->currentItemId == ITEM_KILLER_2) {
            this->fAllDisp->active = 1;
        }
    }
    if (this->mslDisp != 0) {
        if ((GetItemKind(this->currentItemId) == 5 || GetItemKind(this->currentItemId) == 9) &&
            this->currentItemId != ITEM_KILLER_2 && (signed char)effect == -1) {
            this->mslDisp->flag = 1;
        }
    }
    this->chargeIconPending = 0;
    return 1;
}


int KartDriver::CancelIfNotForced() {
    int item;
    if (this->currentISESlot == -1) {
        return -1;
    }
    if (this->equipTimer > 0) {
        return -1;
    }
    item = this->currentItemId;
    if (this->hitDir != 0) {
        CancelCurrentItem(this);
    }
    return item;
}

int KartDriver::GetCurrentItemId() {
    return currentItemId;
}

#include "game/types/CharacterData.h"

void KartDriver::ResetOnTimeout() {
    ClearCurrentItem(this);
    this->currentState = 0x2B;
    this->animFrame = 0.0f;
    this->dt = 1.0f;
    this->finished = 1;
    this->face = GetCharacterDataEntry(this->chara)->pose;
    if (this->headHappyJoint != 0) {
        this->driver->HideJObj(this->headHappyJoint, JOBJ_HIDDEN);
    }
    if (this->headNormalJoint != 0) {
        this->driver->HideJObj(this->headNormalJoint, JOBJ_HIDDEN);
    }
    if (this->headSadJoint != 0) {
        this->driver->ShowJObj(this->headSadJoint, JOBJ_HIDDEN);
    }
}
void KartDriver::ResetOnGoal() {
    ClearCurrentItem(this);
    this->currentState = 0x2A;
    this->animLoop = 0;
    this->animFrame = 0.0f;
    this->dt = 1.0f;
    this->finished = 1;
    this->face = GetCharacterDataEntry(this->chara)->goalPose;
    if (this->headHappyJoint != 0) {
        this->driver->ShowJObj(this->headHappyJoint, JOBJ_HIDDEN);
    }
    if (this->headNormalJoint != 0) {
        this->driver->HideJObj(this->headNormalJoint, JOBJ_HIDDEN);
    }
    if (this->headSadJoint != 0) {
        this->driver->HideJObj(this->headSadJoint, JOBJ_HIDDEN);
    }
}
int KartDriver::KnockDown() {
    if (this->currentState != KARTANIM_HANDLE) {
        return 0;
    }
    if (this->hitDir != 0) {
        return 0;
    }
    SetAnimState(this, KARTANIM_JOY, 0, 1, g_kartAnimJoySpeed, g_kartAnimJoyBlendIn, g_kartAnimJoyBlendOut, g_kartAnimJoyWeight);
    return 1;
}
int KartDriver::SetAnimWallHitA() {
    if (this->currentState != KARTANIM_HANDLE) {
        return 0;
    }
    if (this->wallHitTimer != 0) {
        return 0;
    }
    if (this->currentItemId == ITEM_ONARA) {
        return 0;
    }
    if (this->hitDir == 0) {
        SetAnimState(this, KARTANIM_SURPRISE, 0, 1, g_kartAnimSurpriseSpeed, g_kartAnimSurpriseBlendIn, g_kartAnimSurpriseBlendOut, 30.0f + g_kartAnimSurpriseWeight);
    } else if (this->hitDir == 3) {
        SetAnimState(this, KARTANIM_FART_SURPRISE, 0, 1, g_kartAnimSurpriseSpeed, g_kartAnimSurpriseBlendIn, g_kartAnimSurpriseBlendOut, g_kartAnimSurpriseWeight);
    } else if (this->hitDir == 4) {
        SetAnimState(this, KARTANIM_PICK_SURPRISE, 0, 1, g_kartAnimSurpriseSpeed, g_kartAnimSurpriseBlendIn, g_kartAnimSurpriseBlendOut, g_kartAnimSurpriseWeight);
    } else {
        SetAnimState(this, KARTANIM_ITEM_SURPRISE, 0, 1, g_kartAnimSurpriseSpeed, g_kartAnimSurpriseBlendIn, g_kartAnimSurpriseBlendOut, 30.0f + g_kartAnimSurpriseWeight);
    }
    this->animFrame = 30.0f;
    this->wallHitTimer = 0x3C;
    return 1;
}
int KartDriver::SetAnimWallHitB() {
    if (this->currentState != KARTANIM_HANDLE) {
        return 0;
    }
    if (this->wallHitTimer != 0) {
        return 0;
    }
    if (this->currentItemId == ITEM_ONARA) {
        return 0;
    }
    if (this->hitDir == 0) {
        SetAnimState(this, KARTANIM_SURPRISE, 0, 1, g_kartAnimSurpriseSpeed, g_kartAnimSurpriseBlendIn, g_kartAnimSurpriseBlendOut, g_kartAnimSurpriseWeight);
    } else if (this->hitDir == 3) {
        SetAnimState(this, KARTANIM_FART_SURPRISE, 0, 1, g_kartAnimSurpriseSpeed, g_kartAnimSurpriseBlendIn, g_kartAnimSurpriseBlendOut, g_kartAnimSurpriseWeight);
    } else if (this->hitDir == 4) {
        SetAnimState(this, KARTANIM_PICK_SURPRISE, 0, 1, g_kartAnimSurpriseSpeed, g_kartAnimSurpriseBlendIn, g_kartAnimSurpriseBlendOut, g_kartAnimSurpriseWeight);
    } else {
        SetAnimState(this, KARTANIM_ITEM_SURPRISE, 0, 1, g_kartAnimSurpriseSpeed, g_kartAnimSurpriseBlendIn, g_kartAnimSurpriseBlendOut, g_kartAnimSurpriseWeight);
    }
    this->animFrame = 0.0f;
    this->wallHitTimer = 0x3C;
    return 1;
}
int KartDriver::SetAnimSpin() {
    if (this->currentState != KARTANIM_HANDLE) {
        return 0;
    }
    if (this->hitDir == 0) {
        SetAnimState(this, KARTANIM_JUMP, 0, 1, g_kartAnimJumpSpeed, g_kartAnimJumpBlendIn, g_kartAnimJumpBlendOut, g_kartAnimJumpWeight);
    } else if (this->hitDir == 3) {
        SetAnimState(this, KARTANIM_FART_JUMP, 0, 1, g_kartAnimJumpSpeed, g_kartAnimJumpBlendIn, g_kartAnimJumpBlendOut, g_kartAnimJumpWeight);
    } else if (this->hitDir == 4) {
        SetAnimState(this, KARTANIM_PICK_JUMP, 0, 1, g_kartAnimJumpSpeed, g_kartAnimJumpBlendIn, g_kartAnimJumpBlendOut, g_kartAnimJumpWeight);
    } else {
        SetAnimState(this, KARTANIM_ITEM_JUMP, 0, 1, g_kartAnimJumpSpeed, g_kartAnimJumpBlendIn, g_kartAnimJumpBlendOut, g_kartAnimJumpWeight);
    }
    return 1;
}

typedef unsigned char u8;
typedef int s32;
#include "game/types/Quat.h"
#include "game/types/HSD_JObj.h"
struct ItemEffectBus;
struct KartHelper;

int KartDriver::ReactFront() {
    if (this->animLoop == 0) {
        return 0;
    }
    if (this->currentState != KARTANIM_HANDLE) {
        return 0;
    }
    if (this->currentItemId == ITEM_ONARA) {
        return 0;
    }
    SetAnimState(this, KARTANIM_HIT_R, 0, 1, g_kartAnimHitRSpeed, g_kartAnimHitRBlendIn, g_kartAnimHitRBlendOut, g_kartAnimHitRWeight);
    return 1;
}
int KartDriver::ReactSide() {
    if (this->animLoop == 0) {
        return 0;
    }
    if (this->currentState != KARTANIM_HANDLE) {
        return 0;
    }
    if (this->currentItemId == ITEM_ONARA) {
        return 0;
    }
    SetAnimState(this, KARTANIM_HIT_L, 0, 1, g_kartAnimHitLSpeed, g_kartAnimHitLBlendIn, g_kartAnimHitLBlendOut, g_kartAnimHitLWeight);
    return 1;
}
int KartDriver::ReactRear() {
    if (this->animLoop == 0) {
        return 0;
    }
    if (this->currentItemId == ITEM_ONARA) {
        return 0;
    }
    SetAnimState(this, KARTANIM_DAMAGE, 0, 1, g_kartAnimDamageSpeed, g_kartAnimDamageBlendIn, g_kartAnimDamageBlendOut, g_kartAnimDamageWeight);
    return 1;
}

struct HSD_JObj;
float (*KartDriver_GetJointByIdx(KartDriver *driver, int idx))[4];
typedef float Mtx[3][4];
static inline float (*KartDriver_GetRootMtx(KartDriver *self))[4] {
    if (self->model == 0 || self->driver == 0) {
        return 0;
    }
    return self->model->GetJObjLocalMatrix();
}
void KartDriver::GetJointPosition(int idx, Vec *out) {
    float(*mtx)[4];
    if (idx == -1) {
        mtx = KartDriver_GetRootMtx(this);
    } else {
        mtx = KartDriver_GetJointByIdx(this, idx);
    }
    out->x = mtx[0][3];
    out->y = mtx[1][3];
    out->z = mtx[2][3];
}

#include "game/types/mtx_fns.h"
void KartDriver::GetJointMatrixTransposed(int idx, float out[4][4]) {
    float(*m)[4] = KartDriver_GetJointByIdx(this, idx);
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
static inline float (*JointMatrix(HSD_JObj *jobj))[4] {
    return jobj == 0 ? 0 : HSD_JObjGetMtxPtr(jobj);
}

float (*KartDriver_GetJointByIdx(KartDriver *driver, int idx))[4] {
    if (idx == 0) {
        return JointMatrix(driver->wheel[0]);
    }
    if (idx == 1) {
        return JointMatrix(driver->wheel[1]);
    }
    if (idx == 2) {
        return JointMatrix(driver->wheel[2]);
    }
    if (idx == 3) {
        return JointMatrix(driver->wheel[3]);
    }
    if (idx == 4) {
        return JointMatrix(driver->ground[0]);
    }
    if (idx == 5) {
        return JointMatrix(driver->ground[1]);
    }
    if (idx == 6) {
        return JointMatrix(driver->ground[2]);
    }
    if (idx == 7) {
        return JointMatrix(driver->ground[3]);
    }
    if (idx == 8) {
        return JointMatrix(driver->engine);
    }
    if (idx == 9) {
        return JointMatrix(driver->body);
    }
    if (idx == 12) {
        return JointMatrix(driver->handNull);
    }
    if (idx == 13) {
        return JointMatrix(driver->teresa);
    }
    if (idx == 14) {
        return JointMatrix(driver->info);
    }
    if (idx == 15) {
        return JointMatrix(driver->head);
    }
    if (idx == 16 && driver->fireJoint != 0) {
        return JointMatrix(driver->fireJoint);
    }
    if (idx == 10) {
        return JointMatrix(driver->mufflerL);
    }
    if (idx == 11) {
        return JointMatrix(driver->mufflerR);
    }
    return 0;
}

float *KartDriver::GetKartRootMtx() {
    if (model == 0 || driver == 0) {
        return 0;
    }
    return model->GetJObjLocalMatrix()[0];
}

static inline int HSD_JObjMtxIsDirty_i(HSD_JObj *jobj) {
    unsigned char result;
    if (!jobj) {
        __assert("jobj.h", 0x25d, "jobj");
    }
    result = 0;
    if (!(jobj->flags & JOBJ_USER_DEFINED_MTX) && (jobj->flags & JOBJ_MTX_DIRTY)) {
        result = 1;
    }
    return result;
}
static inline void HSD_JObjSetTranslateY(HSD_JObj *jobj, float y) {
    if (!jobj) {
        __assert("jobj.h", 0x3c6, "jobj");
    }
    jobj->translate.y = y;
    if (!(jobj->flags & JOBJ_MTX_INDEPEND_SRT)) {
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

static inline void HSD_JObjSetRotationY(HSD_JObj *jobj, float y) {
    if (!jobj) {
        __assert("jobj.h", 0x2b8, "jobj");
    }
    if (jobj->flags & JOBJ_USE_QUATERNION) {
        __assert("jobj.h", 0x2b9, sJObjNoQuatAssert);
    }
    jobj->rotate.y = y;
    if (!(jobj->flags & JOBJ_MTX_INDEPEND_SRT)) {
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

static inline void HSD_JObjSetScaleUniform(HSD_JObj *jobj, float s) {
    if (!jobj) {
        __assert("jobj.h", 0x316, "jobj");
    }
    jobj->scale.x = s;
    jobj->scale.y = s;
    jobj->scale.z = s;
    if (!(jobj->flags & JOBJ_MTX_INDEPEND_SRT)) {
        if (jobj != 0 && !HSD_JObjMtxIsDirty(jobj)) {
            HSD_JObjSetMtxDirtySub(jobj);
        }
    }
}
int KartDriver::SetUniformScale_4Wheels(float s) {
    if (model == 0 || driver == 0) {
        return 0;
    }
    if (wheel[0] != 0) {
        HSD_JObjSetScaleUniform(wheel[0], s);
    }
    if (wheel[1] != 0) {
        HSD_JObjSetScaleUniform(wheel[1], s);
    }
    if (wheel[2] != 0) {
        HSD_JObjSetScaleUniform(wheel[2], s);
    }
    if (wheel[3] != 0) {
        HSD_JObjSetScaleUniform(wheel[3], s);
    }
    return 1;
}

int KartDriver::TriggerSlotC3Action(float value) {
    if (this->model == 0 || this->driver == 0) {
        return 0;
    }
    if (this->tireFX != 0) {
        this->tireFX->AddYaw(value);
    }
    return 1;
}

int KartDriver::AddTirePitch(float value) {
    if (this->model == 0 || this->driver == 0) {
        return 0;
    }
    if (this->tireFX != 0) {
        this->tireFX->AddPitch(value);
    }
    return 1;
}

int KartDriver::AddTireSpin(float value) {
    if (this->model == 0 || this->driver == 0) {
        return 0;
    }
    if (this->tireFX != 0) {
        this->tireFX->AddSpinBoth(value);
    }
    return 1;
}

int KartDriver::SetTireYaw(float value) {
    if (this->model == 0 || this->driver == 0) {
        return 0;
    }
    if (this->tireFX != 0) {
        this->tireFX->SetYaw(value);
    }
    return 1;
}

static inline void HSD_JObjSetRotationZ(HSD_JObj *jobj, float z) {
    if (!jobj) {
        __assert("jobj.h", 0x2cc, "jobj");
    }
    if (jobj->flags & JOBJ_USE_QUATERNION) {
        __assert("jobj.h", 0x2cd, sJObjNoQuatAssert);
    }
    jobj->rotate.z = z;
    if (!(jobj->flags & JOBJ_MTX_INDEPEND_SRT)) {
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

int KartDriver::SetRightTireStage(int value) {
    if (model == 0 || driver == 0) {
        return 0;
    }
    if (tireFX != 0) {
        tireFX->SetRightStage(value);
    }
    return 1;
}

int KartDriver::SetLeftTireStage(int value) {
    if (model == 0 || driver == 0) {
        return 0;
    }
    if (tireFX != 0) {
        tireFX->SetLeftStage(value);
    }
    return 1;
}

int KartDriver::SetTiresVisible(int value) {
    if (model == 0 || driver == 0) {
        return 0;
    }
    if (tireFX != 0) {
        tireFX->SetVisibleAll4Wheels(value);
    }
    return 1;
}

clNormal3D *KartDriver::GetJObjRootIfReady() {
    clNormal3D *root = model;
    if (root == 0 || driver == 0) {
        return 0;
    }
    return root;
}

#include "game/ItemEffectBusPrivate.h"
#include "game/Cull_SphereInFrustum.h"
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
    GetCourseScene3D()->GetEyePosition(&camPos);
    this->model->GetJObjPositionVec(&pos);
    dist = PSVECSquareDistance(&pos, &camPos);
    if (dist >= 2560000.0f) {
        return 1;
    }
    if (!Cull_SphereInFrustum(&pos, 11.0f)) {
        return 1;
    }
    if (!IsRaceStarted()) {
        if (mode == KART_RENDER_ALL || mode == KART_RENDER_KART_AND_DRIVER || mode == KART_RENDER_KART) {
            this->model->RenderJObjTree(7);
            if (this->tireFX != 0) {
                this->tireFX->ApplyAndRender();
            }
        }
    } else if (this->lodFar != 0 && dist >= 78400.0f) {
        if (mode == KART_RENDER_ALL || mode == KART_RENDER_KART_AND_DRIVER || mode == KART_RENDER_KART) {
            this->lodFar->BindMatrixSource(this->matrixSource, 0);
            this->lodFar->DriveAnimMatrix();
            this->lodFar->RenderJObjTree(7);
        }
    } else if (this->lodMid != 0 && dist >= 40000.0f) {
        if (mode == KART_RENDER_ALL || mode == KART_RENDER_KART_AND_DRIVER || mode == KART_RENDER_KART) {
            this->lodMid->BindMatrixSource(this->matrixSource, 0);
            this->lodMid->DriveAnimMatrix();
            this->lodMid->RenderJObjTree(7);
        }
    } else {
        if (mode == KART_RENDER_ALL || mode == KART_RENDER_KART_AND_DRIVER || mode == KART_RENDER_KART) {
            this->model->RenderJObjTree(7);
        }
        if (mode == KART_RENDER_ALL || mode == KART_RENDER_TIRES) {
            if (this->tireFX != 0) {
                this->tireFX->ApplyAndRender();
            }
        }
    }
    if (mode == KART_RENDER_ALL || mode == KART_RENDER_KART_AND_DRIVER || mode == KART_RENDER_DRIVER) {
        this->driver->RenderJObjTree(7);
        if (this->accessory != 0 && this->showAccessory != 0) {
            this->accessory->RenderJObjTree(7);
        }
        if (this->ponytailJoint != 0 && this->ponytail != 0) {
            this->ponytail->RenderJObjTree(7);
        }
        if (this->fAllDisp != 0) {
            ((clFAllDisp *)this->fAllDisp)->Update();
        }
        if (this->mslDisp != 0) {
            this->mslDisp->Draw();
        }
    }
    return 1;
}

} /* extern "C" */

extern "C"{
int KartDriver_Render_p26(KartDriver *driver, int mode, int context); /* link name of KartDriver::Render (tools/extab_user_renames.json): the target also passes context in r5, which the member call does not */
}
#include "game/types/ScopedTimer.h"
void KartDriver::RenderTimed(int mode, int context) {
    ScopedTimer timer(23);
    KartDriver_Render_p26(this, mode, context);
}

extern "C"{
/* _p27/_p28 below: both are defined in this merged unit; called by their own
 * names the compiler would inline them, which the original separate TUs
 * could not. tools/extab_user_renames.json links them to the real symbols. */
void KartDriver_SetEulerY_4Joints_LastMirrored_p27(KartDriver *, float);
}
/* ScopedTimer: the class of the KartDriver_RenderTimed section (one weak destructor per unit) */
int KartDriver::ItemStateMachine(int input, float steering, float spin) {
    float neutralFrame;
    if (!this->model || !this->driver) return 0;
    if (this->visible == 0) return 0;
    if (this->visible > 0) --this->visible;
    if (this->noItemsClearPending == 1) {
        this->noItemsClearPending = 0;
        this->noItems = 0;
    }
    ItemUseStats *stats = this->itemStats;
    stats->used = 0;
    stats->equipped = 0;
    C_MTXTrans(this->matrix, 0.0f, 0.0f, 0.0f);
    C_MTXConcat(this->matrixSource, this->matrix, this->matrix);
    this->model->DriveAnimMatrix();
    if (this->steering > steering) {
        if ((this->steering -= g_kartSteerStep) < steering) this->steering = steering;
    } else {
        if ((this->steering += g_kartSteerStep) > steering) this->steering = steering;
    }
    this->steering = steering;
    if (this->smoothSteering > steering) {
        if ((this->smoothSteering -= g_kartSteerStep) < steering) this->smoothSteering = steering;
    } else {
        if ((this->smoothSteering += g_kartSteerStep) > steering) this->smoothSteering = steering;
    }
    if (-0.26f < this->smoothSteering && this->smoothSteering < 0.26f) {
        if (this->turnBlend < 0.0f) {
            if ((this->turnBlend += 0.045f) > 0.0f) this->turnBlend = 0.0f;
        } else if (this->turnBlend > 0.0f) {
            if ((this->turnBlend -= 0.045f) < 0.0f) this->turnBlend = 0.0f;
        }
    } else if (this->smoothSteering < 0.0f) {
        float limit = -1.0f;
        float value = this->turnBlend - 0.045f;
        this->turnBlend = value;
        if (value < limit) this->turnBlend = -1.0f;
    } else {
        float step = 0.045f;
        float value = this->turnBlend + step;
        this->turnBlend = value;
        if (value > 1.0f) this->turnBlend = 1.0f;
    }
    neutralFrame = 30.0f * (2.0f - (1.0f + this->turnBlend));
    if (!this->freezeAnim) {
        if (this->currentState == KARTANIM_WIN || this->currentState == KARTANIM_LOSES) {
            clNormal3D *anim = this->parts[this->currentState];
            ScopedTimer timer(24);
            this->animation->DriveAnimAndSkin(this->animFrame, 0.0f, anim);
            { this->driver->BlendOrCopyTimed(this->animation->GetRootJObj(), this->driver->GetRootJObj(), 0.0f, 0); };
            float end;
            if (this->currentState == KARTANIM_WIN)
                end = GetCharacterDataEntry(this->chara)->winAnimEnd;
            else
                end = GetCharacterDataEntry(this->chara)->placedAnimEnd;
            if ((this->animFrame += this->dt) >= end) this->animFrame = 0.0f;
        } else if (this->currentState == KARTANIM_ITEM_HANDLE) {
            ScopedTimer timer(24);
            this->animation->DriveAnimAndSkin(neutralFrame, 0.0f, this->parts[this->hitDir]);
            if (this->localPlayer) {
                this->other->DriveAnimAndSkin(-1.0f, 0.0f, this->parts[0]);
                { this->driver->BlendOrCopyTimed(this->other->GetRootJObj(), this->animation->GetRootJObj(), this->returnBlend, this->driver->GetRootJObj()); };
            } else {
                { this->driver->BlendOrCopyTimed(this->animation->GetRootJObj(), this->driver->GetRootJObj(), 0.0f, 0); };
            };
            if ((this->returnBlend += this->speed) >= 1.0f) {
                this->currentState = 0;
                this->animLoop = 1;
            }
        } else if (this->currentState != KARTANIM_HANDLE) {
            if (this->currentState != KARTANIM_NONE && this->animFrame < this->frameEnd) {
                ScopedTimer timer(24);
                this->animation->DriveAnimAndSkin(this->animFrame, 0.0f, this->parts[this->currentState]);
                this->animFrame += this->dt;
                if (this->stateBlend < 1.0f) {
                    ScopedTimer blendTimer(24);
                    if (this->localPlayer) {
                        this->other->DriveAnimAndSkin(-1.0f, 0.0f, this->parts[this->previousState]);
                        { this->driver->BlendOrCopyTimed(this->other->GetRootJObj(), this->animation->GetRootJObj(), this->stateBlend, this->driver->GetRootJObj()); };
                    } else {
                        { this->driver->BlendOrCopyTimed(this->animation->GetRootJObj(), this->driver->GetRootJObj(), 0.0f, 0); };
                    };
                    this->stateBlend += this->blendStep;
                } else {
                    ScopedTimer copyTimer(24);
                    this->parts[this->currentState]->Exec();
                    this->other->DriveAnimAndSkin(this->animFrame, 0.0f, this->parts[this->currentState]);
                    { this->driver->BlendOrCopyTimed(this->other->GetRootJObj(), this->driver->GetRootJObj(), 0.0f, 0); };
                }
            } else {
                ScopedTimer timer(24);
                this->animation->DriveAnimAndSkin(neutralFrame, 0.0f, this->parts[this->turnBank + this->hitDir]);
                if (this->localPlayer) {
                    this->other->DriveAnimAndSkin(-1.0f, 0.0f, this->parts[this->currentState]);
                    { this->driver->BlendOrCopyTimed(this->other->GetRootJObj(), this->animation->GetRootJObj(), this->returnBlend, this->driver->GetRootJObj()); };
                } else {
                    { this->driver->BlendOrCopyTimed(this->animation->GetRootJObj(), this->driver->GetRootJObj(), 0.0f, 0); };
                };
                this->returnBlend += this->speed;
                if (this->returnBlend >= 1.0f) {
                    this->currentState = 0;
                    this->animLoop = 1;
                }
            }
        } else {
            if (-0.26f < this->turnBlend && this->turnBlend < 0.26f && -0.26f < steering && steering < 0.26f) {
                this->turnBank = 5;
                if ((this->animFrame += this->animStep) > 60.0f) this->animFrame = 0.0f;
                ScopedTimer timer(24);
                this->animation->DriveAnimAndSkin(this->animFrame, 0.0f, this->parts[5 + this->hitDir]);
                if (this->turnTransition < 1.0f) {
                    ScopedTimer blendTimer(24);
                    if (this->localPlayer) {
                        this->other->DriveAnimAndSkin(-1.0f, 0.0f, this->parts[this->hitDir]);
                        { this->driver->BlendOrCopyTimed(this->other->GetRootJObj(), this->animation->GetRootJObj(), this->turnTransition, this->driver->GetRootJObj()); };
                    } else {
                        { this->driver->BlendOrCopyTimed(this->animation->GetRootJObj(), this->driver->GetRootJObj(), 0.0f, 0); };
                    };
                    float step = 0.1f;
                    float value = this->turnTransition + step;
                    this->turnTransition = value;
                    if (value >= 1.0f) this->turnTransition = 1.0f;
                } else {
                    ScopedTimer copyTimer(24);
                    { this->driver->BlendOrCopyTimed(this->animation->GetRootJObj(), this->driver->GetRootJObj(), 0.0f, 0); };
                }
            } else if (0.9f < this->turnBlend) {
                this->turnBank = 10;
                if ((this->animFrame += this->animStep) > 60.0f) this->animFrame = 0.0f;
                ScopedTimer timer(24);
                this->animation->DriveAnimAndSkin(this->animFrame, 0.0f, this->parts[10 + this->hitDir]);
                if (this->turnTransition < 1.0f) {
                    ScopedTimer blendTimer(24);
                    if (this->localPlayer) {
                        this->other->DriveAnimAndSkin(-1.0f, 0.0f, this->parts[this->hitDir]);
                        { this->driver->BlendOrCopyTimed(this->other->GetRootJObj(), this->animation->GetRootJObj(), this->turnTransition, this->driver->GetRootJObj()); };
                    } else {
                        { this->driver->BlendOrCopyTimed(this->animation->GetRootJObj(), this->driver->GetRootJObj(), 0.0f, 0); };
                    };
                    float step = 0.1f;
                    float value = this->turnTransition + step;
                    this->turnTransition = value;
                    if (value >= 1.0f) this->turnTransition = 1.0f;
                } else {
                    ScopedTimer copyTimer(24);
                    { this->driver->BlendOrCopyTimed(this->animation->GetRootJObj(), this->driver->GetRootJObj(), 0.0f, 0); };
                }
            } else if (this->turnBlend < (-0.9f)) {
                this->turnBank = 15;
                if ((this->animFrame += this->animStep) > 60.0f) this->animFrame = 0.0f;
                ScopedTimer timer(24);
                this->animation->DriveAnimAndSkin(this->animFrame, 0.0f, this->parts[15 + this->hitDir]);
                if (this->turnTransition < 1.0f) {
                    ScopedTimer blendTimer(24);
                    if (this->localPlayer) {
                        this->other->DriveAnimAndSkin(-1.0f, 0.0f, this->parts[this->hitDir]);
                        { this->driver->BlendOrCopyTimed(this->other->GetRootJObj(), this->animation->GetRootJObj(), this->turnTransition, this->driver->GetRootJObj()); };
                    } else {
                        { this->driver->BlendOrCopyTimed(this->animation->GetRootJObj(), this->driver->GetRootJObj(), 0.0f, 0); };
                    };
                    float step = 0.1f;
                    float value = this->turnTransition + step;
                    this->turnTransition = value;
                    if (value >= 1.0f) this->turnTransition = 1.0f;
                } else {
                    ScopedTimer copyTimer(24);
                    { this->driver->BlendOrCopyTimed(this->animation->GetRootJObj(), this->driver->GetRootJObj(), 0.0f, 0); };
                }
            } else {
                ScopedTimer timer(24);
                this->animation->DriveAnimAndSkin(neutralFrame, 0.0f, this->parts[this->hitDir]);
                if (this->turnTransition > 0.0f) {
                    ScopedTimer blendTimer(24);
                    if (this->localPlayer) {
                        this->other->DriveAnimAndSkin(-1.0f, 0.0f, this->parts[this->turnBank + this->hitDir]);
                        { this->driver->BlendOrCopyTimed(this->other->GetRootJObj(), this->animation->GetRootJObj(), 1.0f - this->turnTransition, this->driver->GetRootJObj()); };
                    } else {
                        { this->driver->BlendOrCopyTimed(this->animation->GetRootJObj(), this->driver->GetRootJObj(), 0.0f, 0); };
                    };
                    float value = this->turnTransition - 0.1f;
                    this->turnTransition = value;
                    if (value <= 0.0f) {
                        this->turnTransition = 0.0f;
                        this->turnBank = 0;
                    }
                } else {
                    ScopedTimer copyTimer(24);
                    { this->driver->BlendOrCopyTimed(this->animation->GetRootJObj(), this->driver->GetRootJObj(), 0.0f, 0); };
                }
            }
        }
    }
    if (this->positionJoint) {
        const float(*matrix)[4];
        if (!this->positionJoint)
            matrix = 0;
        else
            matrix = HSD_JObjGetMtxPtr(this->positionJoint);
        this->driver->SetAnimBinding((float(*)[4])matrix, 0);
    }
    this->driver->DriveAnimMatrix();
    if (this->lastFace != this->face) {
        if (this->face == 2) {
            if (this->handGoo) this->driver->HideJObj(this->handGoo, JOBJ_HIDDEN);
            if (this->handPa) this->driver->HideJObj(this->handPa, JOBJ_HIDDEN);
            if (this->handFinJoint) this->driver->ShowJObj(this->handFinJoint, JOBJ_HIDDEN);
        } else if (this->face == 1) {
            if (this->handGoo) this->driver->HideJObj(this->handGoo, JOBJ_HIDDEN);
            if (this->handPa) this->driver->ShowJObj(this->handPa, JOBJ_HIDDEN);
            if (this->handFinJoint) this->driver->HideJObj(this->handFinJoint, JOBJ_HIDDEN);
        } else {
            if (this->handGoo) this->driver->ShowJObj(this->handGoo, JOBJ_HIDDEN);
            if (this->handPa) this->driver->HideJObj(this->handPa, JOBJ_HIDDEN);
            if (this->handFinJoint) this->driver->HideJObj(this->handFinJoint, JOBJ_HIDDEN);
        }
        this->lastFace = this->face;
    }
    if (this->currentState != KARTANIM_WIN && this->currentState != KARTANIM_LOSES && this->hitDir == 0) this->face = 0;
    this->swayPhase += 98.67f;
    float swayY = this->sway * LUT_Sin12Bit(this->swayPhase);
    swayY = 0.2f * swayY;
    steering = swayY + this->engineRestY;
    HSD_JObjSetTranslateY(this->engine, steering);
    swayY = this->sway * LUT_Sin12Bit(this->swayPhase);
    swayY = 0.08f * swayY;
    steering = swayY + this->bodyRestY;
    HSD_JObjSetTranslateY(this->body, steering);
    if (this->model && this->driver && this->tireFX) this->tireFX->AddSpinBoth(spin);
    KartDriver_SetEulerY_4Joints_LastMirrored_p27(this, 0.6f * this->steering);
    signed char itemType = ItemClass_LookupBounded(this->currentItemId)->targetPick;
    if (this->currentItemId == ITEM_BANANA_HOU_2)
        itemType = ITEMTARGET_RANGED;
    else if (this->currentItemId == ITEM_DOKU_BANANA_HOU_2)
        itemType = ITEMTARGET_RANGED;
    else if (this->currentItemId == ITEM_KINOKO_HOU_2)
        itemType = ITEMTARGET_RANGED;
    if (this->effectState) RearTargetPicker_PickNearest(this->effectState);
    if (this->currentItemId >= 0 && itemType == ITEMTARGET_RANGED && this->effectState) {
        if (!RearTargetPicker_GetTarget(this->effectState)) {
            this->homingMarker->SetTarget(0);
            this->homingMarker->Start();
        } else if (RearTargetPicker_GetTarget(this->effectState)->repeat <= 1) {
            KartDriver *target = RearTargetPicker_GetTarget(this->effectState)->kart;
            if (target == (KartDriver *)-1) {
                this->homingMarker->SetTarget(0);
                this->homingMarker->Stop();
            } else {
                this->homingMarker->SetTarget(target);
                this->homingMarker->Start();
            }
        }
    }
    if (this->throwBack == 1)
        CleanupItem(6);
    else if (this->currentItemId == ITEM_KLAXON)
        HandleStar(input);
    else if (this->currentState == KARTANIM_BIYOYONPUNCH && this->currentItemId == ITEM_BIYOYON_PUNCH)
        HandleShell();
    else if (this->currentState == KARTANIM_ITEM_EAT && this->currentItemId == ITEM_NINNIKU)
        CleanupItem(5);
    else if (this->currentState == KARTANIM_FART_ATTACK && this->currentItemId == ITEM_ONARA)
        CleanupItem(5);
    else if (this->currentState == KARTANIM_BIYOYONPUNCH && this->currentItemId == ITEM_PRINCESS_DRINK)
        CleanupItem(5);
    else if (this->currentState == KARTANIM_BIYOYONPUNCH && this->currentItemId == ITEM_NIKU)
        CleanupItem(5);
    else if (this->currentState == KARTANIM_FART_ATTACK && this->currentItemId == ITEM_HONOO_NO_MOTO)
        TickTrailingFx();
    else if (this->currentState == KARTANIM_BIYOYONPUNCH && this->currentItemId == ITEM_TARU)
        CleanupItem(5);
    else if (this->currentState == KARTANIM_FART_ATTACK && this->currentItemId == ITEM_OISII_BANANA)
        CleanupItem(5);
    else if (this->currentState == 0x30 && this->currentItemId == ITEM_CONGA)
        TickStunStateMachine();
    else if (this->currentState == KARTANIM_BIYOYONPUNCH && this->currentItemId == ITEM_MONSTER_ESA)
        CleanupItem(5);
    else if (this->currentState == KARTANIM_BIYOYONPUNCH && this->currentItemId == ITEM_BERO)
        TickEffectStage_a();
    else if (this->currentState == KARTANIM_ITEM_ATTACK)
        CleanupItem(5);
    else if (this->currentState == KARTANIM_ITEM_B_ATTACK)
        CleanupItem(6);
    else if (this->currentState == KARTANIM_ABSORPTION)
        CleanupItem(3);
    else if (this->currentState == KARTANIM_TURBO_LV1)
        CleanupItem(5);
    else if (this->currentState == KARTANIM_HAMMER)
        TickEffectStage_b();
    for (int i = 0; i < 10; ++i) {
        if (this->seSlots[i]->IsActive() == 1) this->seSlots[i]->FrameUpdate();
    }
    if (this->shadow) {
        if (!(this->itemBus->mask & 0x8000000000ULL) &&
            (!this->localPlayer || !g_finalLapCoinJumpEnabled)) {
            this->shadow->BindMatrixSource(this->matrixSource, 0);
        } else {
            Mtx matrix;
            PSMTXCopy(this->matrixSource, matrix);
            matrix[1][3] += 100000.0f;
            this->shadow->SetAnimBinding(matrix, 0);
        }
        this->shadow->DriveAnimMatrix();
    }
    if (this->barJoint) {
        this->bouncePhase += 10.0f;
        double bounce = __fabs(4.5f * LUT_Sin12Bit(this->bouncePhase));
        steering = (float)bounce;
        HSD_JObj *joint = this->barJoint;
        if (!joint) __assert("jobj.h", 0x2A4, "jobj");
        if (joint->flags & JOBJ_USE_QUATERNION) __assert("jobj.h", 0x2A5, sJObjNoQuatAssert);
        joint->rotate.x = (float)(0.017453292519943295 * steering);
        if (!(joint->flags & JOBJ_MTX_INDEPEND_SRT) && joint && !HSD_JObjMtxIsDirty(joint)) HSD_JObjSetMtxDirtySub(joint);
    }
    if (this->propellerJoint) this->baseRotZ += 0.1f;
    if (this->ponytailJoint && this->ponytail) {
        if ((int)this->ponytail->GetAnimFrame() % 30 == 0) {
            int frame = 0;
            float speed = PSVECMag((Vec *)&this->velocity);
            if (speed > 0.6f)
                frame = 90;
            else if (speed > 0.4f)
                frame = 60;
            else if (speed > 0.2f)
                frame = 30;
            this->ponytail->StartAnim((float)frame, 1.0f, (float)(frame + 30));
        }
        this->ponytail->SetAnimBinding(HSD_JObjGetMtxPtr(this->ponytailJoint), 0);
        this->ponytail->Exec();
        this->ponytail->DriveAnimMatrix();
    }
    UpdateEquipped();
    if (this->wallHitTimer != 0) --this->wallHitTimer;
    if (this->fAllDisp) ((clFAllDisp *)this->fAllDisp)->Draw();
    if (this->mslDisp) {
        if (this->mslDisp->flag == 1) {
            float(*matrix)[4];
            if (!this->model || !this->driver)
                matrix = 0;
            else
                matrix = this->model->GetJObjLocalMatrix();
            Vec forward;
            forward.x = matrix[0][0];
            forward.y = 0.0f;
            forward.z = matrix[2][0];
            float(*view)[4] = GetCourseScene3D()->GetViewMatrix_Cached();
            PSVECNormalize(&forward, &forward);
            Vec camera;
            camera.x = view[0][2];
            camera.y = 0.0f;
            camera.z = -view[2][2];
            PSVECNormalize(&camera, &camera);
            float dot = PSVECDotProduct(&camera, &forward);
            if (dot > 0.25f) dot = 0.25f;
            if (dot < (-0.25f)) dot = -0.25f;
            clMslDisp *overlay = this->mslDisp;
            overlay->x = (float)((int)(560.0f * dot) + 310);
            overlay->y = (float)((int)(120.0f * (float)__fabs(dot)) + 180);
        }
        this->mslDisp->Update();
    }
    if (this->rubDispId != -1) this->rubDisp->Update();
    if (this->rubStar) this->rubStar->Update();
    return 1;
}


/* ScopedTimer: the class of the KartDriver_RenderTimed section (one weak destructor per unit) */
int KartDriver::ItemStateMachine_Timed(int input, float steering, float spin) {
    ScopedTimer timer(22);
    return ItemStateMachine(input, steering, spin);
}


#include "game/types/KartDriver.h"
#include "game/types/KartModelFiles.h"
#include "game/types/CharacterData.h"
extern "C" {
extern const char *g_jointNameInfo,*g_jointNameHandNull,*g_jointNameHandGoo,*g_jointNameHandPa,*g_jointNameHead;
#include "game/BootDispatcher.h"
int RaceContextSlot_AllocDriver(void *,int,int,void*,KartDriver*,int); /* game/RaceContext.h takes float (*)[3][4]; KartDriver::matrixSource and Object_BindMatrixSource here are float (*)[4] */
#include "game/shadow.h"
#include "game/types/clShadow.h"
}
int KartDriver::InitModels(int id, int characterId, float (*matrix)[4], int slot, int unused, int mode) {
    int heap = HeapStats_DumpForTag("driver", 0);
    KartModelFiles *model = GetKartModelNameEntry(characterId, mode);
    CharacterData *character = GetCharacterDataEntry(characterId);
    this->slot = id;
    this->chara = characterId;
    this->model = new clNormal3D((const char *)model->full, 0);
    this->driver = new clNormal3D((const char *)character->driver_model, 0);
    this->animation = new clNormal3D((const char *)character->bone_model, 0);
    this->other = new clNormal3D((const char *)character->bone_b_model, 0);
    this->rank = slot;
    this->raceSlot = slot;
    if (!this->model || !this->driver || !this->animation || !this->other) return 0;
    RaceSlot_SetDriverPtr(this->raceSlot, this);
    if ((int)(unsigned long)this->raceSlot == g_kartStartSlot)
        this->localPlayer = 1;
    else
        this->localPlayer = 0;
    this->matrixSource = matrix;
    this->contextSlot = RaceContextSlot_AllocDriver(GetRaceContextPtr(), id, characterId, matrix, this, slot);
    this->model->BindMatrixSource(matrix, 0);
    this->driver->BindMatrixSource(matrix, 0);
    this->driver->DriveAnimAndSkin(0.0f, 1.0f, 0);
    for (int i = 0; i < 49; ++i) {
        if (i == 0)
            this->parts[i] = new clNormal3D((const char *)character->anims[i], 0);
        else
            this->parts[i] = 0;
    }
    this->freezeAnim = 1;
    this->animation->DriveAnimAndSkin(30.0f, 0.0f, this->parts[0]);
    this->driver->BlendOrCopyTimed(this->animation->GetRootJObj(), this->driver->GetRootJObj(), 0.0f, 0);
    HeapStats_DumpForTag("model", heap);
    this->wheel[0] = this->model->ResolveJointByName(mario_cart_tire_fl_joint[characterId]);
    this->wheel[1] = this->model->ResolveJointByName(mario_cart_tire_fr_joint[characterId]);
    this->wheel[2] = this->model->ResolveJointByName(mario_cart_tire_rl_joint[characterId]);
    this->wheel[3] = this->model->ResolveJointByName(mario_cart_tire_rr_joint[characterId]);
    this->ground[0] = this->model->ResolveJointByName(mario_cart_ground_fl_joint[characterId]);
    this->ground[1] = this->model->ResolveJointByName(mario_cart_ground_fr_joint[characterId]);
    this->ground[2] = this->model->ResolveJointByName(mario_cart_ground_rl_joint[characterId]);
    this->ground[3] = this->model->ResolveJointByName(mario_cart_ground_rr_joint[characterId]);
    this->engine = this->model->ResolveJointByName(mario_cart_engine_joint[characterId]);
    this->body = this->model->ResolveJointByName(mario_cart_body_joint[characterId]);
    this->mufflerL = this->model->ResolveJointByName(mario_cart_muffler_l_joint[characterId]);
    this->mufflerR = this->model->ResolveJointByName(mario_cart_muffler_r_joint[characterId]);
    this->teresa = this->model->ResolveJointByName(mario_cart_teresa_null_joint[characterId]);
    this->info = this->driver->ResolveJointByName(mario_cart_info_null_joint[characterId]);
    this->head = this->driver->ResolveJointByName(chara_mario_head_null_joint[characterId]);
    this->handNull = this->driver->ResolveJointByName(chara_mario_r_hand_null_joint[characterId]);
    this->handFinJoint = 0;
    this->fireJoint = 0;
    this->positionJoint = 0;
    this->suspensionJoint = 0;
    this->propellerJoint = 0;
    this->baseRotZ = 0.0f;
    this->wingJoint = 0;
    this->barJoint = 0;
    this->bouncePhase = 0.0f;
    if (this->chara == CHARA_MAMETCH) {
        this->handGoo = 0;
        this->handPa = 0;
        this->headHappyJoint = this->driver->ResolveJointByName(sMametchiHappyHeadJoint);
        this->headNormalJoint = this->driver->ResolveJointByName(sMametchiNormalHeadJoint);
        this->headSadJoint = this->driver->ResolveJointByName(sMametchiSadHeadJoint);
    } else {
        this->handGoo = this->driver->ResolveJointByName(chara_mario_hand_goo_joint[characterId]);
        this->handPa = this->driver->ResolveJointByName(chara_mario_hand_pa_joint[characterId]);
        this->headHappyJoint = 0;
        this->headNormalJoint = 0;
        this->headSadJoint = 0;
    }
    this->itemBus = (struct ItemEffectBus *)new EffectBus(this);
    if (mode == 2 || mode == 3)
        this->positionJoint = this->model->ResolveJointByName(mario_cart_position_joint[characterId]);
    else
        this->positionJoint = 0;
    if (this->chara == CHARA_WALUIGI) {
        if (mode == 2 || mode == 3)
            this->suspensionJoint = this->model->ResolveJointByName(sWaluigiSuspensionJoint);
        else
            this->suspensionJoint = 0;
    } else
        this->suspensionJoint = 0;
    if (this->chara == CHARA_BLINKY) {
        if (mode == 2 || mode == 3) {
            this->propellerJoint = this->model->ResolveJointByName(sMonsterKartPropellerJoint);
            this->wingJoint = this->model->ResolveJointByName(sMonsterKartWingJoint);
        } else {
            this->wingJoint = 0;
            this->propellerJoint = 0;
        }
    } else {
        this->wingJoint = 0;
        this->propellerJoint = 0;
    }
    this->baseRotZ = 0.0f;
    if (this->chara == CHARA_MAMETCH) {
        if (mode == 2 || mode == 3)
            this->barJoint = this->model->ResolveJointByName(sMametchiKartBarJoint);
        else
            this->barJoint = 0;
    } else
        this->barJoint = 0;
    this->bouncePhase = 0.0f;
    if (this->chara == CHARA_PEACH) {
        this->ponytailJoint = this->driver->ResolveJointByName("chara_peach_pony_null_joint");
        this->ponytail = new clNormal3D("peach_pony.dat", 0);
        this->ponytail->SetAnimLoop(0.0f, 0, 1.0f, 0.0f, 30.0f);
    } else {
        this->ponytailJoint = 0;
        this->ponytail = 0;
    }
    if (this->headHappyJoint) this->driver->HideJObj(this->headHappyJoint, JOBJ_HIDDEN);
    if (this->headNormalJoint) this->driver->ShowJObj(this->headNormalJoint, JOBJ_HIDDEN);
    if (this->headSadJoint) this->driver->HideJObj(this->headSadJoint, JOBJ_HIDDEN);
    this->engineRestY = KartDriver_GetJointByIdx(this, 8)[1][3];
    this->bodyRestY = KartDriver_GetJointByIdx(this, 9)[1][3];
    this->sway = 1.0f;
    this->swayPhase = 0.0f;
    if (g_raceCamera) {
        this->shadow = new clNormal3D(mario_shadow_dat[characterId], 0);
        clShadow *camera = g_raceCamera;
        camera->AddObject(this->shadow->GetRootJObj());
    } else
        this->shadow = 0;
    this->accessory = 0;
    this->fAllDisp = 0;
    this->mslDisp = 0;
    this->tireFX = new KartTireFX(characterId, mode, this->wheel[0], this->wheel[1], this->wheel[2], this->wheel[3]);
    if (this->tireFX) this->tireFX->SetVisibleAll4Wheels(0);
    this->effectState = 0;
    this->itemStats = new ItemUseStats(this);
    this->rubDisp = 0;
    this->rubStar = 0;
    this->rubDispId = -1;
    return 1;
}

static inline clNormal3D *LoadNormal(const char **resource) { return new clNormal3D((const char *)*resource,0); }
static inline void BlendRoots(KartDriver *self, HSD_JObj *to) {
    self->driver->BlendOrCopyTimed(self->animation->GetRootJObj(), to, 0.0f, 0);
}
int KartDriver::InitFull(int id,int characterId,float (*matrix)[4],int slot,int a22C,int mode) {
    VoiceSystem_BindKartDriver(slot,id,characterId,this);
    int special=-1;
    if (g_cupId==CUP_RB_CHALLENGE && id==6) { characterId=CHARA_MARIO; special=(g_roundIndex>=4) ? 1 : 0; }
    int heap=HeapStats_DumpForTag("driver",0);
    KartModelFiles *model;
    CharacterData *character;
    if (special>=0) {
        model=GetKartModelNameEntry(characterId,1);
        character=&s_specialCharacterEntries[special];
    } else {
        model=GetKartModelNameEntry(characterId,mode);
        character=GetCharacterDataEntry(characterId);
    }
    this->slot=id;
    this->chara=characterId;
    this->model=new clNormal3D((const char *)model->full,0);
    this->driver=new clNormal3D((const char *)character->driver_model,0);
    this->animation=new clNormal3D((const char *)character->bone_model,0);
    this->other=new clNormal3D((const char *)character->bone_b_model,0);
    this->homingMarker=new HomingMarker(this);
    this->a22C=a22C;
    this->rank=slot;
    this->raceSlot=slot;
    this->lapSegment=0;
    if (!this->model || !this->driver || !this->animation || !this->other) return 0;
    if (mode==2 || mode==3) { this->lodMid=0; this->lodFar=0; }
    else { this->lodMid=new clNormal3D((const char *)model->mid,0); this->lodFar=new clNormal3D((const char *)model->low,0); }
    RaceSlot_SetDriverPtr(this->raceSlot,this);
    if ((int)(unsigned long)this->raceSlot==g_kartStartSlot) this->localPlayer=1; else this->localPlayer=0;
    this->matrixSource=matrix;
    this->contextSlot=RaceContextSlot_AllocDriver(GetRaceContextPtr(),id,characterId,matrix,this,slot);
    this->model->BindMatrixSource(matrix, 0);
    this->driver->BindMatrixSource(matrix, 0);
    this->driver->DriveAnimAndSkin(0.0f, 1.0f, 0);
    for (int i=0;i<49;++i) {
        if (g_cupId!=CUP_WC_CHALLENGE) {
            if (character->anims[i]) this->parts[i]=new clNormal3D((const char *)character->anims[i],0);
            else this->parts[i]=0;
        } else {
            if (i==0) this->parts[i]=new clNormal3D(mario_b_handle_dat[characterId][0],0);
            else if (i==5) this->parts[i]=new clNormal3D(mario_b_handle_dat[characterId][1],0);
            else if (i==10) this->parts[i]=new clNormal3D(mario_b_handle_dat[characterId][2],0);
            else if (i==15) this->parts[i]=new clNormal3D(mario_b_handle_dat[characterId][3],0);
            else if (character->anims[i]) this->parts[i]=new clNormal3D((const char *)character->anims[i],0);
            else this->parts[i]=0;
        }
    }
    this->animation->DriveAnimAndSkin(30.0f, 0.0f, this->parts[0]);
    BlendRoots(this,this->driver->GetRootJObj());
    HeapStats_DumpForTag("model",heap);
    this->wheel[0]=this->model->ResolveJointByName(mario_cart_tire_fl_joint[characterId]);
    this->wheel[1]=this->model->ResolveJointByName(mario_cart_tire_fr_joint[characterId]);
    this->wheel[2]=this->model->ResolveJointByName(mario_cart_tire_rl_joint[characterId]);
    this->wheel[3]=this->model->ResolveJointByName(mario_cart_tire_rr_joint[characterId]);
    this->ground[0]=this->model->ResolveJointByName(mario_cart_ground_fl_joint[characterId]);
    this->ground[1]=this->model->ResolveJointByName(mario_cart_ground_fr_joint[characterId]);
    this->ground[2]=this->model->ResolveJointByName(mario_cart_ground_rl_joint[characterId]);
    this->ground[3]=this->model->ResolveJointByName(mario_cart_ground_rr_joint[characterId]);
    this->engine=this->model->ResolveJointByName(mario_cart_engine_joint[characterId]);
    this->body=this->model->ResolveJointByName(mario_cart_body_joint[characterId]);
    this->mufflerL=this->model->ResolveJointByName(mario_cart_muffler_l_joint[characterId]);
    this->mufflerR=this->model->ResolveJointByName(mario_cart_muffler_r_joint[characterId]);
    this->teresa=this->model->ResolveJointByName(mario_cart_teresa_null_joint[characterId]);
    if (special>=0) {
        this->info=this->driver->ResolveJointByName(g_jointNameInfo);
        this->head=this->driver->ResolveJointByName(g_jointNameHead);
        this->handNull=this->driver->ResolveJointByName(g_jointNameHandNull);
        this->handFinJoint=0;
        this->handGoo=this->driver->ResolveJointByName(g_jointNameHandGoo);
        this->handPa=this->driver->ResolveJointByName(g_jointNameHandPa);
        this->fireJoint=0;
        this->headHappyJoint=0;
        this->headNormalJoint=0;
        this->headSadJoint=0;
    } else {
        this->info=this->driver->ResolveJointByName(mario_cart_info_null_joint[characterId]);
        this->head=this->driver->ResolveJointByName(chara_mario_head_null_joint[characterId]);
        this->handNull=this->driver->ResolveJointByName(chara_mario_r_hand_null_joint[characterId]);
        this->handFinJoint=this->driver->ResolveJointByName(chara_mario_hand_fin_joint[characterId]);
        if (this->chara==CHARA_BOWSER) this->fireJoint=this->driver->ResolveJointByName("chara_koopa_fire_null_joint");
        else this->fireJoint=0;
        if (this->chara==CHARA_MAMETCH) {
            this->handGoo=0;
            this->handPa=0;
            this->headHappyJoint=this->driver->ResolveJointByName(sMametchiHappyHeadJoint);
            this->headNormalJoint=this->driver->ResolveJointByName(sMametchiNormalHeadJoint);
            this->headSadJoint=this->driver->ResolveJointByName(sMametchiSadHeadJoint);
        } else {
            this->handGoo=this->driver->ResolveJointByName(chara_mario_hand_goo_joint[characterId]);
            this->handPa=this->driver->ResolveJointByName(chara_mario_hand_pa_joint[characterId]);
            this->headHappyJoint=0;
            this->headNormalJoint=0;
            this->headSadJoint=0;
        }
    }
    this->itemBus=(struct ItemEffectBus *)new EffectBus(this);
    if (mode==2 || mode==3) this->positionJoint=this->model->ResolveJointByName(mario_cart_position_joint[characterId]);
    else this->positionJoint=0;
    if (this->chara==CHARA_WALUIGI) {
        if (mode==2 || mode==3) this->suspensionJoint=this->model->ResolveJointByName(sWaluigiSuspensionJoint);
        else this->suspensionJoint=0;
    } else this->suspensionJoint=0;
    if (this->chara==CHARA_BLINKY) {
        if (mode==2 || mode==3) {
            this->propellerJoint=this->model->ResolveJointByName(sMonsterKartPropellerJoint);
            this->wingJoint=this->model->ResolveJointByName(sMonsterKartWingJoint);
        } else { this->wingJoint=0; this->propellerJoint=0; }
    } else { this->wingJoint=0; this->propellerJoint=0; }
    this->baseRotZ=0.0f;
    if (this->chara==CHARA_MAMETCH) {
        if (mode==2 || mode==3) this->barJoint=this->model->ResolveJointByName(sMametchiKartBarJoint);
        else this->barJoint=0;
    } else this->barJoint=0;
    this->bouncePhase=0.0f;
    if (this->chara==CHARA_PEACH) {
        this->ponytailJoint=this->driver->ResolveJointByName("chara_peach_pony_null_joint");
        this->ponytail=new clNormal3D("peach_pony.dat",0);
        this->ponytail->SetAnimLoop(0.0f, 0, 1.0f, 0.0f, 30.0f);
    } else { this->ponytailJoint=0; this->ponytail=0; }
    if (this->headHappyJoint) this->driver->HideJObj(this->headHappyJoint, JOBJ_HIDDEN);
    if (this->headNormalJoint) this->driver->ShowJObj(this->headNormalJoint, JOBJ_HIDDEN);
    if (this->headSadJoint) this->driver->HideJObj(this->headSadJoint, JOBJ_HIDDEN);
    this->engineRestY=KartDriver_GetJointByIdx(this, 8)[1][3];
    this->bodyRestY=KartDriver_GetJointByIdx(this, 9)[1][3];
    this->sway=1.0f;
    this->swayPhase=0.0f;
    if (g_raceCamera) {
        if (mode==2 || mode==3) this->shadow=new clNormal3D(mario_sp_shadow_dat[characterId],0);
        else this->shadow=new clNormal3D(mario_shadow_dat[characterId],0);
        clShadow *camera = g_raceCamera;
        camera->AddObject(this->shadow->GetRootJObj());
    } else this->shadow=0;
    this->accessory=new clNormal3D(sBazookaModelFile,0);
    if (this->accessory) {
        this->showAccessory=0;
        this->equipTimer=0;
        this->bazookaItemJoint=this->accessory->ResolveJointByName(sBazookaItemJoint);
        this->bazookaBananaJoint=this->accessory->ResolveJointByName(sBazookaBananaJoint);
        this->bazookaPoisonBananaJoint=this->accessory->ResolveJointByName(sBazookaPoisonBananaJoint);
        this->bazookaDashMushroomJoint=this->accessory->ResolveJointByName(sBazookaDashMushroomJoint);
        this->bazookaKillerJoint=this->accessory->ResolveJointByName(sBazookaKillerJoint);
    }
    if (this->localPlayer==1) {
        this->fAllDisp=(struct KartHelper *)new HUD28();
        this->mslDisp=new clMslDisp();
        HUD28 *h28=(HUD28 *)this->fAllDisp;
        if (h28) { h28->x=390.0f; h28->y=350.0f; }
        clMslDisp *h16=this->mslDisp;
        if (h16) { h16->x=310.0f; h16->y=180.0f; }
    } else { this->fAllDisp=0; this->mslDisp=0; }
    this->tireFX=new KartTireFX(characterId,mode,this->wheel[0],this->wheel[1],this->wheel[2],this->wheel[3]);
    if (this->tireFX) this->tireFX->SetVisibleAll4Wheels(0);
    this->effectState=new RearTargetPicker(this);
    this->itemStats=new ItemUseStats(this);
    if (this->localPlayer!=0) { this->rubDisp=new clRubDisp(); this->rubStar=new clRubStar(); }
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

}

inline void KartDriver::DetachModel()
{
    clShadow *camera = g_raceCamera;
    if (camera != 0 && shadow != 0) {
        camera->DeleteObject(shadow->GetRootJObj());
    }
}


KartDriver::~KartDriver()
{
    int i;

    DetachModel();
    delete lodFar;
    delete lodMid;
    delete model;
    delete driver;
    delete animation;
    delete other;
    delete homingMarker;
    delete itemBus;
    delete shadow;
    delete tireFX;
    delete effectState;
    delete ponytail;
    delete itemStats;
    delete fAllDisp;
    delete mslDisp;
    delete rubDisp;
    delete rubStar;
    for (i = 0; i < 10; i++) {
        delete seSlots[i];
    }
    for (i = 0; i < 49; i++) {
        delete parts[i];
    }
    delete accessory;
    accessory = 0;
    RaceSlot_SetDriverPtr((int)(unsigned long)raceSlot, 0);
}

/* ---- KartDriver::Init (0x80045B50) ---- */
/* Clears the members; both constructors below run it first. */
#include "game/types/size_t.h"
#include "game/types/operator_new.h"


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
    for (int i = 0; i < 4; i++) wheel[i] = 0;
    for (int i = 0; i < 4; i++) ground[i] = 0;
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
    itemKind = ITEMTARGET_NONE;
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

/* The two constructors (full and empty). The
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

/* The item-use counters (was ItemUseStats.c after this file: its .data, the
 * two switch tables of the inline category steps, starts four-byte aligned
 * right behind this file's .data). */
extern "C" ItemClassRow *GetItemDataEntry_Bounded(int id)
{
    return ItemClass_LookupBounded(id);
}

void ItemUseStats::Decrement(int category)
{
    DecrementCategory(category);
}

void ItemUseStats::Increment(int category)
{
    IncrementCategory(category);
}

int ItemUseStats::GetEquippedItemId()
{
    if (equipped == 1) {
        return itemId;
    }
    return -1;
}

int ItemUseStats::GetUsedItemId()
{
    if (used == 1) {
        return itemId;
    }
    return -1;
}

int ItemUseStats::GetCountBanana()
{
    return banana;
}

int ItemUseStats::GetCountCat7_9()
{
    return cat7_9;
}

int ItemUseStats::GetCountShell()
{
    return shell;
}

int ItemUseStats::GetCountCat5_6_8()
{
    return cat5_6_8;
}

void ItemUseStats::DecrementForItem(int itemId)
{
    DecrementCategory(ItemClass_LookupBounded(itemId)->category);
}

void ItemUseStats::RegisterUse()
{
    used = 1;
    IncrementCategory(ItemClass_LookupBounded(itemId)->category);
}

#include "game/types/c_region.h"
#include "game/WarpZoneQuery.h"
#include "game/GameIds.h"
#include "game/Mtx_TransposeToMtx44.h"
#include "game/MathLib.h"
#pragma cplusplus on
#include "game/voice/RaceVoice.h"
#include "game/types/clHitReaction.h"
#include "game/types/ItemObject.h"
#include "game/types/DrawEffect.h"
#include "game/ItemModelTables.h"
#include "game/types/RaceContextSlot.h"
#include "game/types/KartDriver.h"
#pragma cplusplus reset
#include "game/types/ItemKindDef.h"
/* The shared speed curve table opens the unit's .rodata (0x8032D9C8); the
 * file is built with read-only strings (-rostr). */
#include "game/speed_curves.h"
C_REGION_BEGIN
/* ==== the item hit registry (0x800d8840, formerly ItemHitRegistry.c) ====
 * The items currently registered against a kart, with per-kind counters:
 * g_itemHitRegistry (.bss, 64 entries), g_itemHitTotal and the counters of
 * kinds 0x46/0x82, 0x62 and 0x69 (.sbss). The unit's constant tables stand
 * in front of it: the registry searches g_itemHitKinds, and a const object
 * used before its definition would go to .data. */
#include "game/types/Vec.h"
#include "game/types/Float3.h"
#include "game/types/HitItem.h"

/* The three wall probes of the homing steer: how far ahead, and to which
 * side (in units of 45 degrees). ASSUMED helper: the two tables are local
 * initialisers (each loaded by its own address, created ahead of
 * Item_HomingScanAndSteer and in this order) that are copied inside the
 * probe loop into locals declared in the other order; an inline function
 * that hands both out is the smallest source that gives all three. */
static inline void ItemHoming_GetProbeTables(Float3 *distances, Float3 *factors)
{
    Float3 d = { { 15.0f, 15.0f, 50.0f } };
    Float3 f = { { 0.0f, 1.0f, -1.0f } };
    *distances = d;
    *factors = f;
}
/* Start values of GabyouItem_BuildOrUpdateAttachTransform (0x8032DDDC,
 * 0x8032DDE8: ahead of the hit table in .rodata, so defined up here). */
static const Vec s_gabyouAttachPos = { 0.0f, 0.0f, 0.0f };
static const Vec s_gabyouAttachRot = { 0.0f, 0.0f, 0.0f };
static const Vec s_hitPropagateOffset = { 0.0f, 5.0f, 0.0f };
/* The item kinds that register hits (the registry below looks a kind
 * up here), 0x8032DE00. */
const ItemKindDef g_itemHitKinds[24] = {
    { 45, 1, 1, 2, 3, 1 },
    { 50, 1, 1, 2, 3, -1 },
    { 51, 1, 1, 2, 3, -1 },
    { 52, 1, 1, 2, 3, -1 },
    { 53, 1, 1, 2, 3, -1 },
    { 54, 1, 1, 2, 3, -1 },
    { 59, 1, 1, 3, -1, -1 },
    { 101, 1, 1, -1, -1, -1 },
    { 102, 1, 1, -1, -1, -1 },
    { 103, 1, 1, -1, -1, -1 },
    { 67, 1, 1, 2, 2, -1 },
    { 68, 1, 1, 2, 2, -1 },
    { 70, 3, 1, 1, 3, -1 },
    { 74, 1, 1, 2, 4, -1 },
    { 76, 1, 1, 2, 2, -1 },
    { 86, 1, 1, 3, 2, -1 },
    { 98, 3, 1, 1, -1, -1 },
    { 105, 5, 1, 1, 2, -1 },
    { 119, 1, 1, 2, 2, -1 },
    { 138, 1, 1, 1, 2, -1 },
    { 144, 1, 1, 1, 2, -1 },
    { 150, 1, 1, 1, 2, -1 },
    { 151, 1, 1, 1, 2, -1 },
    { 43, 1, -1, -1, -1, -1 },
};
typedef struct ItemHitEntry {
    HitItem *item;       /* 0x0 */
    unsigned char flag;  /* 0x4 */
    int kind;            /* 0x8 */
} ItemHitEntry;


ItemHitEntry g_itemHitRegistry[64];

int g_itemHitKind69Count;
int g_itemHitKind62Count;
int g_itemHitKind46Count;
int g_itemHitTotal;

int ItemHitRegistry_RemoveEntry(HitItem *item, int unused, int *outTotal) {
    int i;
    int j;

    if (outTotal != 0) {
        *outTotal = g_itemHitTotal;
    }

    for (i = 0; i < 64; i++) {
        if (g_itemHitRegistry[i].item == item) {
            if (g_itemHitRegistry[i].flag == 0) {
                return 0;
            }
            for (j = i; j < 63; j++) {
                g_itemHitRegistry[j].item = g_itemHitRegistry[j + 1].item;
                g_itemHitRegistry[j].flag = g_itemHitRegistry[j + 1].flag;
                g_itemHitRegistry[j].kind = g_itemHitRegistry[j + 1].kind;
            }
            g_itemHitRegistry[63].item = 0;
            g_itemHitRegistry[63].flag = 0;
            g_itemHitRegistry[63].kind = -1;
            return 1;
        }
    }
    return 1;
}

int ItemHitRegistry_AddEntry(HitItem *item) {
    int i;
    int found;

    found = -1;
    for (i = 0; i < 24; i++) {
        if (item->kind == g_itemHitKinds[i].kind) {
            found = i;
            break;
        }
    }
    if (found < 0) {
        return 0;
    }

    for (i = 0; i < 64; i++) {
        if (g_itemHitRegistry[i].item == item) {
            return 1;
        }
        if (g_itemHitRegistry[i].item == 0) {
            g_itemHitRegistry[i].item = item;
            g_itemHitRegistry[i].flag = 0;
            g_itemHitRegistry[i].kind = item->kind;
            if (item->kind == ITEM_GABYOU || item->kind == ITEM_TRIPLE_GABYOU) {
                g_itemHitKind46Count++;
                if (g_itemHitKind46Count % 3 == 0) {
                    g_itemHitTotal++;
                }
            } else if (item->kind == 0x62) {
                g_itemHitKind62Count++;
                if (g_itemHitKind62Count % 3 == 0) {
                    g_itemHitTotal++;
                }
            } else if (item->kind == ITEM_KANNSYAKU_DAMA) {
                g_itemHitKind69Count++;
                if (g_itemHitKind69Count % 5 == 0) {
                    g_itemHitTotal++;
                }
            } else {
                g_itemHitTotal++;
            }
            return 1;
        }
    }
    return 0;
}

void ItemHitRegistry_PruneStale(void) {
    int i;

    for (i = 0; i < 64; i++) {
        HitItem *it = g_itemHitRegistry[i].item;
        unsigned char stale;

        if (it == 0) {
            continue;
        }
        stale = 1;
        if (it->inUse != 0) {
            if (it->kind == g_itemHitRegistry[i].kind) {
                stale = 0;
            }
        }
        if (g_itemHitTotal > 3 || stale == 1) {
            g_itemHitRegistry[i].flag = 1;
            if (it->kind == ITEM_GABYOU || it->kind == ITEM_TRIPLE_GABYOU) {
                g_itemHitKind46Count--;
                if (g_itemHitKind46Count % 3 == 0) {
                    g_itemHitTotal--;
                }
            } else if (it->kind == 0x62) {
                g_itemHitKind62Count--;
                if (g_itemHitKind62Count % 3 == 0) {
                    g_itemHitTotal--;
                }
            } else if (it->kind == ITEM_KANNSYAKU_DAMA) {
                g_itemHitKind69Count--;
                if (g_itemHitKind69Count % 5 == 0) {
                    g_itemHitTotal--;
                }
            } else {
                g_itemHitTotal--;
            }
            if (stale == 1) {
                g_itemHitRegistry[i].item = 0;
            }
        }
    }
}

void ItemHitRegistry_Reset(void) {
    int i;

    for (i = 0; i < 64; i++) {
        g_itemHitRegistry[i].item = 0;
        g_itemHitRegistry[i].flag = 0;
        g_itemHitRegistry[i].kind = -1;
    }
    g_itemHitTotal = 0;
    g_itemHitKind46Count = 0;
    g_itemHitKind62Count = 0;
    g_itemHitKind69Count = 0;
}

/* 29 TUs merged by tools/merge_tus.py, .text 0x800d8e20..0x800dca70.
 * Each section is the preprocessed original TU. Names keep a _pN suffix only
 * where the parts declare them differently (types defined in several parts,
 * callees with differing prototypes); tools/extab_user_renames.json maps those
 * symbols back. The item hit delivery code (0x800dca70..0x800dd5fc, C++
 * regions) follows; it shares this unit's float pool. The C++ headers come
 * first so the C parts find ItemObject, clHitReaction and the race slots
 * already defined. */
/* ==== game/Item_ComputeBiasedTargetPos.c (0x800d8e20) ==== */
#include "game/types/Vec.h"
#include "game/DrawEffectSpawn.h"
struct DrawEffect;
#include "game/DrawEffectPool.h"
struct VfxSlot;
/* DrawEffectAccess.h declares these, but it also declares
 * FinalLapCoinJump_CheckActiveForObject as unsigned char, against the int
 * view further down in this file. */
extern void VfxSlot_BindResource(struct VfxSlot *slot, int res);
extern void VfxSlot_SetMatrixSourceEnabled(struct VfxSlot *slot, int enabled);
extern void VfxSlot_SetRotationXYZFromVec(struct VfxSlot *slot, const Vec *rot);
extern void VfxSlot_SetRotationXYZ(struct VfxSlot *slot, float x, float y, float z);
#include "game/DbgScene_CopyMatrix3x4Transpose.h"
/* A second name for FinalLapCoinJump_CheckActiveForObject
 * (tools/extab_user_renames.json maps it back). */
extern unsigned char FinalLapCoinJump_CheckActiveForObject_p28(void *driver);
#include "game/KartItem.h"
static inline void DrawEffect_TickTimer(unsigned int *t)
{
    if (*t != 0) {
        (*t)--;
    }
}
void Item_ComputeBiasedTargetPos(Vec *out, const Vec *target, KartDriver *driver)
{
    Vec kartPos;
    Vec d;
    float mag;
    float k;
    Mtx44_GetTranslation_RowMajor(&kartPos, KartDriver_GetKartRootMtx(driver));
    Vec3_Subtract_DestFirst(&d, target, &kartPos);
    mag = Vec3_HorizontalMagnitude(&d);
    switch (driver->chara) {
    case CHARA_MARIO: k = 1.0f; break;
    case CHARA_LUIGI: k = 1.0f; break;
    case CHARA_WARIO: k = 1.1f; break;
    case CHARA_PEACH: k = 1.0f; break;
    case CHARA_BOWSER: k = 1.2f; break;
    case CHARA_TOAD: k = 1.0f; break;
    case CHARA_DK: k = 1.2f; break;
    case CHARA_YOSHI: k = 1.0f; break;
    case CHARA_PACMAN: k = 1.0f; break;
    case CHARA_MSPACMAN: k = 1.0f; break;
    case CHARA_BLINKY: k = 1.0f; break;
    case CHARA_WALUIGI: k = 1.0f; break;
    case CHARA_MAMETCH: k = 1.0f; break;
    default: k = 1.0f; break;
    }
    k = 15.0f * k;
    if (mag) {
        mag = 1.0f / mag;
        Vec3_ScaleXZ(&d, &d, mag * k);
    } else {
        GetSpawnPosition(&d, 0.0f, d.y, k);
    }
    Vec3_Add_DestFirst(out, &kartPos, &d);
}
/* ==== game/Vec3_AddNormalizedXZ.c (0x800d8f6c) ==== */
#include "game/MathInline.h"
void Vec3_AddNormalizedXZ(void *owner, Vec *pos, const Vec *dir)
{
    Vec step;
    float mag;
    if (owner == 0) {
        return;
    }
    mag = Vec3_Magnitude_Wrapper(dir);
    if (!mag) {
        return;
    }
    Vec3_Scale(0.5f * (1.0f / mag), &step, dir);
    step.y = (0.0f);
    Vec3_Add_DestFirst(pos, pos, &step);
}

/* ==== game/Item.c (0x800d8ff0) ==== */
typedef unsigned char u8;
#include "game/clGame.h"
/* ItemAlias.h returns short and clashes with this file's
 * ItemAlias_DestToSource(int, int) view. */
extern int ItemAlias_HitRemapLookup(int srcId);
extern int ItemAlias_DestToSource(int alias, int zero);
extern u8 ItemAliasTable_LookupSlotIndex(u8 source);
void Item_PrepareHitRebound(ItemObject *item, Vec *rebound, Vec *oldPosition,
int *state)
{
    Vec kartPosition;
    int allowed;
    int finalLap;
    if (item == 0) {
        return;
    }
    Mtx44_GetTranslation_RowMajor(
        &kartPosition, KartDriver_GetKartRootMtx(item->common.target));
    Vec3_Subtract_DestFirst(&item->position, &item->position, &item->velocity);
    Vec3_Subtract_DestFirst(&item->position, &item->position, &item->velocity);
    Vec3_Copy(oldPosition, &item->velocity);
    GetSpawnPosition(&item->velocity, (0.0f), (0.0f),
        (0.0f));
    Vec3_Subtract_DestFirst(rebound, &item->position, &kartPosition);
    Vec3_Scale((13.0f) * ((1.0f) / Vec3_Magnitude_Wrapper(rebound)), rebound, rebound);
    if (item->common.target == 0) {
        allowed = 0;
    } else {
        switch (item->common.target->slot) {
        case 0: allowed = 1; break;
        case 1: allowed = 1; break;
        case 2: allowed = 1; break;
        case 3: allowed = 1; break;
        default:
            allowed = 0;
            break;
        }
    }
    if (allowed != 0) {
        *state = 6;
    } else {
        *state = 0;
    }
    if (item->common.target == 0) {
        finalLap = 0;
    } else {
        if (item->common.target == 0) {
            finalLap = 0;
        } else if (item->common.target->effectsEnabled != 0) {
            finalLap = 1;
        } else {
            finalLap = 0;
        }
        if (finalLap != 0) {
            if (g_finalLapCoinJumpEnabled != 0) {
                finalLap = 1;
            } else {
                finalLap = 0;
            }
        } else {
            finalLap = 0;
        }
    }
    if ((u8)finalLap != 0) {
        *state = 0;
    }
}

C_REGION_END
#pragma cplusplus on

extern "C"{
int Item_AdvanceTetherToJoint13(float tetherScale, float yawStep, float pitchStep, ItemObject *item, float *progress)
{
    Vec jointPosition;
    KartDriver *driver;
    int alias;
    clHitReaction *dispatcher;
    if (item == 0) {
        return 1;
    }
    if ((1.0f) == *progress) {
        return 1;
    }
    *progress += (0.02f);
    if ((1.0f) < *progress) {
        *progress = (1.0f);
        item->scale = (0.0f);
        alias = ItemAlias_HitRemapLookup(item->kind);
        driver = item->common.target;
        if (driver != 0 && alias != -1) {
            if (ItemAliasTable_LookupSlotIndex(
                (u8)ItemAlias_DestToSource(alias, 0)) < 0x44) {
                dispatcher = driver->hitReaction;
                dispatcher->GrantItem(alias, 0);
            }
        }
        return 1;
    }
    Mtx44_GetTranslation_RowMajor(
        &jointPosition, KartDriver_GetJointByIdx(item->common.target, 13));
    Vec3_Subtract_DestFirst(&item->velocity, &jointPosition, &item->position);
    Vec3_Scale(*progress, &item->velocity, &item->velocity);
    item->scale = tetherScale * ((1.0f) - *progress);
    item->rotation.x = BuildOrientationFromYaw(item->rotation.x + yawStep);
    item->rotation.y = BuildOrientationFromYaw(item->rotation.y + pitchStep);
    return 0;
}
}


/* ==== game/Item_OrbitAnchorKart.c (0x800d9340) ==== */
#pragma cplusplus off
C_REGION_BEGIN
/* A second name for FinalLapCoinJump_CheckActiveForObject
 * (tools/extab_user_renames.json maps it back). */
extern unsigned char FinalLapCoinJump_CheckActiveForObject_p2(void *driver);
int Item_OrbitAnchorKart(ItemObject *self, Vec *off, void *keep, float dYaw, float dPitch)
{
    ItemObject *anchor;
    int lost;
    if (self == 0) {
        return;
    }
    anchor = self->hitBy;
    if (anchor == 0 || off == 0) {
        lost = 1;
    } else {
        Vec tmp;
        float inner;
        float outer;
        float target;
        float h;
        float len;
        Vec3_Copy(&tmp, &anchor->position);
        h = (5e+01f) * anchor->scale;
        {

            inner = (1e+01f) * anchor->scale * anchor->common.gain;
            outer = (4e+01f) * anchor->scale * anchor->common.gain;
        }
        if (FAbs_FloatAsDouble(h - off->y) < (1.0f)) {
            off->y = h;
        } else if (off->y < h) {
            off->y += (1.0f);
        } else {
            off->y -= (1.0f);
        }
        target = inner + off->y * ((outer - inner) / h);
        len = Vec3_HorizontalMagnitude(off);
        Vec3_ScaleXZ(off, off, (1.0f) / len);
        if (FAbs_FloatAsDouble(target - len) < (0.5f)) {
            if (off && off && off) {
            }
        } else if (len < target) {
            target = len;
            target += (0.5f);
        } else {
            target = len;
            target -= (0.5f);
        }
        Vec3_ScaleXZ(off, off, target);
        Vec2_RotateY(off, off, (0.31415918f));
        if ((int)(unsigned char)anchor->state == 2) {
            lost = 1;
        } else {
            lost = 0;
        }
    }
    if (lost || keep == 0) {
        self->sprite.alpha -= (0.05f);
        if (self->sprite.alpha < 0.0f) {
            self->sprite.alpha = 0.0f;
            return 1;
        }
    }
    Vec3_Add_DestFirst(&self->position, &self->hitBy->position, off);
    self->rotation.x = BuildOrientationFromYaw(self->rotation.x + dYaw);
    self->rotation.y = BuildOrientationFromYaw(self->rotation.y + dPitch);
    return 0;
}

/* ==== game/ItemMotion.c (0x800d957c) ==== */
#include "game/ItemObjectManager.h"
int Item_AdvanceProjectileGravity(ItemObject *item, float *height,
float targetHeight, float heightStep,
float gravity)
{
    Vec nextPosition;
    Vec groundPosition;
    float groundY;
    struct WarpDashMgr *manager;
    float pitch;
    float speed;
    float inverseLength;
    if (item != 0) {
        manager = WarpDashMgr_GetInstance(0);
        if (WarpZone_FindContaining(manager, item->position.x, item->position.y,
            item->position.z) != -1) {
            return 0;
        }
        if (WarpZone_FindContainingOBB(manager, item->position.x, item->position.y,
            item->position.z) != -1) {
            return 0;
        }
        Vec3_Add_DestFirst(&nextPosition, &item->position, &item->velocity);
        groundPosition = nextPosition;
        if (ItemObject_GetGroundTypeAt(&groundPosition, &groundY, 0) != 0) {
            if (*height < targetHeight) {
                *height += heightStep;
                if (targetHeight < *height) {
                    *height = targetHeight;
                }
            } else {
                *height -= heightStep;
                if (*height < targetHeight) {
                    *height = targetHeight;
                }
            }
            nextPosition.y = groundY + *height;
            Vec3_Subtract_DestFirst(&nextPosition, &nextPosition, &item->position);
            pitch = Vec3_ToPitch(&nextPosition);
            if (Vec3_ToPitch(&item->velocity) < pitch) {
                item->velocity.y += gravity;
                if ((0.0f) < item->velocity.y) {
                    item->velocity.y *= (0.8f);
                }
            } else {
                speed = Vec3_Magnitude_Wrapper(&item->velocity);
                inverseLength = (1.0f) / Vec3_Magnitude_Wrapper(&nextPosition);
                Vec3_Scale(inverseLength * speed, &item->velocity, &nextPosition);
            }
            return 1;
        }
        return 0;
    }
    /* No item: the target returns what it was given (r3 untouched), as a
 * function that ends without a return statement does. */
    return (int)item;
}
int Item_AdvanceFallingDrop(ItemObject *item, float clearance, int *landed, float *outGroundY)
{
    Vec groundPosition;
    float groundY;
    struct WarpDashMgr *manager;
    float minimumY;
    if (item != 0) {
        manager = WarpDashMgr_GetInstance(0);
        if (WarpZone_FindContaining(manager, item->position.x, item->position.y,
            item->position.z) != -1) {
            return 0;
        }
        if (WarpZone_FindContainingOBB(manager, item->position.x, item->position.y,
            item->position.z) != -1) {
            return 0;
        }
        groundPosition = item->position;
        if (ItemObject_GetGroundTypeAt(&groundPosition, &groundY, 0) != 0) {
            if (item->position.y + item->velocity.y <
                (minimumY = clearance * item->scale + groundY)) {
                item->position.y = minimumY;
                if (landed != 0) {
                    *landed = 1;
                }
            } else {
                if (landed != 0) {
                    *landed = 0;
                }
            }
            if (outGroundY != 0) {
                *outGroundY = groundY;
            }
            return 1;
        }
        return 0;
    }
    /* No item: the target returns what it was given (r3 untouched), as a
 * function that ends without a return statement does. */
    return (int)item;
}
int Item_AdvanceProjectileSimple(float targetHeight, float heightStep, ItemObject *item, float *height)
{
    Vec nextPosition;
    Vec groundPosition;
    float groundY;
    struct WarpDashMgr *manager;
    float speed;
    float inverseLength;
    if (item == 0) {
        return 0;
    }
    manager = WarpDashMgr_GetInstance(0);
    if (WarpZone_FindContaining(manager, item->position.x, item->position.y,
        item->position.z) != -1) {
        return 0;
    }
    if (WarpZone_FindContainingOBB(manager, item->position.x, item->position.y,
        item->position.z) != -1) {
        return 0;
    }
    Vec3_Add_DestFirst(&nextPosition, &item->position, &item->velocity);
    groundPosition = nextPosition;
    if (ItemObject_GetGroundTypeAt(&groundPosition, &groundY, 0) != 0) {
        if (*height < targetHeight) {
            *height += heightStep;
            if (targetHeight < *height) {
                *height = targetHeight;
            }
        } else {
            *height -= heightStep;
            if (*height < targetHeight) {
                *height = targetHeight;
            }
        }
        nextPosition.y = groundY + *height;
        Vec3_Subtract_DestFirst(&nextPosition, &nextPosition, &item->position);
        speed = Vec3_Magnitude_Wrapper(&item->velocity);
        inverseLength = (1.0f) / Vec3_Magnitude_Wrapper(&nextPosition);
        Vec3_Scale(inverseLength * speed, &item->velocity, &nextPosition);
        return 1;
    }
    return 0;
}
#ifndef __MWERKS__ /* this unit passes the position as the address of its own copy (SoundMgr_PlaySE_Positional.c) */
#define SoundMgr_PlaySE_Positional SoundMgr_PlaySE_Positional_ByAddress
#endif
#define SOUNDMGR_PLAYSE_POS_PTR
#include "game/SoundMgr_SE.h"
/* DrawEffectCallbacks.c reads no second argument (void *unused); this file passes the velocity */
extern void DrawEffect_TrailDot_Spawn(const Vec *position, const Vec *velocity,
signed char effect, const Vec *normal);
extern void Vec3_OrthoProjectThenScaleByLen(Vec *out, const Vec *velocity,
const Vec *normal); /* MathLib.c defines it on Vec3f */
#include "game/ItemObjectManager.h"
void Item_BounceOffWall(float horizontalScale, float verticalVelocity, ItemObject *item, const Vec *normal, unsigned int sound, signed char effect)
{
    Vec soundPosition;
    Vec effectPosition;
    Vec effectVelocity;
    Vec effectNormal;
    Vec incomingVelocity;
    Vec wallNormal;
    float wallYaw;
    float yawDifference;
    if (item == 0) {
        return;
    }
    soundPosition = item->position;
    SoundMgr_PlaySE_Positional(sound, &soundPosition, 0);
    effectNormal = *normal;
    effectVelocity = item->velocity;
    effectPosition = item->position;
    DrawEffect_TrailDot_Spawn(&effectPosition, &effectVelocity, effect,
        &effectNormal);
    wallNormal = *normal;
    incomingVelocity = item->velocity;
    Vec3_OrthoProjectThenScaleByLen(&item->velocity, &incomingVelocity,
        &wallNormal);
    item->velocity.y = verticalVelocity;
    item->velocity.x *= horizontalScale;
    item->velocity.z *= horizontalScale;
    wallYaw = BuildOrientationFromYaw((3.141592f) + Vec3_ToYaw(normal));
    yawDifference = BuildOrientationFromYaw(Vec3_ToYaw(&item->velocity) - wallYaw);
    if ((1.0471973f) < FAbs_FloatAsDouble(yawDifference)) {
        if ((0.0f) < yawDifference) {
            yawDifference = BuildOrientationFromYaw(yawDifference - (1.0471973f));
        } else {
            yawDifference = BuildOrientationFromYaw((1.0471973f) + yawDifference);
        }
        Vec2_RotateY(&item->velocity, &item->velocity, -yawDifference);
    }
}
int Item_CheckWallCollision(ItemObject *item, Vec *outNormal,
Vec *outHitPosition)
{
    Vec nextPosition;
    Vec normal;
    Vec hitPosition;
    Vec rayFrom;
    Vec rayTo;
    Vec incomingVelocity;
    Vec wallNormal;
    if (item == 0) {
        return 0;
    }
    Vec3_Add_DestFirst(&nextPosition, &item->position, &item->velocity);
    rayTo = nextPosition;
    rayFrom = item->position;
    if (ItemObject_RaycastWallStub(&rayFrom, &rayTo, &hitPosition, &normal) != 0) {
        if (item->common.wallResponse != 0) {
            wallNormal = normal;
            incomingVelocity = item->velocity;
            Vec3_OrthoProjectThenScaleByLen(&item->velocity, &incomingVelocity,
                &wallNormal);
            return 0;
        }
        if (outNormal != 0) {
            Vec3_Copy(outNormal, &normal);
        }
        if (outHitPosition != 0) {
            Vec3_Copy(outHitPosition, &hitPosition);
        }
        if (item->kind != ITEM_BLACK_KOURA && item->kind != ITEM_TRIPLE_KURO_KOURA && item->kind != ITEM_JIGEN_BAKUDAN_BIG) {
            Voice_TryEnqueueAnnouncerByPhase(item->common.driver);
        }
        return 1;
    }
    return 0;
}

/* ==== game/Item_DecayVelocityScalar.c (0x800d9d50) ==== */
void Item_DecayVelocityScalar(ItemObject *item, float scalar)
{
    if (item != 0) {
        item->scale = (0.9f) * item->scale + (0.1f) * scalar;
    }
}

/* ==== game/ItemHoming.c (0x800d9d74) ==== */
#include "game/types/Float3.h"
#include "game/RaceContext.h"
static inline float ItemHoming_GetTargetYaw(const Vec *origin, struct KartDriver *driver)
{
    Vec targetPosition;
    Mtx44_GetTranslation_RowMajor(&targetPosition,
        KartDriver_GetKartRootMtx(driver));
    return Vec3_HorizontalYawTo(origin, &targetPosition);
}
static inline void *ItemHoming_FindTarget(Vec *scanOrigin, void *owner, float currentYaw)
{
    void *bestDriver;
    int index;
    struct KartDriver *driver;
    float bestAngle;
    float angle;
    Vec candidatePosition;
    bestDriver = 0;
    index = 0;
    for (; index < 128; index++) {
        RaceContextSlot *slot = RaceContextSlot_GetIfAlive(GetRaceContextPtr(), index);
        if (slot != 0 && ((unsigned int)slot->type <= 3 || slot->type == 6)) {
            driver = slot->ownerKart;
            if (owner == 0 || owner != driver) {
                float distance;
                Mtx44_GetTranslation_RowMajor(&candidatePosition,
                    KartDriver_GetKartRootMtx(driver));
                angle = FAbs_FloatAsDouble(BuildOrientationFromYaw(
                    Vec3_HorizontalYawTo(scanOrigin, &candidatePosition) - currentYaw));
                distance = Vec3_HorizontalDistance(scanOrigin, &candidatePosition);
                if (angle < (0.785398f) && distance < (3e+02f) &&
                    (bestDriver == 0 || angle < bestAngle)) {
                    bestDriver = driver;
                    bestAngle = angle;
                }
            }
        }
    }
    return bestDriver;
}
void Item_HomingScanAndSteer(ItemObject *item, float *yaw, int scanEnabled)
{
    Vec origin;
    Vec avoidTo;
    Vec avoidFrom;
    Vec scanOrigin;
    Vec directTo;
    Vec directFrom;
    Float3 turnFactors;
    Float3 probeDistances;
    Vec avoidNormal;
    Vec avoidHit;
    Vec avoidProbe;
    Vec directNormal;
    Vec directHit;
    Vec directProbe;
    float currentYaw;
    float adjustment;
    if (item == 0) {
        return;
    }
    if (yaw != 0) {
        currentYaw = *yaw;
    } else {
        currentYaw = Vec3_ToYaw(&item->velocity);
    }
    origin = item->position;
    if (item->common.homing != 0) {
        {
            float targetYaw = ItemHoming_GetTargetYaw(&origin, item->common.homing);
            GetSpawnPosition(&directProbe, (0.0f), (0.0f), (15.0f));
            Vec2_RotateY(&directProbe, &directProbe, targetYaw);
            Vec3_Add_DestFirst(&directProbe, &origin, &directProbe);
            directTo = directProbe;
            directFrom = origin;
            if (ItemObject_RaycastWallStub(&directFrom, &directTo,
                &directHit, &directNormal) == 0) {
                adjustment = BuildOrientationFromYaw(targetYaw - currentYaw);
                goto steer;
            }
        }
    } else if (scanEnabled != 0) {
        scanOrigin = origin;
        item->common.homing = (KartDriver *)ItemHoming_FindTarget(&scanOrigin, item->common.driver, currentYaw);
    }
    if (item->common.homing != 0) {
        int index;
        float *probeDistance;
        float *turnFactor;
        probeDistance = probeDistances.value;
        turnFactor = turnFactors.value;
        for (index = 0; index < 3; index++, probeDistance++, turnFactor++) {
            ItemHoming_GetProbeTables(&probeDistances, &turnFactors);
            GetSpawnPosition(&avoidProbe, (0.0f), (0.0f),
                *probeDistance);
            Vec2_RotateY(&avoidProbe, &avoidProbe, BuildOrientationFromYaw(
                (0.017453289f) * ((45.0f) * *turnFactor) + currentYaw));
            Vec3_Add_DestFirst(&avoidProbe, &origin, &avoidProbe);
            avoidTo = avoidProbe;
            avoidFrom = origin;
            if (ItemObject_RaycastWallStub(&avoidFrom, &avoidTo,
                &avoidHit, &avoidNormal) != 0) {
                float relativeYaw;
                currentYaw -= Vec3_ToYaw(&avoidNormal);
                relativeYaw = BuildOrientationFromYaw(currentYaw);
                if ((0.0f) < BuildOrientationFromYaw(currentYaw)) {
                    adjustment = BuildOrientationFromYaw((1.570796f) - relativeYaw);
                } else {
                    adjustment = BuildOrientationFromYaw((-1.570796f) - relativeYaw);
                }
                goto steer;
            }
        }
    }
    adjustment = (0.0f);
steer:
    if (adjustment) {
        Vec2_RotateY(&item->velocity, &item->velocity, adjustment);
        if (yaw != 0) {
            *yaw = Vec3_ToYaw(&item->velocity);
        }
    }
}

/* ==== game/ItemAcceleration.c (0x800da118) ==== */
void Item_AccelClampVelocity(ItemObject *item, float maxSpeed,
float increment)
{
    float speed;
    float nextSpeed;
    float inverseSpeed;
    if (item == 0) {
        return;
    }
    speed = Vec3_Magnitude_Wrapper(&item->velocity);
    nextSpeed = speed + increment;
    if (maxSpeed < nextSpeed) {
        nextSpeed = maxSpeed;
    }
    if ((0.0f) < nextSpeed) {
        if ((0.0f) < speed) {
            inverseSpeed = (1.0f) / speed;
            Vec3_Scale(inverseSpeed * nextSpeed, &item->velocity, &item->velocity);
        } else {
            GetSpawnPosition(&item->velocity, (0.0f), (0.0f),
                nextSpeed);
            Vec2_RotateY(&item->velocity, &item->velocity, item->rotation.y);
        }
    } else {
        GetSpawnPosition(&item->velocity, (0.0f), (0.0f),
            (0.0f));
    }
}

/* ==== game/ItemLaunch.c (0x800da1e4) ==== */
static inline void BendLaunchVelocity(Vec *velocity, Vec position,
float yaw, float length, float bend)
{
    Vec probe;
    float heightA, heightB;
    Vec positionCopy, probeCopy;
    GetSpawnPosition(velocity, (0.0f), (0.0f), length);
    Vec2_RotateY(velocity, velocity, yaw);
    positionCopy = position;
    if (ItemObject_GetGroundTypeAt(&positionCopy, &heightA, 0) != 0) {
        GetSpawnPosition(&probe, (0.0f), (0.0f), (2e+01f));
        Vec2_RotateY(&probe, &probe, yaw);
        Vec3_Add_DestFirst(&probe, &position, &probe);
        probeCopy = probe;
        if (ItemObject_GetGroundTypeAt(&probeCopy, &heightB, 0) != 0) {
            float reciprocal;
            heightA = position.y - heightA;
            probe.y = heightB + heightA;
            Vec3_Subtract_DestFirst(velocity, &probe, &position);
            reciprocal = (1.0f) / Vec3_Magnitude_Wrapper(velocity);
            Vec3_Scale(length * reciprocal, velocity, velocity);
        }
    }
    heightA = Vec3_ToYaw(velocity);
    Vec2_RotateY(velocity, velocity, -heightA);
    Vec2_RotateX(velocity, velocity, bend);
    Vec2_RotateY(velocity, velocity, heightA);
}
static inline void ClampLaunchPosition(ItemObject *self, struct KartDriver *kart, Vec position,
float matrix[4][4], float inverse[4][4])
{
    Vec localPosition;
    Vec transformCopy1;
    Vec transformCopy2;
    Vec3_Copy(&localPosition, &position);
    Mtx_TransposeToMtx44(matrix, KartDriver_GetKartRootMtx(kart));
    Mtx44_Inverse_GaussJordan(inverse, matrix);
    transformCopy1 = localPosition;
    Mtx44_TransformVec3(&localPosition, inverse, &transformCopy1);
    localPosition.x = (0.0f);
    transformCopy2 = localPosition;
    Mtx44_TransformVec3(&self->position, matrix, &transformCopy2);
}
void Item_InitLaunchFromKart(float distance, float bend, ItemObject *self, const Vec *origin)
{
    float inverse[4][4];
    float matrix[4][4];
    Vec jointRelative;
    if (self != 0) {
        self->sprite.alpha = (1.0f);
        self->rotation.y = Vec3_ToYaw(&self->common.dir);
        if (origin != 0) {
            Mtx44_GetTranslation_RowMajor(&jointRelative,
                KartDriver_GetJointByIdx(self->common.driver, 12));
            Vec3_Subtract_DestFirst(&jointRelative, &jointRelative, origin);
            Vec2_RotateY(&jointRelative, &jointRelative, -self->rotation.y);
            if (jointRelative.z < 0.0f)
            jointRelative.z = 0.0f;
            BendLaunchVelocity(&self->velocity, self->position, self->rotation.y,
                distance + jointRelative.z, bend);
        } else {
            BendLaunchVelocity(&self->velocity, self->position, self->rotation.y,
                distance, bend);
        }
        {
            struct KartDriver *kart = self->common.driver;
            ClampLaunchPosition(self, kart, self->position, matrix, inverse);
        }
    }
}

/* ==== game/ItemFlyingRender.c (0x800da63c) ==== */
typedef float Matrix4[4][4];
typedef float Matrix3x4[3][4];
extern void GabyouItem_BuildOrUpdateAttachTransform_p8(Matrix4 out,
void *attachment,
void *driver);
void Item_RenderFlyingFromKart(ItemObject *item, void *attachment,
int mode, float height, float yaw, float scale)
{
    Matrix4 attachmentTransform;
    Matrix4 localTransform;
    if (item == 0) {
        return;
    }
    switch (mode) {
    case 0:
        break;
    case 1:
        item->sprite.alpha += (0.1f);
        if (1.0f < item->sprite.alpha) {
            item->sprite.alpha = 1.0f;
        }
        break;
    }
    item->scale = scale;
    GabyouItem_BuildOrUpdateAttachTransform_p8(attachmentTransform, attachment,
        item->common.driver);
    Matrix4_Identity(localTransform);
    Mtx44_Scale_Uniform(item->scale, localTransform, localTransform);
    Matrix4_PreMultiplyRotY(yaw, localTransform, localTransform);
    Matrix4_PreMultiplyTranslation((0.0f), height * item->scale, (0.0f), localTransform, localTransform);
    Matrix4_Multiply(attachmentTransform, localTransform, attachmentTransform);
    DbgScene_CopyMatrix3x4Transpose(item->sprite.matrix, attachmentTransform);
    Mtx44_GetTranslation_RowMajor(&item->position, item->sprite.matrix);
}

/* ==== game/ItemCharacterRender.c (0x800da740) ==== */
extern void KartDriver_BuildJoint12EulerTransform(SpriteSlot *render,
KartDriver *driver, const Vec *offset, const Vec *euler,
float scale);
void Item_RenderCharacterScaledFromJoint12(ItemObject *item,
Vec offset, Vec euler, int mode, float scale)
{
    Vec offsetCopy;
    Vec eulerCopy;
    float characterScale;
    if (item == 0) {
        return;
    }
    switch (mode) {
    case 0:
        break;
    case 1:
        item->sprite.alpha += (0.1f);
        if (1.0f < item->sprite.alpha) {
            item->sprite.alpha = 1.0f;
        }
        break;
    }
    switch (item->common.driver->chara) {
    case CHARA_MARIO: characterScale = (1.0f); break;
    case CHARA_LUIGI: characterScale = (1.0f); break;
    case CHARA_WARIO: characterScale = (1.0f); break;
    case CHARA_PEACH: characterScale = (1.0f); break;
    case CHARA_BOWSER: characterScale = (1.0f); break;
    case CHARA_TOAD: characterScale = (0.8f); break;
    case CHARA_DK: characterScale = (1.0f); break;
    case CHARA_YOSHI: characterScale = (1.0f); break;
    case CHARA_PACMAN: characterScale = (1.0f); break;
    case CHARA_MSPACMAN: characterScale = (1.0f); break;
    case CHARA_BLINKY: characterScale = (1.0f); break;
    case CHARA_WALUIGI: characterScale = (1.0f); break;
    case CHARA_MAMETCH: characterScale = (1.0f); break;
    default: characterScale = (0.0f); break;
    }
    item->scale = scale * characterScale;
    eulerCopy = euler;
    offsetCopy = offset;
    KartDriver_BuildJoint12EulerTransform(&item->sprite, item->common.driver,
        &offsetCopy, &eulerCopy, item->scale);
    Mtx44_GetTranslation_RowMajor(&item->position, item->sprite.matrix);
}
#ifndef __MWERKS__
/* Entry for the units that pass the two by-value vectors as addresses of
 * their own copies, which is the same call under MWCC (see
 * SoundMgr_PlaySE_Positional.c). */
void Item_RenderCharacterScaledFromJoint12_ByAddress(ItemObject *item, const Vec *offset, const Vec *euler, int mode, float scale)
{
    Item_RenderCharacterScaledFromJoint12(item, *offset, *euler, mode, scale);
}
#endif

/* ==== game/ItemHandheldRender.c (0x800da890) ==== */
void Item_RenderHandheldByCharacter(ItemObject *item,
const Vec *offset, const Vec *rotation,
int mode, float baseScale)
{
    Matrix4 root;
    Matrix4 work;
    Matrix4 local;
    Vec rootPosition;
    Vec jointPosition;
    Vec translation;
    float characterScale;
    float height;
    float renderScale;

    float scale;
    if (item == 0) return;
    switch (item->common.driver->chara) {
    case CHARA_MARIO: characterScale = (1.0f); break;
    case CHARA_LUIGI: characterScale = (1.0f); break;
    case CHARA_WARIO: characterScale = (1.0f); break;
    case CHARA_PEACH: characterScale = (1.0f); break;
    case CHARA_BOWSER: characterScale = (1.0f); break;
    case CHARA_TOAD: characterScale = (0.8f); break;
    case CHARA_DK: characterScale = (1.0f); break;
    case CHARA_YOSHI: characterScale = (1.0f); break;
    case CHARA_PACMAN: characterScale = (1.0f); break;
    case CHARA_MSPACMAN: characterScale = (1.0f); break;
    case CHARA_BLINKY: characterScale = (1.0f); break;
    case CHARA_WALUIGI: characterScale = (1.0f); break;
    case CHARA_MAMETCH: characterScale = (1.0f); break;
    default: characterScale = (0.0f); break;
    }
    scale = baseScale * characterScale;
    switch (mode) {
    case 0: item->scale = scale; break;
    case 1:
        item->sprite.alpha += (0.1f);
        if ((1.0f) < item->sprite.alpha) item->sprite.alpha = (1.0f);
        item->scale = scale;
        break;
    case 2:
        item->scale += scale / (1e+01f);
        if (scale < item->scale) item->scale = scale;
        break;
    }
    Mtx_TransposeToMtx44(root, *(Matrix3x4 *)KartDriver_GetKartRootMtx(item->common.driver));
    Mtx44_GetTranslation_ColMajor(&rootPosition, root);
    Mtx44_GetTranslation_RowMajor(&jointPosition,
        *(Matrix3x4 *)KartDriver_GetJointByIdx(item->common.driver, 12));
    Matrix4_Copy(work, root);
    Matrix4_PreMultiplyTranslation(-rootPosition.x, -rootPosition.y, -rootPosition.z, work, work);
    translation = jointPosition;
    Mtx44_Translate(work, work, &translation);
    Matrix4_Identity(local);
    Matrix4_PreMultiplyRotX(rotation->x, local, local);
    Matrix4_PreMultiplyRotZ(rotation->z, local, local);
    Matrix4_PreMultiplyRotY(rotation->y, local, local);
    switch (item->common.driver->chara) {
    case CHARA_MARIO: height = (0.5f); break;
    case CHARA_LUIGI: height = (0.5f); break;
    case CHARA_WARIO: height = (0.5f); break;
    case CHARA_PEACH: height = (0.3f); break;
    case CHARA_BOWSER: height = (0.3f); break;
    case CHARA_TOAD: height = (0.3f); break;
    case CHARA_DK: height = (0.5f); break;
    case CHARA_YOSHI: height = (0.2f); break;
    case CHARA_PACMAN: height = (0.5f); break;
    case CHARA_MSPACMAN: height = (0.5f); break;
    case CHARA_BLINKY: height = (0.5f); break;
    case CHARA_WALUIGI: height = (0.5f); break;
    case CHARA_MAMETCH: height = (0.5f); break;
    default: height = (0.0f); break;
    }
    renderScale = item->scale;
    Matrix4_PreMultiplyTranslation(offset->x * renderScale, offset->y * renderScale + height, offset->z * renderScale, local, local);
    Matrix4_Multiply(work, local, work);
    Matrix4_Identity(local);
    Mtx44_Scale_Uniform(item->scale, local, local);
    Matrix4_Multiply(work, local, work);
    DbgScene_CopyMatrix3x4Transpose(item->sprite.matrix, work);
    Mtx44_GetTranslation_RowMajor(&item->position, item->sprite.matrix);
}

/* ==== game/GabyouItem.c (0x800dabbc) ==== */
#include "game/types/ItemObject.h"
#include "game/types/ItemWorkCommon.h"
static inline void GabyouItem_Grow(ItemObject *item, float rate)
{
    float maximum = 1.0f;
    item->sprite.alpha += rate;
    if (maximum < item->sprite.alpha) item->sprite.alpha = maximum;
}


void GabyouItem_BuildLocalTransformFromHandJoint(float height, float yaw, float scale, ItemObject *item, int mode)
{
    float root[4][4];
    float local[4][4];
    float adjust[4][4];
    Vec rootPos;
    Vec handPos;
    float factor;
    float offset;
    Vec handPosCopy;
    if (item) {
        switch (mode) {
        case 0: break;
        case 1:
            GabyouItem_Grow(item, 0.1f);
            break;
        }
        switch (item->common.driver->chara) {
        case CHARA_MARIO: factor = (1.0f); break;
        case CHARA_LUIGI: factor = (1.0f); break;
        case CHARA_WARIO: factor = (1.0f); break;
        case CHARA_PEACH: factor = (1.0f); break;
        case CHARA_BOWSER: factor = (1.0f); break;
        case CHARA_TOAD: factor = (0.8f); break;
        case CHARA_DK: factor = (1.0f); break;
        case CHARA_YOSHI: factor = (1.0f); break;
        case CHARA_PACMAN: factor = (1.0f); break;
        case CHARA_MSPACMAN: factor = (1.0f); break;
        case CHARA_BLINKY: factor = (1.0f); break;
        case CHARA_WALUIGI: factor = (1.0f); break;
        case CHARA_MAMETCH: factor = (1.0f); break;
        default: factor = (0.0f); break;
        }
        item->scale = scale * factor;
        Mtx_TransposeToMtx44(root, KartDriver_GetKartRootMtx(item->common.driver));
        Mtx44_GetTranslation_ColMajor(&rootPos, root);
        Mtx44_GetTranslation_RowMajor(&handPos, KartDriver_GetJointByIdx(item->common.driver, 12));
        Matrix4_Copy(local, root);
        Matrix4_PreMultiplyTranslation(-rootPos.x, -rootPos.y, -rootPos.z, local, local);
        handPosCopy = handPos;
        Mtx44_Translate(local, local, &handPosCopy);
        Matrix4_Identity(adjust);
        switch (item->common.driver->chara) {
        case CHARA_MARIO: offset = (0.5f); break;
        case CHARA_LUIGI: offset = (0.5f); break;
        case CHARA_WARIO: offset = (0.5f); break;
        case CHARA_PEACH: offset = (0.3f); break;
        case CHARA_BOWSER: offset = (0.3f); break;
        case CHARA_TOAD: offset = (0.3f); break;
        case CHARA_DK: offset = (0.5f); break;
        case CHARA_YOSHI: offset = (0.2f); break;
        case CHARA_PACMAN: offset = (0.5f); break;
        case CHARA_MSPACMAN: offset = (0.5f); break;
        case CHARA_BLINKY: offset = (0.5f); break;
        case CHARA_WALUIGI: offset = (0.5f); break;
        case CHARA_MAMETCH: offset = (0.5f); break;
        default: offset = (0.0f); break;
        }
        Matrix4_PreMultiplyTranslation((0.0f), height * item->scale + offset, (0.0f), adjust, adjust);
        Matrix4_PreMultiplyRotY(yaw, adjust, adjust);
        Matrix4_Multiply(local, adjust, local);
        Matrix4_Identity(adjust);
        Mtx44_Scale_Uniform(item->scale, adjust, adjust);
        Matrix4_Multiply(local, adjust, local);
        DbgScene_CopyMatrix3x4Transpose(item->sprite.matrix, local);
        Mtx44_GetTranslation_RowMajor(&item->position, item->sprite.matrix);
    }
}


/* ==== game/ItemObject_DecrementCategoryBudget.c (0x800dae88) ==== */
struct ItemUseStats;
void ItemObject_DecrementCategoryBudget(ItemObject *item) {
    if (item != 0) {
        ItemCategoryBudget_Decrement(item->common.driver->itemStats, item->kind);
    }
}

/* ==== game/ItemHitPropagation.c (0x800daebc) ==== */
typedef struct HitMtx44 { float m[4][4]; } HitMtx44;
#include "game/ItemEffectBusPrivate.h"
#include "game/types/HitItem.h"
extern void ItemHit_Dispatch(struct ItemObject *self, signed char kind, Vec *pos, struct KartDriver *kart);
#include "game/ItemEffectBus.h"
static inline unsigned char HitEffect_HasProtected(const ItemEffectBus *effects)
{
    unsigned char result;
    if ((effects->mask & 0x0080000000000000ULL) == 0) {
        result = 0;
    } else {
        result = 1;
    }
    return result;
}
static inline int HitDriver_Classify(const KartDriver *kart)
{
    const ItemEffectBus *effects = kart->itemBus;
    if (HitEffect_HasProtected(effects)) {
        return 2;
    }
    if ((effects->mask & 0x0100000000000000ULL) != 0) {
        return 2;
    }
    if ((effects->mask & 0x40ULL) != 0) {
        return 2;
    }
    if ((effects->mask & 0x400ULL) != 0) {
        return 3;
    }
    if ((effects->mask & 0x80ULL) != 0) {
        return 5;
    }
    return 1;
}
void Item_PropagateHitToAllDrivers(HitItem *item, KartDriver *excluded)
{
    int i;
    for (i = 0; i < 128; i++) {
        RaceContextSlot *slot = RaceContextSlot_GetIfAlive(GetRaceContextPtr(), i);
        KartDriver *driver;
        int classification;
        if (slot == 0) {
            continue;
        }
        if ((unsigned int)slot->type <= 3 || slot->type == 6) {
            driver = slot->ownerKart;
            if (excluded != 0 && excluded == driver) {
                continue;
            }
            classification = HitDriver_Classify((const KartDriver *)driver);
            switch (classification) {
            case 1:
                ItemHit_Dispatch((ItemObject *)item, 0, &item->position, driver);
                break;
            case 2:
                if (driver->itemBus != 0) {
                    ItemEffectBus_OrMask(driver->itemBus, 0x8000000000000000ULL);
                }
                break;
            case 3:
                break;
            default:
                break;
            }
        }
    }
}
void Item_PropagateHitToDriversInRadius(HitItem *item, KartDriver *excluded)
{
    int i;
    KartDriver *driver;
    HitMtx44 matrix;
    Vec position;
    Vec origin;
    float radius;
    if (item == 0) {
        return;
    }
    radius = item->radiusScale * g_itemDescriptorTable[item->kind_01C].radius;
    radius = (5.0f) + radius;
    for (i = 0; i < 128; i++) {
        RaceContextSlot *slot = RaceContextSlot_GetIfAlive(GetRaceContextPtr(), i);
        int classification;
        if (slot == 0) {
            continue;
        }
        if ((unsigned int)slot->type <= 3 || slot->type == 6) {
            driver = slot->ownerKart;
            if (excluded != 0 && excluded == driver) {
                continue;
            }
            Mtx_TransposeToMtx44(matrix.m, KartDriver_GetKartRootMtx(driver));
            position = s_hitPropagateOffset;
            origin = position;
            Mtx44_TransformVec3(&position, matrix.m, &origin);
            if (Vec3_DistanceSqrt(&item->position, &position) < radius) {
                classification = HitDriver_Classify((const KartDriver *)driver);
                switch (classification) {
                case 1:
                    ItemHit_Dispatch((ItemObject *)item, 0, &position, driver);
                    break;
                case 2:
                    if (driver->itemBus != 0) {
                        ItemEffectBus_OrMask(driver->itemBus, 0x8000000000000000ULL);
                    }
                    break;
                case 3:
                    break;
                default:
                    break;
                }
            }
        }
    }
}

/* ==== game/ItemObject_TargetFirstHomingMatch.c (0x800db2b0) ==== */
#include "game/ItemObjectPool.h"
static inline ItemObject *find_homing(ItemObject *self, void *target) {
    int i;
    for (i = 0; i < 0x100; i++) {
        ItemObject *item = &g_itemObjectManager.slots[i];
        if (item->inUse && item->released == 0 && item != self) {
            unsigned char kind = item->kind;
            if ((unsigned char)(kind - ITEM_JIGEN_BAKUDAN_SMALL) <= ITEM_HANDLE_KIN - ITEM_JIGEN_BAKUDAN_SMALL || kind == ITEM_MEMAI_KIN) {
                ItemWorkCommon *homing = &item->common;
                if ((int)(unsigned char)item->state == ITEM_STATE_ACTIVE && homing->target == target &&
                    homing->u00.flag != 0) {
                    return item;
                }
            }
        }
    }
    return 0;
}
void ItemObject_TargetFirstHomingMatch(ItemObject *self, void *target) {
    ItemObject *item = find_homing(self, target);
    if (item != 0) {
        item->common.launch = 1;
    }
}

/* ==== game/ItemGroundExplosion.c (0x800db3c0) ==== */
#include "game/DrawEffectHitFx.h"
#include "game/DrawEffectItemFx.h"
void Item_SpawnGroundExplosionAndFX(ItemObject* self)
{
    float inverseMatrix[4][4];
    Vec origin, transformPosition, soundPosition, secondPosition, firstPosition, probe;
    float secondHeight, firstHeight;
    float yaw;
    DrawEffect *effect;
    int i;
    if (self != 0) {
        self->rotation.y = Vec3_ToYaw(&self->common.dir);
        yaw = self->rotation.y;
        origin = self->position;
        GetSpawnPosition(&self->velocity, (0.0f), (0.0f), (1e+01f));
        Vec2_RotateY(&self->velocity, &self->velocity, yaw);
        firstPosition = origin;
        if (ItemObject_GetGroundTypeAt(&firstPosition, &firstHeight, 0) != 0) {
            GetSpawnPosition(&probe, (0.0f), (0.0f), (2e+01f));
            Vec2_RotateY(&probe, &probe, yaw);
            Vec3_Add_DestFirst(&probe, &origin, &probe);
            secondPosition = probe;
            if (ItemObject_GetGroundTypeAt(&secondPosition, &secondHeight, 0) != 0) {
                firstHeight = origin.y - firstHeight;
                probe.y = secondHeight + firstHeight;
                Vec3_Subtract_DestFirst(&self->velocity, &probe, &origin);
                Vec3_Scale((1e+01f) * ((1.0f) / Vec3_Magnitude_Wrapper(&self->velocity)), &self->velocity, &self->velocity);
            }
        }
        firstHeight = Vec3_ToYaw(&self->velocity);
        Vec2_RotateY(&self->velocity, &self->velocity, -firstHeight);
        Vec2_RotateX(&self->velocity, &self->velocity, (-0.26179934f));
        Vec2_RotateY(&self->velocity, &self->velocity, firstHeight);
        for (i = 0; i < 6; ++i) {
            effect = DrawEffect_SpawnDirect(Effect_ExplosionPiece_Update);
            if (effect != 0) {
                Vec3_Copy(&effect->pos, &self->position);
                GetSpawnPosition(&effect->vel, (0.0f), (0.0f), (1.0f));
                Vec2_RotateX(&effect->vel, &effect->vel,
                    (0.017453289f) * Rand_RangeFloat((-1.8e+02f), (1.8e+02f)));
                Vec2_RotateY(&effect->vel, &effect->vel,
                    (0.017453289f) * Rand_RangeFloat((-1.8e+02f), (1.8e+02f)));
                effect->flags[1] = 1;
                effect->driver = self->common.driver;
                GetSpawnPosition(&effect->offset, (1.0f), (1.0f), (1.0f));
            }
        }
        effect = DrawEffect_SpawnDirect(Effect_KartJoint12_3Stage_Update);
        if (effect != 0) {
            Mtx_TransposeToMtx44(inverseMatrix, KartDriver_GetKartRootMtx(self->common.driver));
            Mtx44_Inverse_GaussJordan(inverseMatrix, inverseMatrix);
            transformPosition = self->position;
            Mtx44_TransformVec3(&effect->offset, inverseMatrix, &transformPosition);
            effect->driver = self->common.driver;
        }
        soundPosition = self->position;
        SoundMgr_PlaySE_Positional(0x62, &soundPosition, 0);
    }
}

/* ==== game/ItemObject_DispatchVtable1C_IfBoundedItem.cpp (0x800db6bc) ==== */
C_REGION_END
#pragma cplusplus on
#include "game/types/KartDriver.h"
extern "C"{
int ItemAlias_DestToSource(int, int);
unsigned char ItemAliasTable_LookupSlotIndex(unsigned char);
void KartDriver_GrantItemIfBounded(KartDriver *kart, int id, unsigned char force) {
    if (kart != 0 && id != -1) {
        if (ItemAliasTable_LookupSlotIndex(ItemAlias_DestToSource(id, 0)) < 0x44) {
            kart->hitReaction->GrantItem(id, force);
        }
    }
}
int KartDriver_CancelItem(KartDriver *kart) {
    if (kart != 0) {
        return kart->hitReaction->CancelItem();
    }
    return -1;
}
}

/* ==== game/ItemTrackedHoming.c (0x800db784) ==== */
#pragma cplusplus off
C_REGION_BEGIN
void Item_ComputeYawRelativeApproach(Vec *out, struct KartDriver *kart,
const Vec *position, const Vec *direction)
{
    Vec approach;
    Vec kartPosition;
    Vec relativePosition;
    float yaw;
    Vec3_Copy(&approach, direction);
    Vec3_Magnitude_Wrapper(&approach);
    yaw = Vec3_ToYaw(&approach);
    Mtx44_GetTranslation_RowMajor(&kartPosition, KartDriver_GetKartRootMtx(kart));
    Vec3_Subtract_DestFirst(&relativePosition, position, direction);
    Vec2_RotateY(&approach, &approach, BuildOrientationFromYaw(
        -yaw + Vec3_HorizontalYawTo(&kartPosition, &relativePosition)));
    Vec3_Scale((0.5f), &approach, &approach);
    Vec3_Copy(out, &approach);
}

/* ==== game/ItemTrackedHomingState.c (0x800db864) ==== */
static inline float ItemTrackedHoming_GetGain(ItemObject *item) { return item->common.gain; }
int Item_AdvanceTrackedHomingState(ItemObject *item, Vec *velocity,
float step)
{
    Vec position;
    float lowSpeed;
    float targetY;
    float lowProduct;
    float highSpeed;
    float desiredSpeed;
    float currentSpeed;
    float nextSpeed;
    if (item == 0 || velocity == 0) {
        return 1;
    }
    Vec3_Copy(&position, &item->position);
    targetY = (5e+01f) * item->scale;
    lowProduct = ItemTrackedHoming_GetGain(item) * ((1e+01f) * item->scale);
    lowSpeed = lowProduct;
    highSpeed = ItemTrackedHoming_GetGain(item) * ((4e+01f) * item->scale);
    if (FAbs_FloatAsDouble(targetY - velocity->y) < step) {
        velocity->y = targetY;
    } else if (velocity->y < targetY) {
        velocity->y += step;
    } else {
        velocity->y -= step;
    }
    desiredSpeed = velocity->y * ((highSpeed - lowSpeed) / targetY) + lowSpeed;
    currentSpeed = Vec3_HorizontalMagnitude(velocity);
    Vec3_ScaleXZ(velocity, velocity, (1.0f) / currentSpeed);
    if (FAbs_FloatAsDouble(desiredSpeed - currentSpeed) < (0.5f) * step) {
        nextSpeed = desiredSpeed;
    } else if (currentSpeed < desiredSpeed) {
        nextSpeed = currentSpeed + (0.5f) * step;
    } else {
        nextSpeed = currentSpeed - (0.5f) * step;
    }
    Vec3_ScaleXZ(velocity, velocity, nextSpeed);
    Vec2_RotateY(velocity, velocity, (0.017453289f) * ((18.0f) * step));
    return item->state == ITEM_STATE_REACT;
}

/* ==== game/ItemGroundProbes.c (0x800dba00) ==== */
float Item_ProbeLateralGroundPitch(const Vec *origin, float yaw,
float distance, float heightAdjustment)
{
    Vec probe;
    Vec firstPosition;
    Vec secondPosition;
    float pitch = 0.0f;
    GetSpawnPosition(&probe, -distance, pitch, pitch);
    Vec2_RotateY(&probe, &probe, yaw);
    Vec3_Add_DestFirst(&probe, &probe, origin);
    firstPosition = probe;
    if (ItemObject_GetGroundTypeAt(&firstPosition, &probe.y, 0) != 0) {
        probe.y += heightAdjustment;
        Vec3_Subtract_DestFirst(&probe, &probe, origin);
        pitch = Vec3_ToPitch(&probe);
    } else {
        GetSpawnPosition(&probe, distance, (0.0f), (0.0f));
        Vec2_RotateY(&probe, &probe, yaw);
        Vec3_Add_DestFirst(&probe, &probe, origin);
        secondPosition = probe;
        if (ItemObject_GetGroundTypeAt(&secondPosition, &probe.y, 0) != 0) {
            probe.y += heightAdjustment;
            Vec3_Subtract_DestFirst(&probe, origin, &probe);
            pitch = Vec3_ToPitch(&probe);
        }
    }
    return pitch;
}
float Item_ProbeForwardGroundPitch(const Vec *origin, float yaw,
float distance, float heightAdjustment)
{
    Vec probe;
    Vec firstPosition;
    Vec secondPosition;
    float pitch = 0.0f;
    GetSpawnPosition(&probe, pitch, pitch, distance);
    Vec2_RotateY(&probe, &probe, yaw);
    Vec3_Add_DestFirst(&probe, &probe, origin);
    firstPosition = probe;
    if (ItemObject_GetGroundTypeAt(&firstPosition, &probe.y, 0) != 0) {
        probe.y += heightAdjustment;
        Vec3_Subtract_DestFirst(&probe, &probe, origin);
        pitch = Vec3_ToPitch(&probe);
    } else {
        GetSpawnPosition(&probe, (0.0f), (0.0f), -distance);
        Vec2_RotateY(&probe, &probe, yaw);
        Vec3_Add_DestFirst(&probe, &probe, origin);
        secondPosition = probe;
        if (ItemObject_GetGroundTypeAt(&secondPosition, &probe.y, 0) != 0) {
            probe.y += heightAdjustment;
            Vec3_Subtract_DestFirst(&probe, origin, &probe);
            pitch = Vec3_ToPitch(&probe);
        }
    }
    return pitch;
}

/* ==== game/Item_BendVelocityByGroundProbe.c (0x800dbd48) ==== */
static inline void BendInYawFrame(Vec *vel, float pitch, float *yaw)
{
    *yaw = Vec3_ToYaw(vel);
    Vec2_RotateY(vel, vel, -*yaw);
    Vec2_RotateX(vel, vel, pitch);
    Vec2_RotateY(vel, vel, *yaw);
}
void Item_BendVelocityByGroundProbe(Vec *vel, const Vec *pos, float yaw, float speed, float pitch)
{
    Vec probe;
    float groundY;
    float probeY;
    Vec posCopy, probeCopy;
    GetSpawnPosition(vel, 0.0f, 0.0f, speed);
    Vec2_RotateY(vel, vel, yaw);
    posCopy = *pos;
    if (ItemObject_GetGroundTypeAt(&posCopy, &groundY, 0)) {
        GetSpawnPosition(&probe, 0.0f, 0.0f, 20.0f);
        Vec2_RotateY(&probe, &probe, yaw);
        Vec3_Add_DestFirst(&probe, pos, &probe);
        probeCopy = probe;
        if (ItemObject_GetGroundTypeAt(&probeCopy, &probeY, 0)) {
            groundY = pos->y - groundY;
            probe.y = probeY + groundY;
            Vec3_Subtract_DestFirst(vel, &probe, pos);
            Vec3_Scale(speed * (1.0f / Vec3_Magnitude_Wrapper(vel)), vel, vel);
        }
    }
    BendInYawFrame(vel, pitch, &groundY);
}

/* ==== game/GabyouItem_BuildOrUpdateAttachTransform.c (0x800dbef8) ==== */
#include "game/types/ItemObject.h"
struct Accessory;
struct ItemUseStats;
struct HSD_JObj;
struct clHitReaction;
struct ItemEffectBus;
struct KartHelper;
struct clNormal3D;
struct TireFX;
struct SpriteSlot;
#include "game/SpriteSlot.h"
static inline float Gabyou_HandHeight(KartDriver *kart)
{
    switch ((unsigned int)kart->chara) {
    case CHARA_MARIO:
        return 0.5f;
    case CHARA_LUIGI:
        return 0.5f;
    case CHARA_WARIO:
        return 0.5f;
    case CHARA_PEACH:
        return 0.3f;
    case CHARA_BOWSER:
        return 0.3f;
    case CHARA_TOAD:
        return 0.3f;
    case CHARA_DK:
        return 0.5f;
    case CHARA_YOSHI:
        return 0.2f;
    case CHARA_PACMAN:
        return 0.5f;
    case CHARA_MSPACMAN:
        return 0.5f;
    case CHARA_BLINKY:
        return 0.5f;
    case CHARA_WALUIGI:
        return 0.5f;
    case CHARA_MAMETCH:
        return 0.5f;
    }
    return 0.0f;
}
static inline float Gabyou_ClassScale(KartDriver *kart)
{
    switch ((unsigned int)kart->chara) {
    case CHARA_MARIO:
        return 1.0f;
    case CHARA_LUIGI:
        return 1.0f;
    case CHARA_WARIO:
        return 1.0f;
    case CHARA_PEACH:
        return 1.0f;
    case CHARA_BOWSER:
        return 1.0f;
    case CHARA_TOAD:
        return 0.8f;
    case CHARA_DK:
        return 1.0f;
    case CHARA_YOSHI:
        return 1.0f;
    case CHARA_PACMAN:
        return 1.0f;
    case CHARA_MSPACMAN:
        return 1.0f;
    case CHARA_BLINKY:
        return 1.0f;
    case CHARA_WALUIGI:
        return 1.0f;
    case CHARA_MAMETCH:
        return 1.0f;
    }
    return 0.0f;
}
void GabyouItem_BuildOrUpdateAttachTransform(float dst[4][4], ItemObject *item, KartDriver *kart)
{
    float m[4][4];
    float root[4][4];
    float mtx[4][4];
    float sm[4][4];
    Vec pos;
    Vec rot;
    Vec rootPos;
    Vec handPos;
    float scale;
    float frame;
    float a;
    float b;
    float t;
    float x;
    Vec posCopy, handPosCopy;
    pos = s_gabyouAttachPos;
    if (kart != 0) {
        Mtx44_GetTranslation_RowMajor(&pos, KartDriver_GetJointByIdx(kart, 0xC));
        pos.y += Gabyou_HandHeight(kart);
    }
    rot = s_gabyouAttachRot;
    if (kart != 0) {
        rot.y = Mtx44_GetYawOfPosZ_Padded(KartDriver_GetKartRootMtx(kart));
    }
    scale = 1.0f;
    if (kart != 0) {
        scale = Gabyou_ClassScale(kart);
    }
    if (item == 0) {
        Matrix4_Identity(m);
        Mtx44_Scale_Uniform(scale, m, m);
        Matrix4_PreMultiplyRotY(rot.y, m, m);
        posCopy = pos;
        Mtx44_Translate(m, m, &posCopy);
        Matrix4_Copy(dst, m);
        return;
    }
    item->scale = scale;
    pos.y += -1.5f * item->scale;
    Vec3_Copy(&item->position, &pos);
    Vec3_Copy(&item->rotation, &rot);
    Mtx_TransposeToMtx44(root, KartDriver_GetKartRootMtx(kart));
    Mtx44_GetTranslation_ColMajor(&rootPos, root);
    Mtx44_GetTranslation_RowMajor(&handPos, KartDriver_GetJointByIdx(kart, 0xC));
    Matrix4_Copy(mtx, root);
    Matrix4_PreMultiplyTranslation(-rootPos.x, -rootPos.y, -rootPos.z, mtx, mtx);
    handPosCopy = handPos;
    Mtx44_Translate(mtx, mtx, &handPosCopy);
    Matrix4_Identity(sm);
    Mtx44_Scale_Uniform(item->scale, sm, sm);
    Matrix4_PreMultiplyTranslation(0.0f, Gabyou_HandHeight(kart), 0.0f, sm, sm);
    Matrix4_Multiply(mtx, sm, mtx);
    DbgScene_CopyMatrix3x4Transpose(item->sprite.matrix, mtx);
    if (kart != 0) {
        frame = kart->animFrame;
        a = 78.0f * (frame / 60.0f);
        x = item->sprite.frame;
        b = a;
        t = x;
        if (39.0f < a) {
            b = a - 39.0f;
        }
        if (39.0f < x) {
            t -= 39.0f;
        }
        if (FAbs_FloatAsDouble(10.0f - t) < 1.3000001f) {
            if (FAbs_FloatAsDouble(b - (1.3000001f + t)) < 1.3000001f) {
                SpriteSlot_SetAnimFrameAndApplyScale(&item->sprite, (unsigned char)item->sprite.anim, a);
                SpriteSlot_SetScale(&item->sprite, 0.0f);
            } else {
                SpriteSlot_SetAnimFrameAndApplyScale(&item->sprite, (unsigned char)item->sprite.anim, 10.0f);
                SpriteSlot_SetScale(&item->sprite, 0.0f);
            }
        } else {
            SpriteSlot_SetScale(&item->sprite, 1.3000001f);
        }
        ((ItemWorkCommon *)item->work)->u14.f = frame;
    }
    item->sprite.animated = 1;
    SpriteSlot_TickAnim(&item->sprite);
    item->sprite.animated = 0;
    JointByName_GetMatrix4x4Transposed(dst, &item->sprite, "gabyou_motion_EX_center_joint");
}

/* ==== game/ItemObject_AllocGabyou.c (0x800dc418) ==== */
extern void ItemObject_NullTick(struct ItemObject *self);
ItemObject *ItemObject_AllocGabyou(void)
{
    ItemObject *e = ItemObject_AllocFromPool(ItemObject_NullTick);
    if (e != 0) {
        SpriteSlot_InitNonLoop(&e->sprite, 0x9C);
        e->sprite.flags = 4;
        SpriteSlot_SetMatrixSourceEnabled_WithReseed(&e->sprite, 1);
        if (e->variant == 0) {
            SpriteSlot_SetAnimFrameAndApplyScale(&e->sprite, 1, 0.0f);
        } else {
            SpriteSlot_SetAnimFrameAndApplyScale(&e->sprite, 0, 0.0f);
        }
        SpriteSlot_SetScale(&e->sprite, 1.3000001f);
        e->sprite.animated = 0;
        e->common.u14.f = 0.0f;
        e->state = 1;
    }
    return e;
}

/* ==== game/FindNearestDriverWithinConeAndRadius.c (0x800dc4c8) ==== */
#include "game/types/RaceContextSlot.h"
void *FindNearestDriverWithinConeAndRadius(const Vec *pos, void *exclude, int byDistance,
float yaw, float cone, float radius)
{
    void *best = 0;
    float bestAngle;
    float bestDist;
    Vec p;
    int i;
    for (i = 0; i < 0x80; i++) {
        RaceContextSlot *slot = (RaceContextSlot *)RaceContextSlot_GetIfAlive(GetRaceContextPtr(), i);
        if (slot != 0 && ((unsigned int)slot->type <= 3 || slot->type == 6)) {
            struct KartDriver *driver = slot->ownerKart;
            float angle;
            float dist;
            if (exclude != 0 && exclude == driver) {
                continue;
            }
            Mtx44_GetTranslation_RowMajor(&p, KartDriver_GetKartRootMtx(driver));
            angle = FAbs_FloatAsDouble(BuildOrientationFromYaw(Vec3_HorizontalYawTo(pos, &p) - yaw));
            dist = Vec3_HorizontalDistance(pos, &p);
            if (angle < cone && dist < radius) {
                if (best == 0 || (byDistance == 0 && angle < bestAngle) ||
                    (byDistance != 0 && dist < bestDist)) {
                    bestAngle = angle;
                    best = driver;
                    bestDist = dist;
                }
            }
        }
    }
    return best;
}

/* ==== game/FinalLapCoinJump_CheckActiveForObject.c (0x800dc638) ==== */
struct Accessory;
struct ItemUseStats;
struct HSD_JObj;
struct clHitReaction;
struct ItemEffectBus;
struct KartHelper;
struct clNormal3D;
struct TireFX;
int FinalLapCoinJump_CheckActiveForObject(KartDriver *object)
{
    int active;
    if (object == 0) {
        return 0;
    }
    if (object == 0) {
        active = 0;
    } else if (object->effectsEnabled != 0) {
        active = 1;
    } else {
        active = 0;
    }
    if (active) {
        return g_finalLapCoinJumpEnabled != 0;
    }
    return 0;
}

/* ==== game/KartDriver_GetJoint13_WorldPos.c (0x800dc690) ==== */
void KartDriver_GetJoint13_WorldPos(Vec *out, void *driver)
{
    Mtx44_GetTranslation_RowMajor(out, KartDriver_GetJointByIdx(driver, 0xd));
}

/* ==== game/KartDriver_TransformWorldToLocalY0.c (0x800dc6d0) ==== */
void KartDriver_TransformWorldToLocalY0(Vec *out, const Vec *world, struct KartDriver *kart)
{
    float m[4][4];
    float inv[4][4];
    Vec v;
    Vec vCopy1, vCopy2;
    Vec3_Copy(&v, world);
    Mtx_TransposeToMtx44(m, KartDriver_GetKartRootMtx(kart));
    Mtx44_Inverse_GaussJordan(inv, m);
    vCopy1 = v;
    Mtx44_TransformVec3(&v, inv, &vCopy1);
    v.x = (0.0f);
    vCopy2 = v;
    Mtx44_TransformVec3(out, m, &vCopy2);
}

/* ==== game/KartCharacterParam.c (0x800dc784) ==== */
float KartCharacterParam_GetBoostFxSizeFactor(const KartDriver* self)
{
    switch (self->chara) {
    case CHARA_MARIO: return (1.0f);
    case CHARA_LUIGI: return (1.0f);
    case CHARA_WARIO: return (1.1f);
    case CHARA_PEACH: return (1.0f);
    case CHARA_BOWSER: return (1.2f);
    case CHARA_TOAD: return (1.0f);
    case CHARA_DK: return (1.2f);
    case CHARA_YOSHI: return (1.0f);
    case CHARA_PACMAN: return (1.0f);
    case CHARA_MSPACMAN: return (1.0f);
    case CHARA_BLINKY: return (1.0f);
    case CHARA_WALUIGI: return (1.0f);
    case CHARA_MAMETCH: return (1.0f);
    default: return (1.0f);
    }
}
float KartFxParam_GetConst1p5(void)
{
    return (1.5f);
}
float KartCharacterParam_GetFxSizeFactor(const KartDriver* self)
{
    switch (self->chara) {
    case CHARA_MARIO: return (1.0f);
    case CHARA_LUIGI: return (1.05f);
    case CHARA_WARIO: return (1.1f);
    case CHARA_PEACH: return (1.0f);
    case CHARA_BOWSER: return (1.15f);
    case CHARA_TOAD: return (0.95f);
    case CHARA_DK: return (1.15f);
    case CHARA_YOSHI: return (1.05f);
    case CHARA_PACMAN: return (0.9f);
    case CHARA_MSPACMAN: return (0.9f);
    case CHARA_BLINKY: return (0.9f);
    case CHARA_WALUIGI: return (1.05f);
    case CHARA_MAMETCH: return (0.9f);
    default: return (1.0f);
    }
}
float KartCharacterParam_GetVfxBindHeightOffset(const KartDriver* self)
{
    switch (self->chara) {
    case CHARA_MARIO: return (0.5f);
    case CHARA_LUIGI: return (0.5f);
    case CHARA_WARIO: return (0.5f);
    case CHARA_PEACH: return (0.3f);
    case CHARA_BOWSER: return (0.3f);
    case CHARA_TOAD: return (0.3f);
    case CHARA_DK: return (0.5f);
    case CHARA_YOSHI: return (0.2f);
    case CHARA_PACMAN: return (0.5f);
    case CHARA_MSPACMAN: return (0.5f);
    case CHARA_BLINKY: return (0.5f);
    case CHARA_WALUIGI: return (0.5f);
    case CHARA_MAMETCH: return (0.5f);
    default: return (0.0f);
    }
}
float KartCharacterParam_GetKinopioBoostBonus(const KartDriver* self)
{
    switch (self->chara) {
    case CHARA_MARIO: return (1.0f);
    case CHARA_LUIGI: return (1.0f);
    case CHARA_WARIO: return (1.0f);
    case CHARA_PEACH: return (1.0f);
    case CHARA_BOWSER: return (1.0f);
    case CHARA_TOAD: return (0.8f);
    case CHARA_DK: return (1.0f);
    case CHARA_YOSHI: return (1.0f);
    case CHARA_PACMAN: return (1.0f);
    case CHARA_MSPACMAN: return (1.0f);
    case CHARA_BLINKY: return (1.0f);
    case CHARA_WALUIGI: return (1.0f);
    case CHARA_MAMETCH: return (1.0f);
    default: return (0.0f);
    }
}
int KartCharacterParam_GetIdentityIndex(const KartDriver* self)
{
    switch (self->chara) {
    case CHARA_MARIO: return 0;
    case CHARA_LUIGI: return 1;
    case CHARA_WARIO: return 2;
    case CHARA_PEACH: return 3;
    case CHARA_BOWSER: return 4;
    case CHARA_TOAD: return 5;
    case CHARA_DK: return 6;
    case CHARA_YOSHI: return 7;
    case CHARA_PACMAN: return 8;
    case CHARA_MSPACMAN: return 9;
    case CHARA_BLINKY: return 10;
    case CHARA_WALUIGI: return 11;
    case CHARA_MAMETCH: return 12;
    default: return 0;
    }
}
C_REGION_END


/* ---- item hit delivery (0x800DCA70..0x800DD5FC) ---- */
#pragma cplusplus on
/* ---- ItemHit_Dispatch.cpp ---- */
/* ItemHit_Dispatch (0x800DCA70): deliver an item hit to the kart it touched
 * (explicit kart, or the one in the item's hit-registry slot), show the hit
 * message, work out the impact point and spawn the hit effect there.
 * C++ for the virtual-call sequence on the kart's hit sink (vtable +0x8). */
#include "game/types/size_t.h"
#include "game/ItemModelTables.h"
#include "game/types/CameraView.h"
#include "game/types/DrawEffect.h"
#include "game/types/clHitReaction.h"
#include "game/types/ItemClassRow.h"
#include "game/types/ItemObject.h"
#include "game/types/RaceContextSlot.h"

extern "C" {
#include "game/ItemClassTable.h"

/* ItemAlias.h declares this, but its ItemAlias_DestToSource(int, unsigned char *)
 * clashes with this file's (int, int) view. */
extern int ItemAlias_SourceToDest(unsigned char id);
#include "game/types/mem_fns.h"
extern void HitMessageOverlay_Show(struct KartDriver *owner, struct KartDriver *kart, int flag); /* with HitMessageOverlay.h in place of this copy the unit does not build the same (it returns int and takes unsigned char) */
extern void KartSlot_RecordItemHit(struct KartDriver *kart, int kind, unsigned char cls); /* KartVariantBindings.cpp defines it as (KartDriver *, int, int) and has no header */
}

static inline KartDriver *ItemHit_GetContactKart(ItemObject *self)
{
    ItemWorkCommon *w;
    int slot;

    if (self == 0) {
        return 0;
    }
    w = &self->common;
    if (w->contactState == 0) {
        return 0;
    }
    slot = w->contactSlot;
    if (slot == -1) {
        return 0;
    }
    return RaceContextSlot_GetIfAlive(GetRaceContextPtr(), slot)->targetKart;
}

static inline int Kart_HasCoinJumpSlot(KartDriver *kart)
{
    if (kart == 0) {
        return 0;
    }
    if (kart->effectsEnabled != 0) {
        return 1;
    }
    return 0;
}

static inline unsigned char Kart_IsFinalLapCoinJump(KartDriver *kart)
{
    if (kart == 0) {
        return 0;
    }
    if (Kart_HasCoinJumpSlot(kart)) {
        if (g_finalLapCoinJumpEnabled) {
            return 1;
        }
        return 0;
    }
    return 0;
}

extern "C" void ItemHit_Dispatch(ItemObject *self, signed char kind, Vec *pos, KartDriver *kart)
{
    ItemWorkCommon *w;
    ItemObject copy;
    Vec out;
    Vec kp;
    Vec jp;
    Vec d;
    Vec kp2;
    Vec d2;
    KartDriver *target;
    int hit;
    unsigned char alias;
    int flag;
    float r;
    float m;
    float s;
    float scale;
    DrawEffect *e;

    if (self == 0) {
        return;
    }
    w = &self->common;
    target = 0;
    if (kart != 0) {
        target = kart;
    } else if (w->contactSlot != -1) {
        target = ItemHit_GetContactKart(self);
    }
    if (target == 0) {
        return;
    }
    if (w->aliased == 0) {
        hit = target->hitReaction->ApplyIncomingItem(self, -1);
    } else {
        alias = ItemAlias_SourceToDest(ItemAlias_HitRemapLookup(self->kind));
        if (self->kind == 0x63) {
            alias = 0x14;
        }
        memcpy(&copy, self, sizeof(copy));
        copy.kind = alias;
        if (w->aliasKind != 0 && w->aliasKind != 0xFF) {
            copy.kind = w->aliasKind;
            copy.common.aliased = 1;
        }
        hit = target->hitReaction->ApplyIncomingItem(&copy, -1);
    }
    if (hit) {
        flag = 1;
        if (self->kind == ITEM_HIGH_BEAM || self->kind == 0x53) {
            flag = 0;
        }
        HitMessageOverlay_Show(w->driver, target, flag);
        KartSlot_RecordItemHit(target, self->kind, self->sprite.cls);
    }
    if (pos == 0) {
        Mtx44_GetTranslation_RowMajor(&kp, KartDriver_GetKartRootMtx(target));
        if (g_itemDescriptorTable[self->sprite.cls].hasJoint) {
            if (!JointByName_GetWorldPosition(&jp, &self->sprite, g_itemDescriptorTable[self->sprite.cls].joint)) {
                Vec3_Copy(&jp, &self->position);
            }
        } else {
            Vec3_Copy(&jp, &self->position);
        }
        r = self->scale * g_itemDescriptorTable[self->sprite.cls].radius;
        if (r < 0.0f) {
            r = 1.0f;
        }
        Vec3_Subtract_DestFirst(&d, &kp, &jp);
        m = Vec3_Magnitude_Wrapper(&d);
        if (m < r) {
            Vec3_Scale((1.0f / m) * r, &d, &d);
            Vec3_Add_DestFirst(&out, &jp, &d);
        } else {
            Vec3_Scale((1.0f / m) * r, &d, &d);
            Vec3_Add_DestFirst(&out, &jp, &d);
        }
    } else {
        Vec3_Copy(&out, pos);
    }
    if (target != 0) {
        Mtx44_GetTranslation_RowMajor(&kp2, KartDriver_GetKartRootMtx(target));
        kp2.y += 5.0f;
        Vec3_Subtract_DestFirst(&d2, &out, &kp2);
        m = Vec3_HorizontalMagnitude(&d2);
        switch ((unsigned int)target->chara) {
        case CHARA_MARIO:
            s = 1.0f;
            break;
        case CHARA_LUIGI:
            s = 1.0f;
            break;
        case CHARA_WARIO:
            s = 1.1f;
            break;
        case CHARA_PEACH:
            s = 1.0f;
            break;
        case CHARA_BOWSER:
            s = 1.2f;
            break;
        case CHARA_TOAD:
            s = 1.0f;
            break;
        case CHARA_DK:
            s = 1.2f;
            break;
        case CHARA_YOSHI:
            s = 1.0f;
            break;
        case CHARA_PACMAN:
            s = 1.0f;
            break;
        case CHARA_MSPACMAN:
            s = 1.0f;
            break;
        case CHARA_BLINKY:
            s = 1.0f;
            break;
        case CHARA_WALUIGI:
            s = 1.0f;
            break;
        case CHARA_MAMETCH:
            s = 1.0f;
            break;
        default:
            s = 1.0f;
            break;
        }
        scale = 10.0f * s;
        Vec3_ScaleXZ(&d2, &d2, (1.0f / m) * scale);
        Vec3_Add_DestFirst(&out, &kp2, &d2);
        Mtx44_GetTranslation_RowMajor(&kp2, KartDriver_GetJointByIdx(target, 0xD));
        Vec3_Subtract_DestFirst(&d2, &g_drawEffectCamera.eye, &kp2);
        m = Vec3_Magnitude_Wrapper(&d2);
        Vec3_Scale(scale * (1.0f / m), &d2, &d2);
        Vec3_Add_DestFirst(&out, &kp2, &d2);
    }
    if (Kart_IsFinalLapCoinJump(target)) {
        return;
    }
    if (kind != 0) {
        return;
    }
    e = 0;
    switch (g_itemClassTable[self->kind].effect) {
    case 2:
        e = DrawEffect_SpawnByType(2);
        break;
    case 3:
        e = DrawEffect_SpawnByType(3);
        break;
    case 4:
        e = DrawEffect_SpawnByType(4);
        break;
    }
    if (e != 0) {
        Vec3_Copy(&e->pos, &out);
        e->driver = target;
    }
}

#pragma cplusplus reset

/* ---- KartItem_QueryEffectStateFromIse.c ---- */


#include "game/ItemEffectBusInline.h"

int KartItem_QueryEffectStateFromIse(KartDriver *self)
{
    ItemEffectBus *ise = self->itemBus;
    unsigned char hit = ItemEffectBus_HasFlag(ise, 0x0080000000000000ULL);

    if (hit) {
        return 2;
    }
    if (ise->mask & 0x0100000000000000ULL) {
        return 2;
    }
    if (ise->mask & 0x40ULL) {
        return 2;
    }
    if (ise->mask & 0x400ULL) {
        return 3;
    }
    if (ise->mask & 0x80ULL) {
        return 5;
    }
    return 1;
}

/* ---- KartItem_ApplyEffectToTarget.c ---- */
#include "game/types/c_region.h"
C_REGION_BEGIN
/* Apply a hit item's effect to its target kart: mode 2/3 raise the
 * target's effect-bus spin flag (2 also plays the positional hit SE),
 * mode 1 knocks the target down, notifies the owner's item handler and
 * logs the defeat for rank tracking. */
C_REGION_END
#pragma cplusplus on

#include "game/types/Vec3.h"
#include "game/types/Vec.h"

#include "game/ItemEffectBusPrivate.h"

/* The item hit code passes the position by value; the C parts above pass
 * the address of their own copy. Same call. */
static inline void SoundMgr_PlaySE_PositionalCopy(int id, Vec pos, int flags)
{
    SoundMgr_PlaySE_Positional(id, &pos, flags);
}

extern "C" {
/* ItemAlias.h declares this, but its ItemAlias_DestToSource(int, unsigned char *)
 * clashes with this file's (int, int) view. */
signed char ItemClass_GetCategory(int kind);
struct clRankLog;
#include "game/RankLog.h"
extern struct clRankLog *g_rankLog;
}

static inline struct clRankLog *RankLog_Get(void)
{
    struct clRankLog *log = g_rankLog;
    if (log == 0) {
        log = 0;
    }
    return log;
}

extern "C" void KartItem_ApplyEffectToTarget(ItemObject *item, KartDriver *target, int mode)
{
    ItemEffectBus *bus;

    if (item == 0 || target == 0) {
        return;
    }
    bus = target->itemBus;
    switch (mode) {
    case 2:
        if (bus->mask & 0x40) {
            SoundMgr_PlaySE_PositionalCopy(0xD4, item->position, 0);
        }
    case 3:
        if (bus != 0) {
            ItemEffectBus_OrMask(bus, 0x8000000000000000ULL);
        }
        break;
    case 1: {
        int ownerTeam;
        KartDriver *owner;
        int team;
        struct clRankLog *log;

        if (item->common.active && item->common.hitCooldown == 0) {
            break;
        }
        owner = item->common.driver;
        if (owner == 0) {
            break;
        }
        team = owner->slot;
        if (team != target->slot) {
            ItemHit_CommonKnockdown(owner, target->raceSlot);
        }
        item->common.driver->hitReaction->PlayHitSE(target, item->kind);
        log = RankLog_Get();
        if (log != 0 && team >= 0 && team <= 3) {
            ownerTeam = item->common.driver->slot;
            RankLog_OnOpponentDefeated(log, ownerTeam, ItemClass_GetCategory(item->kind));
        }
        break;
    }
    }
}


/* ---- ItemCollision_Check.cpp ---- */
/* ItemCollision_Check (0x800DD1EC): resolve the item's hit-registry slot to
 * the kart it touched and classify the contact from the kart's status flags.
 * Returns 0 (no contact), 1 (hit), 2 (blocked/guarded), 3, or 5 (lost).
 * C++ for the virtual-call sequence (lwz r12; lwz r12, 0xC(r12)).
 * The team accessor mirrors the inline getter used by the hit path. */
#include "game/ItemModelTables.h"
#include "game/types/clHitReaction.h"
#include "game/types/RaceContextSlot.h"
#include "game/types/ItemObject.h"
#include "game/ItemEffectBusPrivate.h"
#include "game/KartItem.h"
#include "game/VfxSlot.h"

extern "C" {
extern struct clRankLog *g_rankLog;

#include "game/RaceContext.h"
}

static inline int ItemCollision_IsContactActive(ItemObject *self)
{
    ItemWorkCommon *w;
    int slot;
    float r;

    if (self == 0) {
        return 0;
    }
    w = &self->common;
    if (w->contactState == 0) {
        return 0;
    }
    slot = w->contactSlot;
    if (slot == -1) {
        return 0;
    }
    r = 0.05f * (self->scale * g_itemDescriptorTable[self->sprite.cls].radius);
    if (r < 1.0f) {
        r = 1.0f;
    }
    RaceContextSlot_GetIfAlive(GetRaceContextPtr(), slot)->scale = r;
    if (RaceContextSlot_GetIfAlive(GetRaceContextPtr(), w->contactSlot)->phase == 3) {
        if (w->contactState == 1) {
            return 1;
        }
        return 0;
    }
    return 0;
}

static inline unsigned char ItemCollision_HasFlag(ItemEffectBus *st, unsigned long long mask)
{
    unsigned char r;

    if ((st->mask & mask) == 0) {
        r = 0;
    } else {
        r = 1;
    }
    return r;
}

static inline int ItemCollision_Classify(KartDriver *kart)
{
    ItemEffectBus *st = kart->itemBus;

    if (ItemCollision_HasFlag(st, 0x0080000000000000ULL)) {
        return ITEMCOLL_BLOCKED;
    }
    if (st->mask & 0x0100000000000000ULL) {
        return ITEMCOLL_BLOCKED;
    }
    if (st->mask & 0x40) {
        return ITEMCOLL_BLOCKED;
    }
    if (st->mask & 0x400) {
        return ITEMCOLL_DEFLECTED;
    }
    if (st->mask & 0x80) {
        return ITEMCOLL_NO_HIT;
    }
    return ITEMCOLL_HIT;
}

static inline struct clRankLog *RankLog_GetReloaded(void)
{
    if (g_rankLog == 0) {
        return 0;
    }
    return g_rankLog;
}

static inline int ItemCollision_GetTeam(KartDriver *kart)
{
    return kart->slot;
}

static inline void ItemCollision_LogDefeat(ItemObject *self, int team)
{
    ItemWorkCommon *w = &self->common;
    struct clRankLog *log = RankLog_GetReloaded();

    if (log != 0 && team >= 0 && team <= 3) {
        int t = w->driver->slot;
        RankLog_OnOpponentDefeated(log, t, ItemClass_GetCategory(self->kind));
    }
}

static inline int ItemCollision_IsRacer(KartDriver *kart)
{
    if (kart == 0) {
        return 0;
    }
    switch (kart->slot) {
    case 0:
        return 1;
    case 1:
        return 1;
    case 2:
        return 1;
    case 3:
        return 1;
    }
    return 0;
}

extern "C" int ItemCollision_Check(ItemObject *self)
{
    ItemWorkCommon *w;
    KartDriver *kart;
    int result;
    ItemEffectBus *st;
    int team;

    if (self == 0) {
        return ITEMCOLL_NONE;
    }
    w = &self->common;
    DrawEffect_TickTimer(&w->hitCooldown);
    if (!ItemCollision_IsContactActive(self)) {
        return ITEMCOLL_NONE;
    }
    kart = ItemHit_GetContactKart(self);
    if (kart == 0) {
        return ITEMCOLL_NO_HIT;
    }
    result = ItemCollision_Classify(kart);
    st = kart->itemBus;
    if (self != 0 && kart != 0) {
        switch (result) {
        case ITEMCOLL_BLOCKED:
            if (st->mask & 0x40) {
                SoundMgr_PlaySE_PositionalCopy(0xD4, self->position, 0);
            }
        case ITEMCOLL_DEFLECTED:
            if (st != 0) {
                ItemEffectBus_OrMask(st, 0x8000000000000000ULL);
            }
            break;
        case ITEMCOLL_HIT:
            if (w->active == 0 || w->hitCooldown != 0) {
                if (w->driver != 0) {
                    team = ItemCollision_GetTeam(w->driver);
                    if (team != kart->slot) {
                        ItemHit_CommonKnockdown(w->driver, kart->raceSlot);
                    }
                    w->driver->hitReaction->PlayHitSE(kart, self->kind);
                    ItemCollision_LogDefeat(self, team);
                }
            }
            break;
        }
    }
    if (kart->goalReached != 0) {
        if (ItemCollision_IsRacer(kart)) {
            return ITEMCOLL_BLOCKED;
        }
    }
    return result;
}

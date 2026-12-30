/* The item code every item kind shares: homing, collision with karts and the
 * hit dispatch (ItemObject::CheckCollision, ItemObject::DispatchHit), the held
 * item's size and attach transform per character, ground probes, launch and
 * flight steps, wall bounces, hits spread to the karts around, and the hit
 * registry (ItemHitRegistry_*). */
#include "game/DegToRad.h"
#include "game/ItemPlaceInline.h"
#include "game/SoundIds.h"
#include "game/types/Matrix44.h"
#include "game/ItemMotionInline.h"
#include "game/ItemFinish.h"
#include <dolphin/mtx.h>
#include "game/WarpDashMgr.h"
#include "game/GameIds.h"
#include "game/MathLib.h"
#include "game/voice/RaceVoice.h"
#include "game/types/clHitReaction.h"
#include "game/types/ItemObject.h"
#include "game/types/DrawEffect.h"
#include "game/ItemModelTables.h"
#include "game/types/RaceContextSlot.h"
#include "game/types/KartDriver.h"
#include "game/types/ItemKindDef.h"
/* The shared speed curve table opens the unit's .rodata; the file is built
 * with read-only strings (-rostr). */
#include "game/speed_curves.h"
#include "game/types/Vec.h"
#include "game/RaceContext.h"
#include "game/DrawEffectSpawn.h"
#include "game/DrawEffectPool.h"
#include "game/DrawEffectAccess.h"
#include "game/KartItem.h"
#include "game/clGame.h"
#include "game/ItemAlias.h"
#include "game/ItemObjectManager.h"
#include "game/SoundMgr_SE.h"
#include "game/types/ItemWorkCommon.h"
#include "game/ItemEffectBusPrivate.h"
#include "game/ItemObjectPool.h"
#include "game/DrawEffectHitFx.h"
#include "game/DrawEffectItemFx.h"
#include "game/types/SpriteSlot.h"
#include "game/JointByName.h"
#include "game/types/size_t.h"
#include "game/types/ItemClassRow.h"
#include "game/Item.h"
#include "game/ItemClassTable.h"
#include "game/types/mem_fns.h"
#include "game/HitMessageOverlay.h"
#include "game/RankLog.h"
#include "game/types/teSingleton.h"
#include "game/types/VfxSlot.h"
#include "game/ItemSpriteInline.h"
#include "game/FloatStep.h"
#include "game/DrawEffectScatter.h"
#include "game/AngleTurnInline.h"
#include "game/KeepWithin.h"

/* The items currently registered against a kart, with per-kind counters. */
struct ItemHitEntry {
    ItemObject *item;       /* 0x0 */
    unsigned char marked;  /* 0x4: the item has to go */
    int kind;            /* 0x8 */
};

enum { ITEM_HIT_SLOTS = 64 };
ItemHitEntry g_itemHitRegistry[ITEM_HIT_SLOTS];

int g_itemHitTotal;
int g_registeredGabyouCount;
int g_registeredRallyXHitCount;
int g_registeredKannsyakuDamaCount;

/* In no header (DrawEffectCallbacks.cpp, which defines it, declares it
 * itself); the velocity passed is not used. */
void DrawEffect_WallHitFlash_Spawn(Vec position, Vec velocity,
signed char effect, Vec normal);

static float ItemHoming_GetTargetYaw(const Vec *origin, KartDriver *driver)
{
    Vec targetPosition;
    Mtx44_GetTranslation_RowMajor(&targetPosition,
        driver->GetKartRootMtx());
    return Vec3_HorizontalYawTo(origin, &targetPosition);
}

/* The kart (not owner) nearest in angle to currentYaw within 45 degrees
 * and 300 units of scanOrigin, or 0. */
static KartDriver *ItemHoming_FindTarget(Vec scanOrigin, KartDriver *owner, float currentYaw)
{
    float bestAngle;
    KartDriver *bestDriver = 0;
    int index = 0;
    for (; index < RACE_CONTEXT_SLOTS; index++) {
        RaceContextSlot *slot = GetRaceContextPtr()->GetIfAlive(index);
        if (slot != 0 && (slot->IsRaceKart() || slot->type == RACESLOT_CPU_KART)) {
            KartDriver *driver = slot->ownerKart;
            if (owner == 0 || owner != driver) {
                Vec candidatePosition;
                Mtx44_GetTranslation_RowMajor(&candidatePosition,
                    driver->GetKartRootMtx());
                float angle = Math_FAbs(Angle_Wrap(
                    Vec3_HorizontalYawTo(&scanOrigin, &candidatePosition) - currentYaw));
                float distance = Vec3_HorizontalDistance(&scanOrigin, &candidatePosition);
                if (angle < DEG_TO_RAD(45.0f) && distance < 300.0f &&
                    (bestDriver == 0 || angle < bestAngle)) {
                    bestDriver = driver;
                    bestAngle = angle;
                }
            }
        }
    }
    return bestDriver;
}

/* The two probe tables of this function lead the ones below in .rodata, so it
 * was compiled ahead of them.
 * The angle to turn the velocity by: straight at the target when nothing is
 * in the way, else along the first wall the three probes meet, else 0. */
inline float ItemObject::HomingSteerAngle(const Vec *origin, float currentYaw, int scanEnabled) {
    if (common.homing != 0) {
        float targetYaw = ItemHoming_GetTargetYaw(origin, common.homing);
        Vec directProbe;
        Vec directHit;
        Vec directNormal;
        Vec3_Set(&directProbe, 0.0f, 0.0f, 15.0f);
        Vec2_RotateY(&directProbe, &directProbe, targetYaw);
        Vec3_Add_DestFirst(&directProbe, origin, &directProbe);
        if (ItemObject_RaycastWall(*origin, directProbe,
            &directHit, &directNormal) == 0) {
            return Angle_Wrap(targetYaw - currentYaw);
        }
    } else if (scanEnabled != 0) {
        common.homing = ItemHoming_FindTarget(*origin, common.driver, currentYaw);
    }
    if (common.homing != 0) {
        for (int index = 0; index < 3; index++) {
            Vec avoidProbe;
            Vec avoidHit;
            Vec avoidNormal;
            /* How far ahead each probe reaches, and to which side (in units
             * of 45 degrees). */
            float probeDistances[3] = { 15.0f, 15.0f, 50.0f };
            float turnFactors[3] = { 0.0f, 1.0f, -1.0f };
            Vec3_Set(&avoidProbe, 0.0f, 0.0f,
                probeDistances[index]);
            Vec2_RotateY(&avoidProbe, &avoidProbe, Angle_Wrap(
                DEG_TO_RAD(45.0f * turnFactors[index]) + currentYaw));
            Vec3_Add_DestFirst(&avoidProbe, origin, &avoidProbe);
            if (ItemObject_RaycastWall(*origin, avoidProbe,
                &avoidHit, &avoidNormal) != 0) {
                currentYaw -= Vec3_ToYaw(&avoidNormal);
                float relativeYaw = Angle_Wrap(currentYaw);
                if (0.0f < Angle_Wrap(currentYaw)) {
                    return Angle_Wrap(DEG_TO_RAD(90.0f) - relativeYaw);
                }
                return Angle_Wrap(DEG_TO_RAD(-90.0f) - relativeYaw);
            }
        }
    }
    return 0.0f;
}

/* The kart the item's race slot caught, or 0. */
KartDriver *ItemObject::GetContactKart()
{
    if (this == 0) {
        return 0;
    }
    if (common.trackState == ITEMTRACK_OFF) {
        return 0;
    }
    int slot = common.raceSlot;
    if (slot == -1) {
        return 0;
    }
    return GetRaceContextPtr()->GetIfAlive(slot)->targetKart;
}

/* Whether the item can meet a kart now; keeps its race slot's reach at the
 * item's size. */
int ItemObject::IsContactActive()
{
    if (this == 0) {
        return 0;
    }
    if (common.trackState == ITEMTRACK_OFF) {
        return 0;
    }
    int slot = common.raceSlot;
    if (slot == -1) {
        return 0;
    }
    float radius = 0.05f * (scale * g_itemDescriptorTable[sprite.modelIndex].radius);
    KeepAtLeast(radius, 1.0f);
    GetRaceContextPtr()->GetIfAlive(slot)->scale = radius;
    if (GetRaceContextPtr()->GetIfAlive(common.raceSlot)->phase == RACESLOT_PHASE_LOCKED) {
        if (common.trackState == ITEMTRACK_OPEN) {
            return 1;
        }
        return 0;
    }
    return 0;
}

/* Counts the hit for the thrower's results (clRankLog), when a player kart
 * (slot 0 to 3) threw it. */
inline void ItemObject::LogHit(int ownerSlot) {
    clRankLog *log = teSingleton<clRankLog>::GetInstance();

    if (log != 0 && ownerSlot >= 0 && ownerSlot <= 3) {
        int t = common.driver->slot;
        log->OnItemHitKart(t, ItemClass_GetCategory(kind));
    }
}

/* Kart slot 0 to 3: a kart there that has reached the goal is no longer
 * hit (ItemObject::CheckCollision). */
int KartDriver::IsRacer()
{
    if (this == 0) {
        return 0;
    }
    switch (slot) {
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

/* The sound of a shield that stops an item. */
static inline void PlayShieldSE(ItemEffectBus *bus, Vec &position) {
    if (bus->HasFlag(ITEMFX_SHIELD)) {
        SoundMgr_PlaySE_Positional(SE_SHIELD_BLOCK, position);
    }
}

/* Takes the kart the item's race slot caught and classifies
 * the contact from the kart's status flags. Returns an ItemCollisionResult
 * (never ITEMCOLL_HELD). */
int ItemObject::CheckCollision()
{
    if (this == 0) {
        return ITEMCOLL_NONE;
    }
    Timer_Tick(&common.hitCooldown);
    if (!IsContactActive()) {
        return ITEMCOLL_NONE;
    }
    KartDriver *kart = GetContactKart();
    if (kart == 0) {
        return ITEMCOLL_NO_HIT;
    }
    int result = kart->GetItemCollision();
    ItemEffectBus *items = kart->itemBus;
    if (this != 0 && kart != 0) {
        switch (result) {
        case ITEMCOLL_BLOCKED:
            PlayShieldSE(items, position);
        case ITEMCOLL_DEFLECTED:
            if (items != 0) {
                items->OrMask(ITEMFX_HIT_BLOCKED);
            }
            break;
        case ITEMCOLL_HIT:
            if ((common.active == 0 || common.hitCooldown != 0) && common.driver != 0) {
                int ownerSlot = common.driver->GetSlot();
                if (ownerSlot != kart->slot) {
                    common.driver->Cheer(kart->raceSlot);
                }
                common.driver->hitReaction->PlayHitSE(kart, kind);
                LogHit(ownerSlot);
            }
            break;
        }
    }
    if (kart->goalReached != 0 && kart->IsRacer()) {
        return ITEMCOLL_BLOCKED;
    }
    return result;
}

/* Apply a hit item's effect to its target kart by the collision result:
 * ITEMCOLL_BLOCKED and ITEMCOLL_DEFLECTED set ITEMFX_HIT_BLOCKED (a block by
 * ITEMFX_SHIELD also plays SE_SHIELD_BLOCK); ITEMCOLL_HIT, for a hit
 * CheckCollision has not reported, makes the owner cheer, plays its hit SE and
 * logs the hit (clRankLog). */
void ItemObject::ApplyEffectToTarget(KartDriver *target, int collision)
{
    if (this == 0 || target == 0) {
        return;
    }
    ItemEffectBus *bus = target->itemBus;
    switch (collision) {
    case ITEMCOLL_BLOCKED:
        PlayShieldSE(bus, position);
    case ITEMCOLL_DEFLECTED:
        if (bus != 0) {
            bus->OrMask(ITEMFX_HIT_BLOCKED);
        }
        break;
    case ITEMCOLL_HIT: {
        int logSlot;

        if (common.active && common.hitCooldown == 0) {
            break;
        }
        KartDriver *owner = common.driver;
        if (owner == 0) {
            break;
        }
        int ownerSlot = owner->slot;
        if (ownerSlot != target->slot) {
            owner->Cheer(target->raceSlot);
        }
        common.driver->hitReaction->PlayHitSE(target, kind);
        clRankLog *log = teSingleton<clRankLog>::GetInstance();
        if (log != 0 && ownerSlot >= 0 && ownerSlot <= 3) {
            logSlot = common.driver->slot;
            log->OnItemHitKart(logSlot, ItemClass_GetCategory(kind));
        }
        break;
    }
    }
}

/* How an item that reaches this kart meets it (enum ItemCollisionResult):
 * blocked while unhittable, already hit or shielded, deflected by the
 * reflecting shield, no hit as a ghost (ITEMFX_REIKONKA). */
int KartDriver::GetItemCollision() const
{
    if (itemBus->HasFlag(ITEMFX_UNHITTABLE)) {
        return ITEMCOLL_BLOCKED;
    }
    if (itemBus->HasFlag(ITEMFX_ITEM_HIT)) {
        return ITEMCOLL_BLOCKED;
    }
    if (itemBus->HasFlag(ITEMFX_SHIELD)) {
        return ITEMCOLL_BLOCKED;
    }
    if (itemBus->HasFlag(ITEMFX_HANSYA_SHIELD)) {
        return ITEMCOLL_DEFLECTED;
    }
    if (itemBus->HasFlag(ITEMFX_REIKONKA)) {
        return ITEMCOLL_NO_HIT;
    }
    return ITEMCOLL_HIT;
}

int KartDriver::EffectsEnabled()
{
    if (this == 0) {
        return 0;
    }
    if (effectsEnabled != 0) {
        return 1;
    }
    return 0;
}

unsigned char KartDriver::InFirstPersonView()
{
    if (this == 0) {
        return 0;
    }
    if (EffectsEnabled()) {
        if (g_firstPersonView) {
            return 1;
        }
        return 0;
    }
    return 0;
}

/* Puts `out` before the kart, on the line from KARTJOINT_TERESA to the
 * camera. The first point, where the hit was, is overwritten. */
inline void ItemObject::MoveToKartFront(KartDriver *target, Vec &out) {
    if (target != 0) {
        Vec fromKart;
        Vec kartCenter;
        target->GetRootPosition(&kartCenter);
        kartCenter.y += 5.0f;
        Vec3_Subtract_DestFirst(&fromKart, &out, &kartCenter);
        float dist = Vec3_HorizontalMagnitude(&fromKart);
        float scale = 10.0f * target->GetKartSizeFactor();
        Vec3_ScaleXZ(&fromKart, &fromKart, (1.0f / dist) * scale);
        Vec3_Add_DestFirst(&out, &kartCenter, &fromKart);
        KartDriver_GetTeresaJointPos(&kartCenter, target);
        Vec3_Subtract_DestFirst(&fromKart, &g_drawEffectCamera.eye, &kartCenter);
        dist = Vec3_Magnitude(&fromKart);
        Vec3_Scale(scale * (1.0f / dist), &fromKart, &fromKart);
        Vec3_Add_DestFirst(&out, &kartCenter, &fromKart);
    }
}

/* The joint the collision sphere is around, or else the position. */
inline void ItemObject::GetCenter(Vec &itemPos) {
    if (g_itemDescriptorTable[sprite.modelIndex].hasJoint) {
        if (!JointByName_GetWorldPosition(&itemPos, &sprite, g_itemDescriptorTable[sprite.modelIndex].joint)) {
            Vec3_Copy(&itemPos, &position);
        }
    } else {
        Vec3_Copy(&itemPos, &position);
    }
}

/* Deliver an item hit to the kart it touched (explicit kart, or the one in the
 * item's hit-registry slot), show the hit message and, unless noEffect is set,
 * spawn the hit effect in front of the kart. The impact point (pos, or worked
 * out here) is not used in the end: MoveToKartFront replaces it. */
void ItemObject::DispatchHit(signed char noEffect, Vec *pos, KartDriver *kart)
{
    Vec out;
    int hit;

    if (this == 0) {
        return;
    }
    KartDriver *target = 0;
    if (kart != 0) {
        target = kart;
    } else if (common.raceSlot != -1) {
        target = GetContactKart();
    }
    if (target == 0) {
        return;
    }
    if (common.aliased == 0) {
        hit = target->hitReaction->ApplyIncomingItem(this, -1);
    } else {
        ItemObject copy;
        unsigned char alias = ItemAlias_SourceToDest((unsigned char)ItemAlias_HitRemapLookup(this->kind));
        if (this->kind == ITEM_BOMB_EXPLOSION) {
            alias = ITEM_BOMB_EXPLOSION_ALIAS;
        }
        memcpy(&copy, this, sizeof(copy));
        copy.kind = alias;
        if (common.aliasKind != 0 && common.aliasKind != 0xFF) {
            copy.kind = common.aliasKind;
            copy.common.aliased = 1;
        }
        hit = target->hitReaction->ApplyIncomingItem(&copy, -1);
    }
    if (hit) {
        unsigned char isHit = 1;
        if (this->kind == ITEM_HIGH_BEAM || this->kind == ITEM_HIGH_BEAM_HIT) {
            isHit = 0;
        }
        HitMessageOverlay_Show(common.driver, target, isHit);
        target->RecordItemHit(this->kind, sprite.modelIndex);
    }
    if (pos == 0) {
        Vec kartPos;
        Vec itemPos;
        Vec toKart;
        target->GetRootPosition(&kartPos);
        GetCenter(itemPos);
        float radius = this->scale * g_itemDescriptorTable[sprite.modelIndex].radius;
        if (radius < 0.0f) {
            radius = 1.0f;
        }
        Vec3_Subtract_DestFirst(&toKart, &kartPos, &itemPos);
        float dist = Vec3_Magnitude(&toKart);
        /* Both branches put the point on the item's radius toward the kart. */
        if (dist < radius) {
            Vec3_Scale((1.0f / dist) * radius, &toKart, &toKart);
            Vec3_Add_DestFirst(&out, &itemPos, &toKart);
        } else {
            Vec3_Scale((1.0f / dist) * radius, &toKart, &toKart);
            Vec3_Add_DestFirst(&out, &itemPos, &toKart);
        }
    } else {
        Vec3_Copy(&out, pos);
    }
    MoveToKartFront(target, out);
    if (target->InFirstPersonView()) {
        return;
    }
    if (noEffect != 0) {
        return;
    }
    DrawEffect *fx = 0;
    switch (g_itemClassTable[this->kind].effect) {
    case DRAWFX_HIT_FLASH_GREEN:
        fx = DrawEffect_SpawnByType(DRAWFX_HIT_FLASH_GREEN);
        break;
    case DRAWFX_HIT_FLASH_RED:
        fx = DrawEffect_SpawnByType(DRAWFX_HIT_FLASH_RED);
        break;
    case DRAWFX_HIT_FLASH_BIO:
        fx = DrawEffect_SpawnByType(DRAWFX_HIT_FLASH_BIO);
        break;
    }
    if (fx != 0) {
        Vec3_Copy(&fx->pos, &out);
        fx->work.driver = target;
    }
}

/* The character as an index into per-character tables (an unknown id gives
 * 0). */
int KartDriver::GetCharaIndex() const
{
    switch (chara) {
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

/* How much a held item is scaled for each character. */
float KartDriver::GetHeldItemScale() const
{
    switch (chara) {
    case CHARA_MARIO: return 1.0f;
    case CHARA_LUIGI: return 1.0f;
    case CHARA_WARIO: return 1.0f;
    case CHARA_PEACH: return 1.0f;
    case CHARA_BOWSER: return 1.0f;
    case CHARA_TOAD: return 0.8f;
    case CHARA_DK: return 1.0f;
    case CHARA_YOSHI: return 1.0f;
    case CHARA_PACMAN: return 1.0f;
    case CHARA_MSPACMAN: return 1.0f;
    case CHARA_BLINKY: return 1.0f;
    case CHARA_WALUIGI: return 1.0f;
    case CHARA_MAMETCH: return 1.0f;
    default: return 0.0f;
    }
}

/* How far above the hand joint a held item sits, by character (0.2 to 0.5). */
float KartDriver::GetVfxBindHeightOffset() const
{
    switch (chara) {
    case CHARA_MARIO: return 0.5f;
    case CHARA_LUIGI: return 0.5f;
    case CHARA_WARIO: return 0.5f;
    case CHARA_PEACH: return 0.3f;
    case CHARA_BOWSER: return 0.3f;
    case CHARA_TOAD: return 0.3f;
    case CHARA_DK: return 0.5f;
    case CHARA_YOSHI: return 0.2f;
    case CHARA_PACMAN: return 0.5f;
    case CHARA_MSPACMAN: return 0.5f;
    case CHARA_BLINKY: return 0.5f;
    case CHARA_WALUIGI: return 0.5f;
    case CHARA_MAMETCH: return 0.5f;
    default: return 0.0f;
    }
}

/* The scale of the effects drawn on a kart (DrawEffectKartFx), by
 * character: 0.9 for the small ones up to 1.15 for Bowser and DK. */
float KartDriver::GetFxSizeFactor() const
{
    switch (chara) {
    case CHARA_MARIO: return 1.0f;
    case CHARA_LUIGI: return 1.05f;
    case CHARA_WARIO: return 1.1f;
    case CHARA_PEACH: return 1.0f;
    case CHARA_BOWSER: return 1.15f;
    case CHARA_TOAD: return 0.95f;
    case CHARA_DK: return 1.15f;
    case CHARA_YOSHI: return 1.05f;
    case CHARA_PACMAN: return 0.9f;
    case CHARA_MSPACMAN: return 0.9f;
    case CHARA_BLINKY: return 0.9f;
    case CHARA_WALUIGI: return 1.05f;
    case CHARA_MAMETCH: return 0.9f;
    default: return 1.0f;
    }
}

/* The size factor of the items a kart uses or is hit by: 1.5 for every kart. */
float KartDriver::GetItemSizeFactor()
{
    return 1.5f;
}

/* The kart's size by character, 1.2 for Bowser and DK, 1.1 for Wario: the
 * scale of the boost flame and other kart effects, and how far from the kart
 * items stop. */
float KartDriver::GetKartSizeFactor() const
{
    switch (chara) {
    case CHARA_MARIO: return 1.0f;
    case CHARA_LUIGI: return 1.0f;
    case CHARA_WARIO: return 1.1f;
    case CHARA_PEACH: return 1.0f;
    case CHARA_BOWSER: return 1.2f;
    case CHARA_TOAD: return 1.0f;
    case CHARA_DK: return 1.2f;
    case CHARA_YOSHI: return 1.0f;
    case CHARA_PACMAN: return 1.0f;
    case CHARA_MSPACMAN: return 1.0f;
    case CHARA_BLINKY: return 1.0f;
    case CHARA_WALUIGI: return 1.0f;
    case CHARA_MAMETCH: return 1.0f;
    default: return 1.0f;
    }
}

void KartDriver_TransformWorldToLocalY0(Vec *out, Vec world, KartDriver *kart)
{
    float m[4][4];
    float inv[4][4];
    Vec local;
    Vec3_Copy(&local, &world);
    kart->GetRootMatrix44(m, inv);
    Mtx44_TransformVec3(&local, inv, local);
    local.x = 0.0f;
    Mtx44_TransformVec3(out, m, local);
}

void KartDriver_GetTeresaJointPos(Vec *out, KartDriver *driver)
{
    driver->GetJointTranslation(KARTJOINT_TERESA, out);
}

bool KartDriver::IsFirstPersonViewer()
{
    if (this == 0) {
        return 0;
    }
    if (EffectsEnabled()) {
        return g_firstPersonView != 0;
    }
    return 0;
}

/* The kart (race or CPU, not `exclude`) within `radius` of pos and `cone` to
 * either side of yaw: the nearest with byDistance, else the one closest to the
 * direction. 0 when there is none. */
KartDriver *FindNearestDriverWithinConeAndRadius(Vec pos, KartDriver *exclude, int byDistance,
    float yaw, float cone, float radius)
{
    KartDriver *best = 0;
    float bestAngle;
    float bestDist;
    for (int i = 0; i < RACE_CONTEXT_SLOTS; i++) {
        RaceContextSlot *slot = GetRaceContextPtr()->GetIfAlive(i);
        if (slot != 0 && (slot->IsRaceKart() || slot->type == RACESLOT_CPU_KART)) {
            Vec kartPos;
            KartDriver *driver = slot->ownerKart;
            if (exclude != 0 && exclude == driver) {
                continue;
            }
            driver->GetRootPosition(&kartPos);
            float angle = Math_FAbs(Angle_Wrap(Vec3_HorizontalYawTo(&pos, &kartPos) - yaw));
            float dist = Vec3_HorizontalDistance(&pos, &kartPos);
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

/* A pool item showing the item-set hand model (ITEMMODEL_ITEM_SET_PA),
 * animation speed 1.3 but not running by itself; the hand transform below
 * places it and keeps its animation in step with the kart's. */
ItemObject *ItemObject_AllocItemSetEffect(void)
{
    ItemObject *effect = ItemObject_AllocFromPool(Item_Tick_Null);
    if (effect != 0) {
        effect->sprite.Init(ITEMMODEL_ITEM_SET_PA);
        effect->sprite.flags = SPRITE_OWN_ANIM;
        effect->sprite.SetMatrixSourceEnabled(1);
        if (effect->variant == 0) {
            effect->sprite.SetAnim(1);
        } else {
            effect->sprite.SetAnim(0);
        }
        effect->sprite.SetSpeed(78.0f * (1.0f / 60.0f));
        effect->sprite.shown = 0;
        effect->common.frame = 0.0f;
        effect->state = ITEM_STATE_ACTIVE;
    }
    return effect;
}

/* The kart root matrix moved so that its origin stands at `to`. */
static inline void MoveRootTo(float m[4][4], float root[4][4], Vec & from, Vec &to) {
    Matrix4_Copy(m, root);
    Matrix4_PreMultiplyTranslation(-from.x, -from.y, -from.z, m, m);
    Mtx44_Translate(m, m, to);
}

/* The item-set hand model (ItemObject_AllocItemSetEffect) at the kart's hand
 * joint (KARTJOINT_HAND), raised and scaled for the character, with its
 * animation held in step with the kart's (frame 10 waits until the kart's
 * animation comes round); dst gets its "gabyou_motion_EX_center_joint"
 * matrix, where the held item sits. Without an item, dst is the raised,
 * scaled joint transform itself. */
void Item_BuildOrUpdateAttachTransform(float dst[4][4], ItemObject *self, KartDriver *kart)
{
    float m[4][4];
    float root[4][4];
    float mtx[4][4];
    float scaled[4][4];
    Vec pos = { 0.0f, 0.0f, 0.0f };
    if (kart != 0) {
        kart->GetJointTranslation(KARTJOINT_HAND, &pos);
        pos.y += kart->GetVfxBindHeightOffset();
    }
    Vec rot = { 0.0f, 0.0f, 0.0f };
    if (kart != 0) {
        rot.y = Mtx_GetYawOfPosZ(kart->GetKartRootMtx());
    }
    float scale = 1.0f;
    if (kart != 0) {
        scale = kart->GetHeldItemScale();
    }
    if (self == 0) {
        Matrix4_Identity(m);
        Mtx44_Scale_Uniform(scale, m, m);
        Matrix4_PreMultiplyRotY(rot.y, m, m);
        Mtx44_Translate(m, m, pos);
        Matrix4_Copy(dst, m);
        return;
    }
    self->scale = scale;
    pos.y += -1.5f * self->scale;
    Vec3_Copy(&self->position, &pos);
    Vec3_Copy(&self->rotation, &rot);
    kart->GetRootMatrix44(root);
    Vec rootPos;
    Mtx44_GetTranslation_ColMajor(&rootPos, root);
    Vec handPos;
    kart->GetJointTranslation(KARTJOINT_HAND, &handPos);
    MoveRootTo(mtx, root, rootPos, handPos);
    Matrix4_FromScale(scaled, self->scale);
    Matrix4_PreMultiplyTranslation(0.0f, kart->GetVfxBindHeightOffset(), 0.0f, scaled, scaled);
    Matrix4_Multiply(mtx, scaled, mtx);
    self->sprite.SetMatrix(mtx);
    if (kart != 0) {
        float frame = kart->animFrame;
        float a = 78.0f * (frame / 60.0f);
        float x = self->sprite.frame;
        float b = a;
        float t = x;
        if (39.0f < a) {
            b = a - 39.0f;
        }
        if (39.0f < x) {
            t -= 39.0f;
        }
        if (Math_FAbs(10.0f - t) < 78.0f * (1.0f / 60.0f)) {
            if (Math_FAbs(b - (78.0f * (1.0f / 60.0f) + t)) < 78.0f * (1.0f / 60.0f)) {
                self->sprite.SetAnim(self->sprite.anim, a);
                self->sprite.SetSpeed(0.0f);
            } else {
                self->sprite.SetAnim(self->sprite.anim, 10.0f);
                self->sprite.SetSpeed(0.0f);
            }
        } else {
            self->sprite.SetSpeed(78.0f * (1.0f / 60.0f));
        }
        self->common.frame = frame;
    }
    self->sprite.shown = 1;
    self->sprite.TickAnim();
    self->sprite.shown = 0;
    JointByName_GetMatrix4x4Transposed(dst, &self->sprite, "gabyou_motion_EX_center_joint");
}

/* Tilts vel by pitch about its own heading (returned in *yaw). */
static void BendInYawFrame(Vec *vel, float pitch, float *yaw)
{
    *yaw = Vec3_ToYaw(vel);
    Vec2_RotateY(vel, vel, -*yaw);
    Vec2_RotateX(vel, vel, pitch);
    Vec2_RotateY(vel, vel, *yaw);
}

/* A velocity of `speed` along yaw that follows the ground: aimed at the
 * point 20 ahead at the same height over the ground as pos (when there is
 * ground under both), then tilted by pitch. */
void Item_BendVelocityByGroundProbe(Vec *vel, Vec pos, float yaw, float speed, float pitch)
{
    float groundY;
    Vec3_Set(vel, 0.0f, 0.0f, speed);
    Vec2_RotateY(vel, vel, yaw);
    if (ItemObject_GetGroundTypeAt(pos, &groundY)) {
        Vec probe;
        float probeY;
        Vec3_Set(&probe, 0.0f, 0.0f, 20.0f);
        Vec2_RotateY(&probe, &probe, yaw);
        Vec3_Add_DestFirst(&probe, &pos, &probe);
        if (ItemObject_GetGroundTypeAt(probe, &probeY)) {
            groundY = pos.y - groundY;
            probe.y = probeY + groundY;
            Vec3_Subtract_DestFirst(vel, &probe, &pos);
            Vec3_SetLength(vel, vel, speed);
        }
    }
    BendInYawFrame(vel, pitch, &groundY);
}

/* The pitch from origin to probe, probe lifted by heightAdjustment. */
static inline float PitchBetween(Vec &probe, Vec &origin, float heightAdjustment) {
    probe.y += heightAdjustment;
    Vec3_Subtract_DestFirst(&probe, &origin, &probe);
    return Vec3_ToPitch(&probe);
}

/* The ground's pitch along yaw: from origin to the ground `distance` ahead
 * (raised by heightAdjustment), or from the ground as far behind when there
 * is none ahead; 0 with neither. */
float Item_ProbeForwardGroundPitch(Vec origin, float yaw,
    float distance, float heightAdjustment)
{
    Vec probe;
    float pitch = 0.0f;
    Vec3_Set(&probe, pitch, pitch, distance);
    TurnAndMove(probe, yaw, origin);
    if (ItemObject_GetGroundTypeAt(probe, &probe.y) != 0) {
        probe.y += heightAdjustment;
        Vec3_Subtract_DestFirst(&probe, &probe, &origin);
        pitch = Vec3_ToPitch(&probe);
    } else {
        Vec3_Set(&probe, 0.0f, 0.0f, -distance);
        TurnAndMove(probe, yaw, origin);
        if (ItemObject_GetGroundTypeAt(probe, &probe.y) != 0) {
            pitch = PitchBetween(probe, origin, heightAdjustment);
        }
    }
    return pitch;
}

/* The same across yaw: the slope from origin to the ground `distance` to one
 * side, or to the other side when there is none. */
float Item_ProbeLateralGroundPitch(Vec origin, float yaw,
    float distance, float heightAdjustment)
{
    Vec probe;
    float pitch = 0.0f;
    Vec3_Set(&probe, -distance, pitch, pitch);
    TurnAndMove(probe, yaw, origin);
    if (ItemObject_GetGroundTypeAt(probe, &probe.y) != 0) {
        probe.y += heightAdjustment;
        Vec3_Subtract_DestFirst(&probe, &probe, &origin);
        pitch = Vec3_ToPitch(&probe);
    } else {
        Vec3_Set(&probe, distance, 0.0f, 0.0f);
        TurnAndMove(probe, yaw, origin);
        if (ItemObject_GetGroundTypeAt(probe, &probe.y) != 0) {
            pitch = PitchBetween(probe, origin, heightAdjustment);
        }
    }
    return pitch;
}

inline float ItemObject::GetTornadoWidth() { return common.tornadoWidth; }

/* Called on a tornado: one step of the whirl of something it has caught, which
 * is at `offset` from it. The offset turns 18 x step degrees, rises by `step`
 * towards 50 x scale and its distance moves by step / 2 towards the funnel's
 * radius at that height (10 to 40 x scale, times its width). 1 once the
 * tornado is ending (or without one). */
int ItemObject::AdvanceWhirl(Vec *offset, float step)
{
    Vec position;
    float topY;
    float lowRadius;
    float highRadius;
    float nextRadius;
    if (this == 0 || offset == 0) {
        return 1;
    }
    Vec3_Copy(&position, &this->position);
    topY = 50.0f * scale;
    lowRadius = 10.0f * scale * GetTornadoWidth();
    highRadius = 40.0f * scale * GetTornadoWidth();
    if (Math_FAbs(topY - offset->y) < step) {
        offset->y = topY;
    } else if (offset->y < topY) {
        offset->y += step;
    } else {
        offset->y -= step;
    }
    float targetRadius = offset->y * ((highRadius - lowRadius) / topY) + lowRadius;
    float radius = Vec3_HorizontalMagnitude(offset);
    Vec3_ScaleXZ(offset, offset, 1.0f / radius);
    if (Math_FAbs(targetRadius - radius) < 0.5f * step) {
        nextRadius = targetRadius;
    } else if (radius < targetRadius) {
        nextRadius = radius + 0.5f * step;
    } else {
        nextRadius = radius - 0.5f * step;
    }
    Vec3_ScaleXZ(offset, offset, nextRadius);
    Vec2_RotateY(offset, offset, DEG_TO_RAD(18.0f * step));
    if (state == ITEM_STATE_REACT) return 1;
    return 0;
}

/* The velocity of an item the kart turned away (ITEMCOLL_DEFLECTED): half
 * the speed it had, straight away from the kart as seen from where the item
 * was a frame ago. */
void Item_DeflectFromKart(Vec *out, KartDriver *kart,
    Vec position, Vec direction)
{
    Vec approach;
    Vec kartPosition;
    Vec relativePosition;
    Vec3_Copy(&approach, &direction);
    Vec3_Magnitude(&approach);
    float yaw = Vec3_ToYaw(&approach);
    kart->GetRootPosition(&kartPosition);
    Vec3_Subtract_DestFirst(&relativePosition, &position, &direction);
    Vec2_RotateY(&approach, &approach, Angle_Wrap(
        -yaw + Vec3_HorizontalYawTo(&kartPosition, &relativePosition)));
    Vec3_Scale(0.5f, &approach, &approach);
    Vec3_Copy(out, &approach);
}

int KartDriver::CancelItem() {
    if (this != 0) {
        return hitReaction->CancelItem();
    }
    return -1;
}

void KartDriver::GrantItemIfBounded(int id, unsigned char force) {
    if (this != 0 && id != -1) {
        if ((unsigned char)ItemAliasTable_LookupSlotIndex((unsigned char)ItemAlias_DestToSource(id, 0)) < 0x44) {
            hitReaction->GrantItem(id, force);
        }
    }
}

/* Set the item off along `yaw`, following the slope of the ground ahead. */
inline void ItemObject::SetVelocityAlongGround(const Vec *origin, float yaw) {
    float firstHeight;

    Vec3_Set(&velocity, 0.0f, 0.0f, 10.0f);
    Vec2_RotateY(&velocity, &velocity, yaw);
    if (ItemObject_GetGroundTypeAt(*origin, &firstHeight) != 0) {
        float secondHeight;
        Vec probe;
        Vec3_Set(&probe, 0.0f, 0.0f, 20.0f);
        Vec2_RotateY(&probe, &probe, yaw);
        Vec3_Add_DestFirst(&probe, origin, &probe);
        if (ItemObject_GetGroundTypeAt(probe, &secondHeight) != 0) {
            firstHeight = origin->y - firstHeight;
            probe.y = secondHeight + firstHeight;
            Vec3_Subtract_DestFirst(&velocity, &probe, origin);
            Vec3_SetLength(&velocity, &velocity, 10.0f);
        }
    }
    firstHeight = Vec3_ToYaw(&velocity);
    Vec2_RotateY(&velocity, &velocity, -firstHeight);
    Vec2_RotateX(&velocity, &velocity, DEG_TO_RAD(-15.0f));
    Vec2_RotateY(&velocity, &velocity, firstHeight);
}

/* The blast of an item fired from the kart: turns the item along its
 * direction on the ground, throws six smoke pieces in random directions,
 * starts the bazooka blast effect where it is (relative to its driver's
 * kart) and plays SE_GROUND_EXPLOSION there. */
void ItemObject::SpawnGroundExplosionAndFX()
{
    if (this != 0) {
        DrawEffect *effect;
        rotation.y = Vec3_ToYaw(&common.dir);
        float yaw = rotation.y;
        Vec origin = position;
        SetVelocityAlongGround(&origin, yaw);
        for (int i = 0; i < 6; ++i) {
            effect = DrawEffect_SpawnDirect(Effect_SmokePiece_Update);
            if (effect != 0) {
                Vec3_Copy(&effect->pos, &position);
                Vec3_Set(&effect->vel, 0.0f, 0.0f, 1.0f);
                effect->Scatter(-180.0f, 180.0f);
                effect->work.smoke.size = SMOKE_SMALL;
                effect->work.driver = common.driver;
                Vec3_Set(&effect->work.offset, 1.0f, 1.0f, 1.0f);
            }
        }
        effect = DrawEffect_SpawnDirect(Effect_BazookaBlast_Update);
        if (effect != 0) {
            float inverseMatrix[4][4];
            common.driver->GetRootMatrix44(inverseMatrix, inverseMatrix);
            Mtx44_TransformVec3(&effect->work.offset, inverseMatrix, position);
            effect->work.driver = common.driver;
        }
        SoundMgr_PlaySE_Positional(SE_GROUND_EXPLOSION, position);
    }
}

/* Another jigen bakudan or kin already stuck on `target`. */
inline ItemObject *ItemObject::FindStuckOnTarget(KartDriver *target) {
    for (int i = 0; i < ITEM_OBJECT_SLOTS; i++) {
        ItemObject *item = &g_itemObjectManager.slots[i];
        if (item->inUse && item->released == 0 && item != this) {
            unsigned char kind = item->kind;
            if (kind == ITEM_JIGEN_BAKUDAN_SMALL || kind == ITEM_JIGEN_BAKUDAN_BIG ||
                kind == ITEM_HANDLE_KIN || kind == ITEM_MEMAI_KIN) {
                ItemWorkCommon *homing = &item->common;
                if (item->state == ITEM_STATE_ACTIVE && homing->target == target &&
                    homing->attached != 0) {
                    return item;
                }
            }
        }
    }
    return 0;
}

/* When this item sticks to `target`, the one stuck there before it is sent
 * off (JigenBakudanItem). */
void ItemObject::KnockOffStuckOnTarget(KartDriver *target) {
    ItemObject *item = FindStuckOnTarget(target);
    if (item != 0) {
        item->common.launch = ITEM_LAUNCH_RELEASE;
    }
}

/* A call of its own: with driver->GetItemCollision() in the two loops below
 * their registers differ (121 lines). GetItemCollision as a free function
 * taking a const KartDriver * fits the loops without this, but not
 * CheckCollision. They do nothing on ITEMCOLL_DEFLECTED and
 * ITEMCOLL_NO_HIT. */
static int ClassifyHit(const KartDriver *kart)
{
    return kart->GetItemCollision();
}

/* Hits every kart (but excluded) whose centre, 5 units above its root, is
 * within the item's radius + 5. */
void ItemObject::PropagateHitToDriversInRadius(KartDriver *excluded)
{
    if (this == 0) {
        return;
    }
    float radius = scale * g_itemDescriptorTable[sprite.modelIndex].radius;
    radius = 5.0f + radius;
    for (int i = 0; i < RACE_CONTEXT_SLOTS; i++) {
        RaceContextSlot *slot = GetRaceContextPtr()->GetIfAlive(i);
        if (slot == 0) {
            continue;
        }
        if (slot->IsRaceKart() || slot->type == RACESLOT_CPU_KART) {
            Matrix44 matrix;
            KartDriver *driver = slot->ownerKart;
            if (excluded != 0 && excluded == driver) {
                continue;
            }
            driver->GetRootMatrix44(matrix.m);
            Vec position = { 0.0f, 5.0f, 0.0f };
            Mtx44_TransformVec3(&position, matrix.m, position);
            if (Vec3_Distance(&this->position, &position) < radius) {
                switch (ClassifyHit(driver)) {
                case ITEMCOLL_HIT:
                    DispatchHit(0, &position, driver);
                    break;
                case ITEMCOLL_BLOCKED:
                    if (driver->itemBus != 0) {
                        driver->itemBus->OrMask(ITEMFX_HIT_BLOCKED);
                    }
                    break;
                case ITEMCOLL_DEFLECTED:
                    break;
                }
            }
        }
    }
}

/* ItemObject::PropagateHitToDriversInRadius without the distance check. */
void ItemObject::PropagateHitToAllDrivers(KartDriver *excluded)
{
    for (int i = 0; i < RACE_CONTEXT_SLOTS; i++) {
        RaceContextSlot *slot = GetRaceContextPtr()->GetIfAlive(i);
        if (slot == 0) {
            continue;
        }
        if (slot->IsRaceKart() || slot->type == RACESLOT_CPU_KART) {
            KartDriver *driver = slot->ownerKart;
            if (excluded != 0 && excluded == driver) {
                continue;
            }
            switch (ClassifyHit(driver)) {
            case ITEMCOLL_HIT:
                DispatchHit(0, &position, driver);
                break;
            case ITEMCOLL_BLOCKED:
                if (driver->itemBus != 0) {
                    driver->itemBus->OrMask(ITEMFX_HIT_BLOCKED);
                }
                break;
            case ITEMCOLL_DEFLECTED:
                break;
            }
        }
    }
}

void ItemObject::DecrementCategoryBudget() {
    if (this != 0) {
        common.driver->itemStats->DecrementForItem(kind);
    }
}

/* Places a held item at its driver's hand (hand joint (KARTJOINT_HAND)):
 * scaled by scale and the character's hand scale, raised by height (scaled)
 * plus the character's hand height, turned by yaw. mode is an ItemHoldMode. */
void Item_BuildLocalTransformFromHandJoint(float height, float yaw, float scale, ItemObject *self, int mode)
{
    if (self) {
        float root[4][4];
        float local[4][4];
        float adjust[4][4];
        switch (mode) {
        case ITEMHOLD_AS_IS: break;
        case ITEMHOLD_FADE_IN:
            self->FadeIn(0.1f);
            break;
        }
        float factor = self->common.driver->GetHeldItemScale();
        self->scale = scale * factor;
        self->common.driver->GetRootMatrix44(root);
        Vec rootPos;
        Mtx44_GetTranslation_ColMajor(&rootPos, root);
        Vec handPos;
        self->common.driver->GetJointTranslation(KARTJOINT_HAND, &handPos);
        MoveRootTo(local, root, rootPos, handPos);
        Matrix4_Identity(adjust);
        float offset = self->common.driver->GetVfxBindHeightOffset();
        Matrix4_PreMultiplyTranslation(0.0f, height * self->scale + offset, 0.0f, adjust, adjust);
        Matrix4_PreMultiplyRotY(yaw, adjust, adjust);
        Matrix4_Multiply(local, adjust, local);
        self->PlaceScaled(local, adjust);
    }
}

/* Puts a held item in its driver's hand (hand joint (KARTJOINT_HAND)): offset
 * and turned by rotation, scaled by baseScale and the character's hand scale.
 * mode is an ItemHoldMode. */
void ItemObject::HoldInHand(Vec offset, Vec rotation, int mode, float baseScale)
{
    Mtx44 root;
    Mtx44 work;
    Mtx44 local;
    Vec rootPosition;
    Vec jointPosition;

    if (this == 0) return;
    float scale = baseScale * common.driver->GetHeldItemScale();
    switch (mode) {
    case ITEMHOLD_AS_IS: this->scale = scale; break;
    case ITEMHOLD_FADE_IN:
        FadeIn(0.1f);
        this->scale = scale;
        break;
    case ITEMHOLD_GROW:
        Float_StepUp(&this->scale, scale / 10.0f, scale);
        break;
    }
    Mtx_TransposeToMtx44(root, *(Mtx *)common.driver->GetKartRootMtx());
    Mtx44_GetTranslation_ColMajor(&rootPosition, root);
    Mtx44_GetTranslation_RowMajor(&jointPosition,
        *(Mtx *)common.driver->GetJointByIdx(KARTJOINT_HAND));
    MoveRootTo(work, root, rootPosition, jointPosition);
    Matrix4_Identity(local);
    Matrix4_PreMultiplyRotX(rotation.x, local, local);
    Matrix4_PreMultiplyRotZ(rotation.z, local, local);
    Matrix4_PreMultiplyRotY(rotation.y, local, local);
    float height = common.driver->GetVfxBindHeightOffset();
    Matrix4_PreMultiplyTranslation(offset.x * this->scale, offset.y * this->scale + height,
                                   offset.z * this->scale, local, local);
    Matrix4_Multiply(work, local, work);
    PlaceScaled(work, local);
}

/* ItemObject::HoldInHand through SpriteSlot::PlaceInHand; mode 1
 * fades the item in. */
void ItemObject::HoldInHandEuler(Vec offset, Vec euler, int mode, float scale)
{
    if (this == 0) {
        return;
    }
    switch (mode) {
    case ITEMHOLD_AS_IS:
        break;
    case ITEMHOLD_FADE_IN:
        FadeIn(0.1f);
        break;
    }
    this->scale = scale * common.driver->GetHeldItemScale();
    sprite.PlaceInHand(common.driver, offset, euler, this->scale);
    PositionFromMatrix();
}

/* Holds an item on the item-set hand model (attachment, see
 * Item_BuildOrUpdateAttachTransform), raised by height and turned by yaw;
 * mode 1 fades it in. */
void ItemObject::HoldOnItemSetHand(ItemObject *attachment, int mode, float height, float yaw, float scale)
{
    Mtx44 attachmentTransform;
    Mtx44 localTransform;
    if (this == 0) {
        return;
    }
    switch (mode) {
    case ITEMHOLD_AS_IS:
        break;
    case ITEMHOLD_FADE_IN:
        FadeIn(0.1f);
        break;
    }
    this->scale = scale;
    Item_BuildOrUpdateAttachTransform(attachmentTransform, attachment,
        common.driver);
    Matrix4_FromScale(localTransform, this->scale);
    Matrix4_PreMultiplyRotY(yaw, localTransform, localTransform);
    Matrix4_PreMultiplyTranslation(0.0f, height * this->scale, 0.0f, localTransform, localTransform);
    Matrix4_Multiply(attachmentTransform, localTransform, attachmentTransform);
    sprite.SetMatrix(attachmentTransform);
    PositionFromMatrix();
}

/* A launch velocity of `length` along yaw, following the slope of the ground 20
 * units ahead, then tipped by `bend`. */
static void BendLaunchVelocity(Vec *velocity, Vec position,
    float yaw, float length, float bend)
{
    float heightA;
    Vec3_Set(velocity, 0.0f, 0.0f, length);
    Vec2_RotateY(velocity, velocity, yaw);
    if (ItemObject_GetGroundTypeAt(position, &heightA) != 0) {
        float heightB;
        Vec probe;
        Vec3_Set(&probe, 0.0f, 0.0f, 20.0f);
        Vec2_RotateY(&probe, &probe, yaw);
        Vec3_Add_DestFirst(&probe, &position, &probe);
        if (ItemObject_GetGroundTypeAt(probe, &heightB) != 0) {
            heightA = position.y - heightA;
            probe.y = heightB + heightA;
            Vec3_Subtract_DestFirst(velocity, &probe, &position);
            Vec3_SetLength(velocity, velocity, length);
        }
    }
    heightA = Vec3_ToYaw(velocity);
    Vec2_RotateY(velocity, velocity, -heightA);
    Vec2_RotateX(velocity, velocity, bend);
    Vec2_RotateY(velocity, velocity, heightA);
}

inline void ItemObject::ClampLaunchPosition(KartDriver *kart, Vec position,
    float matrix[4][4], float inverse[4][4]) {
    Vec localPosition;
    Vec3_Copy(&localPosition, &position);
    kart->GetRootMatrix44(matrix, inverse);
    Mtx44_TransformVec3(&localPosition, inverse, localPosition);
    localPosition.x = 0.0f;
    Mtx44_TransformVec3(&this->position, matrix, localPosition);
}

/* Starts an item thrown from its driver's kart: turned along its direction,
 * its velocity bent to land distance ahead (plus how far the hand, hand joint
 * (KARTJOINT_HAND), is in front of origin), its position kept clear of the
 * kart. */
void Item_InitLaunchFromKart(float distance, float bend, ItemObject *self, const Vec *origin)
{
    if (self != 0) {
        float inverse[4][4];
        float matrix[4][4];
        self->sprite.alpha = 1.0f;
        self->rotation.y = Vec3_ToYaw(&self->common.dir);
        if (origin != 0) {
            Vec jointRelative;
            Mtx44_GetTranslation_RowMajor(&jointRelative,
                self->common.driver->GetJointByIdx(KARTJOINT_HAND));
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
        KartDriver *kart = self->common.driver;
        self->ClampLaunchPosition(kart, self->position, matrix, inverse);
    }
}

/* Speeds the item up by `increment` to at most maxSpeed, keeping its
 * direction (its own heading when it stands still); it stops when the
 * speed falls to 0. */
void ItemObject::AccelClampVelocity(float maxSpeed, float increment)
{
    if (this == 0) {
        return;
    }
    float speed = Vec3_Magnitude(&velocity);
    float nextSpeed = speed + increment;
    KeepAtMost(nextSpeed, maxSpeed);
    if (0.0f < nextSpeed) {
        if (0.0f < speed) {
            Vec3_Scale((1.0f / speed) * nextSpeed, &velocity, &velocity);
        } else {
            Vec3_Set(&velocity, 0.0f, 0.0f, nextSpeed);
            Vec2_RotateY(&velocity, &velocity, rotation.y);
        }
    } else {
        Vec3_Set(&velocity, 0.0f, 0.0f, 0.0f);
    }
}

/* Turns the velocity towards the target HomingSteerAngle finds. The
 * heading steered from is *yaw, which gets the new one, or without it the
 * velocity's. */
void ItemObject::HomingScanAndSteer(float *yaw, int scanEnabled)
{
    float currentYaw;
    if (this == 0) {
        return;
    }
    if (yaw != 0) {
        currentYaw = *yaw;
    } else {
        currentYaw = Vec3_ToYaw(&velocity);
    }
    Vec origin = position;
    float adjustment = HomingSteerAngle(&origin, currentYaw, scanEnabled);
    if (adjustment) {
        Vec2_RotateY(&velocity, &velocity, adjustment);
        if (yaw != 0) {
            *yaw = Vec3_ToYaw(&velocity);
        }
    }
}

/* Moves the scale a tenth of the way to `scalar`. */
void ItemObject::EaseScale(float scalar)
{
    if (this != 0) {
        scale = 0.9f * scale + 0.1f * scalar;
    }
}

/* Whether this frame's move runs into a wall. With wallResponse set the
 * item bounces off it instead (0). A hit writes the normal and point and
 * lets the driver's voice react, except for the black shells and the big
 * Jigen Bakudan. */
int ItemObject::CheckWallCollision(Vec *outNormal, Vec *outHitPosition)
{
    Vec nextPosition;
    Vec normal;
    Vec hitPosition;
    if (this == 0) {
        return 0;
    }
    Vec3_Add_DestFirst(&nextPosition, &position, &velocity);
    if (ItemObject_RaycastWall(position, nextPosition, &hitPosition, &normal) != 0) {
        if (common.wallResponse != 0) {
            Vec3_ReflectKeepLength(&velocity, velocity, normal);
            return 0;
        }
        if (outNormal != 0) {
            Vec3_Copy(outNormal, &normal);
        }
        if (outHitPosition != 0) {
            Vec3_Copy(outHitPosition, &hitPosition);
        }
        if (kind != ITEM_BLACK_KOURA && kind != ITEM_TRIPLE_KURO_KOURA && kind != ITEM_JIGEN_BAKUDAN_BIG) {
            RaceVoice_OnItemHitWall(common.driver);
        }
        return 1;
    }
    return 0;
}

/* An item hitting a wall: plays its sound and the hit flash, reflects its
 * velocity off the wall at the same length (Vec3_ReflectKeepLength), scales
 * the horizontal part by horizontalScale, sets the vertical one to
 * verticalVelocity, and turns it back by what its heading is more than 60
 * degrees off the normal's reverse yaw. */
void Item_BounceOffWall(float horizontalScale, float verticalVelocity, ItemObject *self, Vec normal,
                        unsigned int sound, signed char effect)
{
    if (self == 0) {
        return;
    }
    SoundMgr_PlaySE_Positional(sound, self->position);
    DrawEffect_WallHitFlash_Spawn(self->position, self->velocity, effect,
        normal);
    Vec3_ReflectKeepLength(&self->velocity, self->velocity, normal);
    self->Bounce(verticalVelocity, horizontalScale);
    float wallYaw = Angle_Wrap(DEG_TO_RAD(180.0f) + Vec3_ToYaw(&normal));
    float yawDifference = Angle_Wrap(Vec3_ToYaw(&self->velocity) - wallYaw);
    if (DEG_TO_RAD(60.0f) < Math_FAbs(yawDifference)) {
        if (0.0f < yawDifference) {
            Angle_TurnBackBy(yawDifference, 60.0f);
        } else {
            Angle_TurnBy(yawDifference, 60.0f);
        }
        Vec2_RotateY(&self->velocity, &self->velocity, -yawDifference);
    }
}

/* Turns velocity toward direction and keeps its speed. */
static inline void TurnAlong(Vec &velocity, Vec &direction) {
    float speed = Vec3_Magnitude(&velocity);
    float inverseLength = 1.0f / Vec3_Magnitude(&direction);
    Vec3_Scale(inverseLength * speed, &velocity, &direction);
}

/* Bends the item's velocity to follow the ground: aims it, at the same
 * speed, at the point *height above the ground under its next position,
 * with *height easing towards targetHeight by heightStep a frame. 0 (the
 * velocity unchanged) in a warp zone or with no ground ahead. */
int Item_FollowGround(float targetHeight, float heightStep, ItemObject *self, float *height)
{
    Vec nextPosition;
    float groundY;
    if (self == 0) {
        return 0;
    }
    WarpDashMgr *manager = WarpDashMgr_GetInstance(0);
    if (manager->FindWarpZone(self->position.x, self->position.y,
        self->position.z) != -1) {
        return 0;
    }
    if (manager->FindDashZone(self->position.x, self->position.y,
        self->position.z) != -1) {
        return 0;
    }
    Vec3_Add_DestFirst(&nextPosition, &self->position, &self->velocity);
    if (ItemObject_GetGroundTypeAt(nextPosition, &groundY) != 0) {
        Float_StepTo(height, targetHeight, heightStep);
        nextPosition.y = groundY + *height;
        Vec3_Subtract_DestFirst(&nextPosition, &nextPosition, &self->position);
        TurnAlong(self->velocity, nextPosition);
        return 1;
    }
    return 0;
}

/* Stops a falling item clearance (times its scale) above the ground: when
 * this frame's fall would take it lower it is put there and *landed is 1.
 * 1 over ground (with its height in *outGroundY), 0 in a warp zone or with
 * no ground under it. */
int ItemObject::AdvanceFallingDrop(float clearance, int *landed, float *outGroundY)
{
    if (this != 0) {
        float groundY;
        WarpDashMgr *manager = WarpDashMgr_GetInstance(0);
        if (manager->FindWarpZone(position.x, position.y, position.z) != -1) {
            return 0;
        }
        if (manager->FindDashZone(position.x, position.y, position.z) != -1) {
            return 0;
        }
        if (ItemObject_GetGroundTypeAt(position, &groundY) != 0) {
            float minimumY;
            if (position.y + velocity.y <
                (minimumY = clearance * scale + groundY)) {
                position.y = minimumY;
                if (landed != 0) {
                    *landed = 1;
                }
            } else if (landed != 0) {
                *landed = 0;
            }
            if (outGroundY != 0) {
                *outGroundY = groundY;
            }
            return 1;
        }
        return 0;
    }
    /* No this: the target returns what it was given (r3 untouched), as a
     * function that ends without a return statement does. */
    return (int)this;
}

/* A thrown item's step over the ground: *height moves to targetHeight by
 * heightStep, and the velocity follows the ground at that height, or falls
 * by gravity where the ground drops away. 0 in a warp or dash zone and
 * where there is no ground. */
int ItemObject::AdvanceProjectileGravity(float *height, float targetHeight, float heightStep, float gravity)
{
    if (this != 0) {
        Vec nextPosition;
        float groundY;
        WarpDashMgr *manager = WarpDashMgr_GetInstance(0);
        if (manager->FindWarpZone(position.x, position.y, position.z) != -1) {
            return 0;
        }
        if (manager->FindDashZone(position.x, position.y, position.z) != -1) {
            return 0;
        }
        Vec3_Add_DestFirst(&nextPosition, &position, &velocity);
        if (ItemObject_GetGroundTypeAt(nextPosition, &groundY) != 0) {
            Float_StepTo(height, targetHeight, heightStep);
            nextPosition.y = groundY + *height;
            Vec3_Subtract_DestFirst(&nextPosition, &nextPosition, &position);
            float pitch = Vec3_ToPitch(&nextPosition);
            if (Vec3_ToPitch(&velocity) < pitch) {
                velocity.y += gravity;
                if (0.0f < velocity.y) {
                    velocity.y *= 0.8f;
                }
            } else {
                TurnAlong(velocity, nextPosition);
            }
            return 1;
        }
        return 0;
    }
    /* No this: the target returns what it was given (r3 untouched), as a
     * function that ends without a return statement does. */
    return (int)this;
}

/* Whirls with the tornado that caught this item (hitBy) at *off from it (see
 * AdvanceWhirl), spinning by spinX and spinY; once the tornado is ending or
 * keep is 0 it fades out, and 1 means it has. */
int ItemObject::WhirlInTornado(Vec *off, unsigned int keep, float spinX, float spinY)
{
    if (this == 0) {
#ifdef __MWERKS__
        return; /* returns this, which is null */
#else
        return 0;
#endif
    }
    int lost = hitBy->AdvanceWhirl(off, 1.0f);
    if ((lost || keep == 0) && FadeStep(0.05f)) {
        sprite.alpha = 0.0f;
        return 1;
    }
    Vec3_Add_DestFirst(&position, &hitBy->position, off);
    Angle_Turn(rotation.x, spinX);
    Angle_Turn(rotation.y, spinY);
    return 0;
}

/* Pulls the item into teresa joint (KARTJOINT_TERESA) of the kart
 * common.target, *progress rising by 0.02 a frame: it moves that part of the
 * way, shrinks from tetherScale and spins by spinX / spinY. At the end the
 * kart is given the item (its hit alias) and the result is 1, as it is with
 * no item. */
int Item_PullIntoTeresaJoint(float tetherScale, float spinX, float spinY, ItemObject *self, float *progress)
{
    Vec jointPosition;
    if (self == 0) {
        return 1;
    }
    if (*progress == 1.0f) {
        return 1;
    }
    *progress += 0.02f;
    if (1.0f < *progress) {
        *progress = 1.0f;
        self->scale = 0.0f;
        self->common.target->GrantItemIfBounded(ItemAlias_HitRemapLookup(self->kind), 0);
        return 1;
    }
    KartDriver_GetTeresaJointPos(&jointPosition, self->common.target);
    Vec3_Subtract_DestFirst(&self->velocity, &jointPosition, &self->position);
    Vec3_Scale(*progress, &self->velocity, &self->velocity);
    self->scale = tetherScale * (1.0f - *progress);
    Angle_Turn(self->rotation.x, spinX);
    Angle_Turn(self->rotation.y, spinY);
    return 0;
}

/* The item hit its target kart and rebounds: steps it back two frames, stops it
 * (its velocity goes to oldVelocity) and puts it 13 units from the kart, where
 * it slides for 6 frames (not on a CPU kart, nor in first person view). */
void ItemObject::PrepareHitRebound(Vec *offset, Vec *oldVelocity, unsigned int *slideTimer)
{
    Vec kartPosition;
    if (this == 0) {
        return;
    }
    common.target->GetRootPosition(&kartPosition);
    Vec3_Subtract_DestFirst(&position, &position, &velocity);
    Vec3_Subtract_DestFirst(&position, &position, &velocity);
    Vec3_Copy(oldVelocity, &velocity);
    Vec3_Set(&velocity, 0.0f, 0.0f, 0.0f);
    Vec3_Subtract_DestFirst(offset, &position, &kartPosition);
    Vec3_SetLength(offset, offset, 13.0f);
    if (common.target->IsRacer()) {
        *slideTimer = 6;
    } else {
        *slideTimer = 0;
    }
    if (common.target->InFirstPersonView()) {
        *slideTimer = 0;
    }
}

/* Moves pos half a unit along dir, on the ground plane. */
void Item_NudgeAlongXZ(ItemObject *owner, Vec *pos, Vec dir)
{
    Vec step;
    if (owner == 0) {
        return;
    }
    float mag = Vec3_Magnitude(&dir);
    if (!mag) {
        return;
    }
    Vec3_Scale(0.5f * (1.0f / mag), &step, &dir);
    step.y = 0.0f;
    Vec3_Add_DestFirst(pos, pos, &step);
}

/* The point 15 units (Wario x1.1, Bowser and DK x1.2) from the driver's
 * kart towards target on the ground plane, at target's height; straight
 * along world z when target is right above or below. */
void Item_PointTowardFromKart(Vec *out, Vec target, KartDriver *driver)
{
    Vec kartPos;
    Vec toTarget;
    driver->GetRootPosition(&kartPos);
    Vec3_Subtract_DestFirst(&toTarget, &target, &kartPos);
    float mag = Vec3_HorizontalMagnitude(&toTarget);
    float reach = 15.0f * driver->GetKartSizeFactor();
    if (mag) {
        mag = 1.0f / mag;
        Vec3_ScaleXZ(&toTarget, &toTarget, mag * reach);
    } else {
        Vec3_Set(&toTarget, 0.0f, toTarget.y, reach);
    }
    Vec3_Add_DestFirst(out, &kartPos, &toTarget);
}

/* Empties the registry of items lying on the course. */
void ItemHitRegistry_Reset(void) {
    for (int i = 0; i < ITEM_HIT_SLOTS; i++) {
        g_itemHitRegistry[i].item = 0;
        g_itemHitRegistry[i].marked = 0;
        g_itemHitRegistry[i].kind = -1;
    }
    g_itemHitTotal = 0;
    g_registeredGabyouCount = 0;
    g_registeredRallyXHitCount = 0;
    g_registeredKannsyakuDamaCount = 0;
}

/* Counts an item that lies in groups of `group`: each group is one hit. */
static inline void CountHit(int &count, int group) {
    count++;
    if (count % group == 0) {
        g_itemHitTotal++;
    }
}

/* The same for an item that goes. Original bug: of 4 the first to go takes the
 * group's hit with it, and a group never filled still gives one back. */
static inline void UncountHit(int &count, int group) {
    count--;
    if (count % group == 0) {
        g_itemHitTotal--;
    }
}

/* Marks entries whose item is gone (and drops them), and marks the oldest ones
 * while more than 3 are counted, so that their items go (RemoveHitEntry then
 * answers 1). Three tacks or Rally-X shots, or five firecrackers, count as one.
 * Original bugs: the counts are kept by the kind the slot's item has now, also
 * when that is another item in a reused slot; and see UncountHit
 * (original_bugs.md). */
void ItemHitRegistry_PruneStale(void) {
    for (int i = 0; i < ITEM_HIT_SLOTS; i++) {
        ItemObject *other = g_itemHitRegistry[i].item;

        if (other == 0) {
            continue;
        }
        unsigned char stale = 1;
        if (other->inUse != 0 && other->kind == g_itemHitRegistry[i].kind) {
            stale = 0;
        }
        if (g_itemHitTotal > 3 || stale == 1) {
            g_itemHitRegistry[i].marked = 1;
            if (other->kind == ITEM_GABYOU || other->kind == ITEM_TRIPLE_GABYOU) {
                UncountHit(g_registeredGabyouCount, 3);
            } else if (other->kind == ITEM_RARRY_X_HIT) {
                UncountHit(g_registeredRallyXHitCount, 3);
            } else if (other->kind == ITEM_KANNSYAKU_DAMA) {
                UncountHit(g_registeredKannsyakuDamaCount, 5);
            } else {
                g_itemHitTotal--;
            }
            if (stale == 1) {
                g_itemHitRegistry[i].item = 0;
            }
        }
    }
}

/* The item kinds that are counted on the course (the registry below looks a
 * kind up here). What params mean is not known. */
const ItemKindDef g_itemHitKinds[24] = {
    { ITEM_HARISENBON, 1, 1, 2, 3, 1 },
    { ITEM_BANANA, 1, 1, 2, 3, -1 },
    { ITEM_GOLD_BANANA, 1, 1, 2, 3, -1 },
    { ITEM_JUMBO_BANANA, 1, 1, 2, 3, -1 },
    { ITEM_BANANA_HOU_2_HIT, 1, 1, 2, 3, -1 },
    { ITEM_DOKU_BANANA_HOU_2_HIT, 1, 1, 2, 3, -1 },
    { ITEM_DOSSUN, 1, 1, 3, -1, -1 },
    { ITEM_ENRAKU_HIT, 1, 1, -1, -1, -1 },
    { ITEM_KINOKO_NO_KONA_HIT, 1, 1, -1, -1, -1 },
    { ITEM_ONARA_HIT, 1, 1, -1, -1, -1 },
    { ITEM_BLOCK_L, 1, 1, 2, 2, -1 },
    { ITEM_BLOCK_M, 1, 1, 2, 2, -1 },
    { ITEM_GABYOU, 3, 1, 1, 3, -1 },
    { ITEM_NEBANEBA_OIL, 1, 1, 2, 4, -1 },
    { ITEM_BOM_HEI, 1, 1, 2, 2, -1 },
    { ITEM_PAKKUN_FLOWER, 1, 1, 3, 2, -1 },
    { ITEM_RARRY_X_HIT, 3, 1, 1, -1, -1 },
    { ITEM_KANNSYAKU_DAMA, 5, 1, 1, 2, -1 },
    { ITEM_NAZO_NO_TAMAGO, 1, 1, 2, 2, -1 },
    { ITEM_NISE_MARIO_COIN, 1, 1, 1, 2, -1 },
    { ITEM_BAGUBAGUTI, 1, 1, 1, 2, -1 },
    { ITEM_NEZUMI_BAKUDAN, 1, 1, 1, 2, -1 },
    { ITEM_BIKURI_HAKO, 1, 1, 1, 2, -1 },
    { ITEM_TERESA, 1, -1, -1, -1, -1 },
};

/* Enters an item of a kind in g_itemHitKinds (1; 0 for other kinds or a
 * full registry) and counts it. */
int ItemObject::AddHitEntry() {
    int i;

    int found = -1;
    for (i = 0; i < 24; i++) {
        if (kind == g_itemHitKinds[i].kind) {
            found = i;
            break;
        }
    }
    if (found < 0) {
        return 0;
    }

    for (i = 0; i < ITEM_HIT_SLOTS; i++) {
        if (g_itemHitRegistry[i].item == this) {
            return 1;
        }
        if (g_itemHitRegistry[i].item == 0) {
            g_itemHitRegistry[i].item = this;
            g_itemHitRegistry[i].marked = 0;
            g_itemHitRegistry[i].kind = kind;
            if (kind == ITEM_GABYOU || kind == ITEM_TRIPLE_GABYOU) {
                CountHit(g_registeredGabyouCount, 3);
            } else if (kind == ITEM_RARRY_X_HIT) {
                CountHit(g_registeredRallyXHitCount, 3);
            } else if (kind == ITEM_KANNSYAKU_DAMA) {
                CountHit(g_registeredKannsyakuDamaCount, 5);
            } else {
                g_itemHitTotal++;
            }
            return 1;
        }
    }
    return 0;
}

/* 1 when the item has to go: it was marked (its entry is then removed) or
 * is not entered at all; 0 while it may stay. Gives the count in
 * outTotal. */
unsigned char ItemObject::RemoveHitEntry(int unused, int *outTotal) {
    if (outTotal != 0) {
        *outTotal = g_itemHitTotal;
    }

    for (int i = 0; i < ITEM_HIT_SLOTS; i++) {
        if (g_itemHitRegistry[i].item == this) {
            if (g_itemHitRegistry[i].marked == 0) {
                return 0;
            }
            for (int j = i; j < ITEM_HIT_SLOTS - 1; j++) {
                g_itemHitRegistry[j].item = g_itemHitRegistry[j + 1].item;
                g_itemHitRegistry[j].marked = g_itemHitRegistry[j + 1].marked;
                g_itemHitRegistry[j].kind = g_itemHitRegistry[j + 1].kind;
            }
            g_itemHitRegistry[ITEM_HIT_SLOTS - 1].item = 0;
            g_itemHitRegistry[ITEM_HIT_SLOTS - 1].marked = 0;
            g_itemHitRegistry[ITEM_HIT_SLOTS - 1].kind = -1;
            return 1;
        }
    }
    return 1;
}

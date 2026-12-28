/* 0x800D8840..0x800DD5FC: the item code every item kind shares: homing,
 * collision with karts and the hit dispatch (ItemCollision_Check,
 * ItemHit_Dispatch), the held item's size and attach transform per character,
 * ground probes, launch and flight steps, wall bounces, hits spread to the
 * karts around, and the hit registry (ItemHitRegistry_*). */
#include "game/types/Matrix44.h"
#include "game/ItemFinish.h"
#include "game/types/MtxTypes.h"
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
/* The shared speed curve table opens the unit's .rodata (0x8032D9C8); the
 * file is built with read-only strings (-rostr). */
#include "game/speed_curves.h"
#include "game/types/Vec.h"
#include "game/types/Float3.h"
#include "game/RaceContext.h"
#include "game/DrawEffectSpawn.h"
#include "game/DrawEffectPool.h"
#include "game/DrawEffectAccess.h"
#include "game/KartItem.h"
#include "game/MathInline.h"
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
#include "game/types/CameraView.h"
#include "game/types/ItemClassRow.h"
#include "game/Item.h"
#include "game/ItemClassTable.h"
#include "game/types/mem_fns.h"
#include "game/HitMessageOverlay.h"
#include "game/RankLog.h"
#include "game/types/teSingleton.h"
#include "game/types/VfxSlot.h"

/* The items currently registered against a kart, with per-kind counters. */
typedef struct ItemHitEntry {
    ItemObject *item;       /* 0x0 */
    unsigned char flag;  /* 0x4 */
    int kind;            /* 0x8 */
} ItemHitEntry;

enum { ITEM_HIT_SLOTS = 64 };
ItemHitEntry g_itemHitRegistry[ITEM_HIT_SLOTS];

int g_itemHitTotal;
int g_registeredGabyouCount;
int g_registeredRallyXHitCount;
int g_registeredKannsyakuDamaCount;

/* In no header (DrawEffectCallbacks.cpp, which defines it, declares it
 * itself); the velocity passed is not used. */
extern "C" void DrawEffect_WallHitFlash_Spawn(Vec position, Vec velocity,
signed char effect, Vec normal);

static float ItemHoming_GetTargetYaw(const Vec *origin, struct KartDriver *driver)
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
    KartDriver *bestDriver;
    int index;
    struct KartDriver *driver;
    float bestAngle;
    float angle;
    Vec candidatePosition;
    bestDriver = 0;
    index = 0;
    for (; index < RACE_CONTEXT_SLOTS; index++) {
        RaceContextSlot *slot = GetRaceContextPtr()->GetIfAlive(index);
        if (slot != 0 && ((unsigned int)slot->type <= RACESLOT_KART_LAST || slot->type == RACESLOT_CPU_KART)) {
            driver = slot->ownerKart;
            if (owner == 0 || owner != driver) {
                float distance;
                Mtx44_GetTranslation_RowMajor(&candidatePosition,
                    driver->GetKartRootMtx());
                angle = FAbs_FloatAsDouble(Angle_Wrap(
                    Vec3_HorizontalYawTo(&scanOrigin, &candidatePosition) - currentYaw));
                distance = Vec3_HorizontalDistance(&scanOrigin, &candidatePosition);
                if (angle < 0.785398f && distance < 300.0f &&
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
        int index;
        for (index = 0; index < 3; index++) {
            Vec avoidProbe;
            Vec avoidHit;
            Vec avoidNormal;
            /* How far ahead each probe reaches, and to which side (in units of 45 degrees). */
            Float3 probeDistances = { { 15.0f, 15.0f, 50.0f } };
            Float3 turnFactors = { { 0.0f, 1.0f, -1.0f } };
            Vec3_Set(&avoidProbe, 0.0f, 0.0f,
                probeDistances.value[index]);
            Vec2_RotateY(&avoidProbe, &avoidProbe, Angle_Wrap(
                0.017453289f * (45.0f * turnFactors.value[index]) + currentYaw));
            Vec3_Add_DestFirst(&avoidProbe, origin, &avoidProbe);
            if (ItemObject_RaycastWall(*origin, avoidProbe,
                &avoidHit, &avoidNormal) != 0) {
                float relativeYaw;
                currentYaw -= Vec3_ToYaw(&avoidNormal);
                relativeYaw = Angle_Wrap(currentYaw);
                if (0.0f < Angle_Wrap(currentYaw)) {
                    return Angle_Wrap(1.570796f - relativeYaw);
                }
                return Angle_Wrap(-1.570796f - relativeYaw);
            }
        }
    }
    return 0.0f;
}

/* The kart the item touched (its hit-registry slot), or 0. */
static KartDriver *ItemHit_GetContactKart(ItemObject *self)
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
    return GetRaceContextPtr()->GetIfAlive(slot)->targetKart;
}

/* ---- ItemCollision_Check ---- */
static int ItemCollision_IsContactActive(ItemObject *self)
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
    r = 0.05f * (self->scale * g_itemDescriptorTable[self->sprite.modelIndex].radius);
    if (r < 1.0f) {
        r = 1.0f;
    }
    GetRaceContextPtr()->GetIfAlive(slot)->scale = r;
    if (GetRaceContextPtr()->GetIfAlive(w->contactSlot)->phase == RACESLOT_PHASE_LOCKED) {
        if (w->contactState == 1) {
            return 1;
        }
        return 0;
    }
    return 0;
}

/* How an item meets this kart: blocked while unhittable, already hit or
 * shielded, deflected by the reflecting shield, passed through while a
 * ghost (ITEMFX_REIKONKA), else hit. */
inline int KartDriver::CheckItemCollision() {
    ItemEffectBus *st = itemBus;

    if (st->HasFlag(ITEMFX_UNHITTABLE)) {
        return ITEMCOLL_BLOCKED;
    }
    if (st->HasFlag(ITEMFX_ITEM_HIT)) {
        return ITEMCOLL_BLOCKED;
    }
    if (st->HasFlag(ITEMFX_SHIELD)) {
        return ITEMCOLL_BLOCKED;
    }
    if (st->HasFlag(ITEMFX_HANSYA_SHIELD)) {
        return ITEMCOLL_DEFLECTED;
    }
    if (st->HasFlag(ITEMFX_REIKONKA)) {
        return ITEMCOLL_NO_HIT;
    }
    return ITEMCOLL_HIT;
}

/* Counts the hit for the thrower's results (clRankLog), when a player kart
 * (slot 0 to 3) threw it. */
inline void ItemObject::LogHit(int ownerSlot) {
    ItemWorkCommon *w = &common;
    struct clRankLog *log = teSingleton<clRankLog>::GetInstance();

    if (log != 0 && ownerSlot >= 0 && ownerSlot <= 3) {
        int t = w->driver->slot;
        log->OnItemHitKart(t, ItemClass_GetCategory(kind));
    }
}

/* Kart slot 0 to 3: a kart there that has reached the goal is no longer
 * hit (ItemCollision_Check). */
static int ItemCollision_IsRacer(KartDriver *kart)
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

/* ItemCollision_Check (0x800DD1EC): resolve the item's hit-registry slot to
 * the kart it touched and classify the contact from the kart's status flags.
 * Returns an ItemCollisionResult (never ITEMCOLL_HELD). */
extern "C" int ItemCollision_Check(ItemObject *self)
{
    ItemWorkCommon *w;
    KartDriver *kart;
    int result;
    ItemEffectBus *st;
    int ownerSlot;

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
    result = kart->CheckItemCollision();
    st = kart->itemBus;
    if (self != 0 && kart != 0) {
        switch (result) {
        case ITEMCOLL_BLOCKED:
            if (st->HasFlag(ITEMFX_SHIELD)) {
                SoundMgr_PlaySE_Positional(0xD4, self->position, 0);
            }
        case ITEMCOLL_DEFLECTED:
            if (st != 0) {
                st->OrMask(ITEMFX_HIT_BLOCKED);
            }
            break;
        case ITEMCOLL_HIT:
            if (w->active == 0 || w->hitCooldown != 0) {
                if (w->driver != 0) {
                    ownerSlot = w->driver->GetSlot();
                    if (ownerSlot != kart->slot) {
                        w->driver->Cheer(kart->raceSlot);
                    }
                    w->driver->hitReaction->PlayHitSE(kart, self->kind);
                    self->LogHit(ownerSlot);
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

/* Apply a hit item's effect to its target kart by the collision result:
 * ITEMCOLL_BLOCKED and ITEMCOLL_DEFLECTED set ITEMFX_HIT_BLOCKED (a block
 * by ITEMFX_SHIELD also plays SE 0xD4); ITEMCOLL_HIT knocks the
 * target down, plays the owner's hit SE and logs the hit (clRankLog). */
extern "C" void KartItem_ApplyEffectToTarget(ItemObject *item, KartDriver *target, int collision)
{
    ItemEffectBus *bus;

    if (item == 0 || target == 0) {
        return;
    }
    bus = target->itemBus;
    switch (collision) {
    case ITEMCOLL_BLOCKED:
        if (bus->HasFlag(ITEMFX_SHIELD)) {
            SoundMgr_PlaySE_Positional(0xD4, item->position, 0);
        }
    case ITEMCOLL_DEFLECTED:
        if (bus != 0) {
            bus->OrMask(ITEMFX_HIT_BLOCKED);
        }
        break;
    case ITEMCOLL_HIT: {
        int logSlot;
        KartDriver *owner;
        int ownerSlot;
        struct clRankLog *log;

        if (item->common.active && item->common.hitCooldown == 0) {
            break;
        }
        owner = item->common.driver;
        if (owner == 0) {
            break;
        }
        ownerSlot = owner->slot;
        if (ownerSlot != target->slot) {
            owner->Cheer(target->raceSlot);
        }
        item->common.driver->hitReaction->PlayHitSE(target, item->kind);
        log = teSingleton<clRankLog>::GetInstance();
        if (log != 0 && ownerSlot >= 0 && ownerSlot <= 3) {
            logSlot = item->common.driver->slot;
            log->OnItemHitKart(logSlot, ItemClass_GetCategory(item->kind));
        }
        break;
    }
    }
}

/* How an item that reaches this kart meets it (enum ItemCollisionResult):
 * blocked while unhittable, already hit or shielded, deflected by the
 * reflecting shield, no hit as a ghost (ITEMFX_REIKONKA). */
int KartDriver::GetItemCollision()
{
    ItemEffectBus *ise = this->itemBus;
    unsigned char hit = ise->HasFlag(ITEMFX_UNHITTABLE);

    if (hit) {
        return ITEMCOLL_BLOCKED;
    }
    if (ise->HasFlag(ITEMFX_ITEM_HIT)) {
        return ITEMCOLL_BLOCKED;
    }
    if (ise->HasFlag(ITEMFX_SHIELD)) {
        return ITEMCOLL_BLOCKED;
    }
    if (ise->HasFlag(ITEMFX_HANSYA_SHIELD)) {
        return ITEMCOLL_DEFLECTED;
    }
    if (ise->HasFlag(ITEMFX_REIKONKA)) {
        return ITEMCOLL_NO_HIT;
    }
    return ITEMCOLL_HIT;
}

static int Kart_EffectsEnabled(KartDriver *kart)
{
    if (kart == 0) {
        return 0;
    }
    if (kart->effectsEnabled != 0) {
        return 1;
    }
    return 0;
}

static unsigned char Kart_InFirstPersonView(KartDriver *kart)
{
    if (kart == 0) {
        return 0;
    }
    if (Kart_EffectsEnabled(kart)) {
        if (g_firstPersonView) {
            return 1;
        }
        return 0;
    }
    return 0;
}

/* ItemHit_Dispatch (0x800DCA70): deliver an item hit to the kart it touched
 * (explicit kart, or the one in the item's hit-registry slot), show the hit
 * message, work out the impact point and spawn the hit effect there. */
extern "C" void ItemHit_Dispatch(ItemObject *self, signed char kind, Vec *pos, KartDriver *kart)
{
    ItemWorkCommon *w;
    ItemObject copy;
    Vec out;
    Vec kartPos;
    Vec itemPos;
    Vec toKart;
    Vec kartCenter;
    Vec fromKart;
    KartDriver *target;
    int hit;
    unsigned char alias;
    unsigned char flag;
    float radius;
    float dist;
    float charaScale;
    float scale;
    DrawEffect *fx;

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
        alias = ItemAlias_SourceToDest((unsigned char)ItemAlias_HitRemapLookup(self->kind));
        if (self->kind == ITEM_BOMB_EXPLOSION) {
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
        if (self->kind == ITEM_HIGH_BEAM || self->kind == ITEM_HIGH_BEAM_HIT) {
            flag = 0;
        }
        HitMessageOverlay_Show(w->driver, target, flag);
        target->RecordItemHit(self->kind, self->sprite.modelIndex);
    }
    if (pos == 0) {
        Mtx44_GetTranslation_RowMajor(&kartPos, target->GetKartRootMtx());
        if (g_itemDescriptorTable[self->sprite.modelIndex].hasJoint) {
            if (!JointByName_GetWorldPosition(&itemPos, &self->sprite, g_itemDescriptorTable[self->sprite.modelIndex].joint)) {
                Vec3_Copy(&itemPos, &self->position);
            }
        } else {
            Vec3_Copy(&itemPos, &self->position);
        }
        radius = self->scale * g_itemDescriptorTable[self->sprite.modelIndex].radius;
        if (radius < 0.0f) {
            radius = 1.0f;
        }
        Vec3_Subtract_DestFirst(&toKart, &kartPos, &itemPos);
        dist = Vec3_Magnitude(&toKart);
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
    if (target != 0) {
        Mtx44_GetTranslation_RowMajor(&kartCenter, target->GetKartRootMtx());
        kartCenter.y += 5.0f;
        Vec3_Subtract_DestFirst(&fromKart, &out, &kartCenter);
        dist = Vec3_HorizontalMagnitude(&fromKart);
        switch ((unsigned int)target->chara) {
        case CHARA_MARIO:
            charaScale = 1.0f;
            break;
        case CHARA_LUIGI:
            charaScale = 1.0f;
            break;
        case CHARA_WARIO:
            charaScale = 1.1f;
            break;
        case CHARA_PEACH:
            charaScale = 1.0f;
            break;
        case CHARA_BOWSER:
            charaScale = 1.2f;
            break;
        case CHARA_TOAD:
            charaScale = 1.0f;
            break;
        case CHARA_DK:
            charaScale = 1.2f;
            break;
        case CHARA_YOSHI:
            charaScale = 1.0f;
            break;
        case CHARA_PACMAN:
            charaScale = 1.0f;
            break;
        case CHARA_MSPACMAN:
            charaScale = 1.0f;
            break;
        case CHARA_BLINKY:
            charaScale = 1.0f;
            break;
        case CHARA_WALUIGI:
            charaScale = 1.0f;
            break;
        case CHARA_MAMETCH:
            charaScale = 1.0f;
            break;
        default:
            charaScale = 1.0f;
            break;
        }
        scale = 10.0f * charaScale;
        Vec3_ScaleXZ(&fromKart, &fromKart, (1.0f / dist) * scale);
        Vec3_Add_DestFirst(&out, &kartCenter, &fromKart);
        Mtx44_GetTranslation_RowMajor(&kartCenter, KartDriver_GetJointByIdx(target, KARTJOINT_TERESA));
        Vec3_Subtract_DestFirst(&fromKart, &g_drawEffectCamera.eye, &kartCenter);
        dist = Vec3_Magnitude(&fromKart);
        Vec3_Scale(scale * (1.0f / dist), &fromKart, &fromKart);
        Vec3_Add_DestFirst(&out, &kartCenter, &fromKart);
    }
    if (Kart_InFirstPersonView(target)) {
        return;
    }
    if (kind != 0) {
        return;
    }
    fx = 0;
    switch (g_itemClassTable[self->kind].effect) {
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

/* ==== per-character getters (0x800dc784..0x800dca70, last one first) ==== */
/* The character as an index into per-character tables (an unknown id gives 0). */
int KartDriver::GetCharaIndex() const
{
    switch (this->chara) {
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
static float Item_HeldScaleForChara(int chara)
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

float KartDriver::GetHeldItemScale() const
{
    return Item_HeldScaleForChara(this->chara);
}

/* How far above the hand joint a held item sits, by character (0.2 to 0.5). */
static float Item_HeldHeightForChara(int chara)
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

float KartDriver::GetVfxBindHeightOffset() const
{
    return Item_HeldHeightForChara(this->chara);
}

/* The scale of the effects drawn on a kart (DrawEffectKartFx), by
 * character: 0.9 for the small ones up to 1.15 for Bowser and DK. */
float KartDriver::GetFxSizeFactor() const
{
    switch (this->chara) {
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

/* The boost flame's size by character: 1.2 for Bowser and DK, 1.1 for Wario. */
float KartDriver::GetBoostFxSizeFactor() const
{
    switch (this->chara) {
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

/* ==== KartDriver_TransformWorldToLocalY0 (0x800dc6d0) ==== */
void KartDriver_TransformWorldToLocalY0(Vec *out, Vec world, struct KartDriver *kart)
{
    float m[4][4];
    float inv[4][4];
    Vec v;
    Vec3_Copy(&v, &world);
    Mtx_TransposeToMtx44(m, kart->GetKartRootMtx());
    Mtx44_Inverse_GaussJordan(inv, m);
    Mtx44_TransformVec3(&v, inv, v);
    v.x = 0.0f;
    Mtx44_TransformVec3(out, m, v);
}

/* ==== KartDriver_GetJoint13_WorldPos (0x800dc690) ==== */
void KartDriver_GetJoint13_WorldPos(Vec *out, KartDriver *driver)
{
    Mtx44_GetTranslation_RowMajor(out, KartDriver_GetJointByIdx(driver, KARTJOINT_TERESA));
}

/* ==== Kart_IsFirstPersonViewer (0x800dc638) ==== */
/* Kart_InFirstPersonView written out (a call to it builds other code). */
unsigned char Kart_IsFirstPersonViewer(KartDriver *object)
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
        return g_firstPersonView != 0;
    }
    return 0;
}

/* ==== FindNearestDriverWithinConeAndRadius (0x800dc4c8) ==== */
struct KartDriver *FindNearestDriverWithinConeAndRadius(Vec pos, KartDriver *exclude, int byDistance,
float yaw, float cone, float radius)
{
    struct KartDriver *best = 0;
    float bestAngle;
    float bestDist;
    Vec p;
    int i;
    for (i = 0; i < 0x80; i++) {
        RaceContextSlot *slot = GetRaceContextPtr()->GetIfAlive(i);
        if (slot != 0 && ((unsigned int)slot->type <= RACESLOT_KART_LAST || slot->type == RACESLOT_CPU_KART)) {
            struct KartDriver *driver = slot->ownerKart;
            float angle;
            float dist;
            if (exclude != 0 && exclude == driver) {
                continue;
            }
            Mtx44_GetTranslation_RowMajor(&p, driver->GetKartRootMtx());
            angle = FAbs_FloatAsDouble(Angle_Wrap(Vec3_HorizontalYawTo(&pos, &p) - yaw));
            dist = Vec3_HorizontalDistance(&pos, &p);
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
    ItemObject *e = ItemObject_AllocFromPool(ItemObject_NullTick);
    if (e != 0) {
        e->sprite.Init(ITEMMODEL_ITEM_SET_PA);
        e->sprite.flags = 4;
        e->sprite.SetMatrixSourceEnabled(1);
        if (e->variant == 0) {
            e->sprite.SetAnim(1, 0.0f);
        } else {
            e->sprite.SetAnim(0, 0.0f);
        }
        e->sprite.SetSpeed(1.3000001f);
        e->sprite.animated = 0;
        e->common.u14.f = 0.0f;
        e->state = ITEM_STATE_ACTIVE;
    }
    return e;
}

/* The item-set hand model (ItemObject_AllocItemSetEffect) at the kart's
 * hand joint (KARTJOINT_HAND), raised and scaled for the character, with its animation held in
 * step with the kart's (frame 10 waits until the kart's animation comes
 * round); dst gets its "gabyou_motion_EX_center_joint" matrix, where the
 * held item sits. Without an item, dst is the raised, scaled joint
 * transform itself. */
void Item_BuildOrUpdateAttachTransform(float dst[4][4], ItemObject *item, KartDriver *kart)
{
    float m[4][4];
    float root[4][4];
    float mtx[4][4];
    float sm[4][4];
    float scale;
    float frame;
    float a;
    float b;
    float t;
    float x;
    Vec pos = { 0.0f, 0.0f, 0.0f };
    if (kart != 0) {
        Mtx44_GetTranslation_RowMajor(&pos, KartDriver_GetJointByIdx(kart, KARTJOINT_HAND));
        pos.y += Item_HeldHeightForChara(kart->chara);
    }
    Vec rot = { 0.0f, 0.0f, 0.0f };
    if (kart != 0) {
        rot.y = Mtx44_GetYawOfPosZ_Padded(kart->GetKartRootMtx());
    }
    scale = 1.0f;
    if (kart != 0) {
        scale = Item_HeldScaleForChara(kart->chara);
    }
    if (item == 0) {
        Matrix4_Identity(m);
        Mtx44_Scale_Uniform(scale, m, m);
        Matrix4_PreMultiplyRotY(rot.y, m, m);
        Mtx44_Translate(m, m, pos);
        Matrix4_Copy(dst, m);
        return;
    }
    item->scale = scale;
    pos.y += -1.5f * item->scale;
    Vec3_Copy(&item->position, &pos);
    Vec3_Copy(&item->rotation, &rot);
    Mtx_TransposeToMtx44(root, kart->GetKartRootMtx());
    Vec rootPos;
    Mtx44_GetTranslation_ColMajor(&rootPos, root);
    Vec handPos;
    Mtx44_GetTranslation_RowMajor(&handPos, KartDriver_GetJointByIdx(kart, KARTJOINT_HAND));
    Matrix4_Copy(mtx, root);
    Matrix4_PreMultiplyTranslation(-rootPos.x, -rootPos.y, -rootPos.z, mtx, mtx);
    Mtx44_Translate(mtx, mtx, handPos);
    Matrix4_Identity(sm);
    Mtx44_Scale_Uniform(item->scale, sm, sm);
    Matrix4_PreMultiplyTranslation(0.0f, Item_HeldHeightForChara(kart->chara), 0.0f, sm, sm);
    Matrix4_Multiply(mtx, sm, mtx);
    Mtx_TransposeFromMtx44(item->sprite.matrix, mtx);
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
                item->sprite.SetAnim(item->sprite.anim, a);
                item->sprite.SetSpeed(0.0f);
            } else {
                item->sprite.SetAnim(item->sprite.anim, 10.0f);
                item->sprite.SetSpeed(0.0f);
            }
        } else {
            item->sprite.SetSpeed(1.3000001f);
        }
        item->common.u14.f = frame;
    }
    item->sprite.animated = 1;
    item->sprite.TickAnim();
    item->sprite.animated = 0;
    JointByName_GetMatrix4x4Transposed(dst, &item->sprite, "gabyou_motion_EX_center_joint");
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
    Vec probe;
    float groundY;
    float probeY;
    Vec3_Set(vel, 0.0f, 0.0f, speed);
    Vec2_RotateY(vel, vel, yaw);
    if (ItemObject_GetGroundTypeAt(pos, &groundY, 0)) {
        Vec3_Set(&probe, 0.0f, 0.0f, 20.0f);
        Vec2_RotateY(&probe, &probe, yaw);
        Vec3_Add_DestFirst(&probe, &pos, &probe);
        if (ItemObject_GetGroundTypeAt(probe, &probeY, 0)) {
            groundY = pos.y - groundY;
            probe.y = probeY + groundY;
            Vec3_Subtract_DestFirst(vel, &probe, &pos);
            Vec3_Scale(speed * (1.0f / Vec3_Magnitude(vel)), vel, vel);
        }
    }
    BendInYawFrame(vel, pitch, &groundY);
}

float Item_ProbeForwardGroundPitch(Vec origin, float yaw,
float distance, float heightAdjustment)
{
    Vec probe;
    float pitch = 0.0f;
    Vec3_Set(&probe, pitch, pitch, distance);
    Vec2_RotateY(&probe, &probe, yaw);
    Vec3_Add_DestFirst(&probe, &probe, &origin);
    if (ItemObject_GetGroundTypeAt(probe, &probe.y, 0) != 0) {
        probe.y += heightAdjustment;
        Vec3_Subtract_DestFirst(&probe, &probe, &origin);
        pitch = Vec3_ToPitch(&probe);
    } else {
        Vec3_Set(&probe, 0.0f, 0.0f, -distance);
        Vec2_RotateY(&probe, &probe, yaw);
        Vec3_Add_DestFirst(&probe, &probe, &origin);
        if (ItemObject_GetGroundTypeAt(probe, &probe.y, 0) != 0) {
            probe.y += heightAdjustment;
            Vec3_Subtract_DestFirst(&probe, &origin, &probe);
            pitch = Vec3_ToPitch(&probe);
        }
    }
    return pitch;
}

/* ==== ground pitch probes (0x800dba00) ==== */
float Item_ProbeLateralGroundPitch(Vec origin, float yaw,
float distance, float heightAdjustment)
{
    Vec probe;
    float pitch = 0.0f;
    Vec3_Set(&probe, -distance, pitch, pitch);
    Vec2_RotateY(&probe, &probe, yaw);
    Vec3_Add_DestFirst(&probe, &probe, &origin);
    if (ItemObject_GetGroundTypeAt(probe, &probe.y, 0) != 0) {
        probe.y += heightAdjustment;
        Vec3_Subtract_DestFirst(&probe, &probe, &origin);
        pitch = Vec3_ToPitch(&probe);
    } else {
        Vec3_Set(&probe, distance, 0.0f, 0.0f);
        Vec2_RotateY(&probe, &probe, yaw);
        Vec3_Add_DestFirst(&probe, &probe, &origin);
        if (ItemObject_GetGroundTypeAt(probe, &probe.y, 0) != 0) {
            probe.y += heightAdjustment;
            Vec3_Subtract_DestFirst(&probe, &origin, &probe);
            pitch = Vec3_ToPitch(&probe);
        }
    }
    return pitch;
}

/* ==== Item_AdvanceTrackedHomingState (0x800db864) ==== */
inline float ItemObject::GetGain() { return common.gain; }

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
    targetY = 50.0f * item->scale;
    lowProduct = item->GetGain() * (10.0f * item->scale);
    lowSpeed = lowProduct;
    highSpeed = item->GetGain() * (40.0f * item->scale);
    if (FAbs_FloatAsDouble(targetY - velocity->y) < step) {
        velocity->y = targetY;
    } else if (velocity->y < targetY) {
        velocity->y += step;
    } else {
        velocity->y -= step;
    }
    desiredSpeed = velocity->y * ((highSpeed - lowSpeed) / targetY) + lowSpeed;
    currentSpeed = Vec3_HorizontalMagnitude(velocity);
    Vec3_ScaleXZ(velocity, velocity, 1.0f / currentSpeed);
    if (FAbs_FloatAsDouble(desiredSpeed - currentSpeed) < 0.5f * step) {
        nextSpeed = desiredSpeed;
    } else if (currentSpeed < desiredSpeed) {
        nextSpeed = currentSpeed + 0.5f * step;
    } else {
        nextSpeed = currentSpeed - 0.5f * step;
    }
    Vec3_ScaleXZ(velocity, velocity, nextSpeed);
    Vec2_RotateY(velocity, velocity, 0.017453289f * (18.0f * step));
    if (item->state == ITEM_STATE_REACT) return 1;
    return 0;
}

/* ==== Item_ComputeYawRelativeApproach (0x800db784) ==== */
void Item_ComputeYawRelativeApproach(Vec *out, struct KartDriver *kart,
Vec position, Vec direction)
{
    Vec approach;
    Vec kartPosition;
    Vec relativePosition;
    float yaw;
    Vec3_Copy(&approach, &direction);
    Vec3_Magnitude(&approach);
    yaw = Vec3_ToYaw(&approach);
    Mtx44_GetTranslation_RowMajor(&kartPosition, kart->GetKartRootMtx());
    Vec3_Subtract_DestFirst(&relativePosition, &position, &direction);
    Vec2_RotateY(&approach, &approach, Angle_Wrap(
        -yaw + Vec3_HorizontalYawTo(&kartPosition, &relativePosition)));
    Vec3_Scale(0.5f, &approach, &approach);
    Vec3_Copy(out, &approach);
}

int KartDriver::CancelItem() {
    if (this != 0) {
        return this->hitReaction->CancelItem();
    }
    return -1;
}

void KartDriver::GrantItemIfBounded(int id, unsigned char force) {
    if (this != 0 && id != -1) {
        if ((unsigned char)ItemAliasTable_LookupSlotIndex((unsigned char)ItemAlias_DestToSource(id, 0)) < 0x44) {
            this->hitReaction->GrantItem(id, force);
        }
    }
}

/* ==== ground explosion (0x800db3c0) ==== */
/* Set the item off along `yaw`, following the slope of the ground ahead. */
inline void ItemObject::SetVelocityAlongGround(const Vec *origin, float yaw) {
    Vec probe;
    float firstHeight, secondHeight;

    Vec3_Set(&velocity, 0.0f, 0.0f, 10.0f);
    Vec2_RotateY(&velocity, &velocity, yaw);
    if (ItemObject_GetGroundTypeAt(*origin, &firstHeight, 0) != 0) {
        Vec3_Set(&probe, 0.0f, 0.0f, 20.0f);
        Vec2_RotateY(&probe, &probe, yaw);
        Vec3_Add_DestFirst(&probe, origin, &probe);
        if (ItemObject_GetGroundTypeAt(probe, &secondHeight, 0) != 0) {
            firstHeight = origin->y - firstHeight;
            probe.y = secondHeight + firstHeight;
            Vec3_Subtract_DestFirst(&velocity, &probe, origin);
            Vec3_Scale(10.0f * (1.0f / Vec3_Magnitude(&velocity)), &velocity, &velocity);
        }
    }
    firstHeight = Vec3_ToYaw(&velocity);
    Vec2_RotateY(&velocity, &velocity, -firstHeight);
    Vec2_RotateX(&velocity, &velocity, -0.26179934f);
    Vec2_RotateY(&velocity, &velocity, firstHeight);
}

/* The blast of an item fired from the kart: turns the item along its
 * direction on the ground, throws six smoke pieces in random directions,
 * starts the bazooka blast effect where it is (relative to its driver's
 * kart) and plays sound 0x62 there. */
void Item_SpawnGroundExplosionAndFX(ItemObject* self)
{
    float inverseMatrix[4][4];
    float yaw;
    DrawEffect *effect;
    int i;
    if (self != 0) {
        self->rotation.y = Vec3_ToYaw(&self->common.dir);
        yaw = self->rotation.y;
        Vec origin = self->position;
        self->SetVelocityAlongGround(&origin, yaw);
        for (i = 0; i < 6; ++i) {
            effect = DrawEffect_SpawnDirect(Effect_SmokePiece_Update);
            if (effect != 0) {
                Vec3_Copy(&effect->pos, &self->position);
                Vec3_Set(&effect->vel, 0.0f, 0.0f, 1.0f);
                Vec2_RotateX(&effect->vel, &effect->vel,
                    0.017453289f * Rand_RangeFloat(-180.0f, 180.0f));
                Vec2_RotateY(&effect->vel, &effect->vel,
                    0.017453289f * Rand_RangeFloat(-180.0f, 180.0f));
                effect->work.flags[1] = 1;
                effect->work.driver = self->common.driver;
                Vec3_Set(&effect->work.offset, 1.0f, 1.0f, 1.0f);
            }
        }
        effect = DrawEffect_SpawnDirect(Effect_BazookaBlast_Update);
        if (effect != 0) {
            Mtx_TransposeToMtx44(inverseMatrix, self->common.driver->GetKartRootMtx());
            Mtx44_Inverse_GaussJordan(inverseMatrix, inverseMatrix);
            Mtx44_TransformVec3(&effect->work.offset, inverseMatrix, self->position);
            effect->work.driver = self->common.driver;
        }
        SoundMgr_PlaySE_Positional(0x62, self->position, 0);
    }
}

/* ==== ItemObject_KnockOffStuckOnTarget (0x800db2b0) ==== */
/* Another jigen bakudan or kin (ITEM_JIGEN_BAKUDAN_SMALL..ITEM_HANDLE_KIN,
 * ITEM_MEMAI_KIN) already stuck on `target`. */
inline ItemObject *ItemObject::FindStuckOnTarget(KartDriver *target) {
    int i;
    for (i = 0; i < 0x100; i++) {
        ItemObject *item = &g_itemObjectManager.slots[i];
        if (item->inUse && item->released == 0 && item != this) {
            unsigned char kind = item->kind;
            if ((unsigned char)(kind - ITEM_JIGEN_BAKUDAN_SMALL) <= ITEM_HANDLE_KIN - ITEM_JIGEN_BAKUDAN_SMALL || kind == ITEM_MEMAI_KIN) {
                ItemWorkCommon *homing = &item->common;
                if (item->state == ITEM_STATE_ACTIVE && homing->target == target &&
                    homing->u00.flag != 0) {
                    return item;
                }
            }
        }
    }
    return 0;
}

/* When `self` sticks to `target`, the one stuck there before it is sent
 * off (JigenBakudanItem). */
void ItemObject_KnockOffStuckOnTarget(ItemObject *self, KartDriver *target) {
    ItemObject *item = self->FindStuckOnTarget(target);
    if (item != 0) {
        item->common.launch = ITEM_LAUNCH_RELEASE;
    }
}

/* KartDriver::CheckItemCollision for a const kart (calling that instead
 * builds other code); the callers below do nothing on ITEMCOLL_DEFLECTED
 * and ITEMCOLL_NO_HIT. */
static int HitDriver_Classify(const KartDriver *kart)
{
    const ItemEffectBus *effects = kart->itemBus;
    if (effects->HasFlag(ITEMFX_UNHITTABLE)) {
        return ITEMCOLL_BLOCKED;
    }
    if (effects->HasFlag(ITEMFX_ITEM_HIT)) {
        return ITEMCOLL_BLOCKED;
    }
    if (effects->HasFlag(ITEMFX_SHIELD)) {
        return ITEMCOLL_BLOCKED;
    }
    if (effects->HasFlag(ITEMFX_HANSYA_SHIELD)) {
        return ITEMCOLL_DEFLECTED;
    }
    if (effects->HasFlag(ITEMFX_REIKONKA)) {
        return ITEMCOLL_NO_HIT;
    }
    return ITEMCOLL_HIT;
}

/* Hits every kart (but excluded) whose centre, 5 units above its root, is
 * within the item's radius + 5. */
void Item_PropagateHitToDriversInRadius(ItemObject *item, KartDriver *excluded)
{
    int i;
    KartDriver *driver;
    Matrix44 matrix;
    float radius;
    if (item == 0) {
        return;
    }
    radius = item->scale * g_itemDescriptorTable[item->sprite.modelIndex].radius;
    radius = 5.0f + radius;
    for (i = 0; i < RACE_CONTEXT_SLOTS; i++) {
        RaceContextSlot *slot = GetRaceContextPtr()->GetIfAlive(i);
        int classification;
        if (slot == 0) {
            continue;
        }
        if ((unsigned int)slot->type <= RACESLOT_KART_LAST || slot->type == RACESLOT_CPU_KART) {
            driver = slot->ownerKart;
            if (excluded != 0 && excluded == driver) {
                continue;
            }
            Mtx_TransposeToMtx44(matrix.m, driver->GetKartRootMtx());
            Vec position = { 0.0f, 5.0f, 0.0f };
            Mtx44_TransformVec3(&position, matrix.m, position);
            if (Vec3_DistanceSqrt(&item->position, &position) < radius) {
                classification = HitDriver_Classify(driver);
                switch (classification) {
                case ITEMCOLL_HIT:
                    ItemHit_Dispatch(item, 0, &position, driver);
                    break;
                case ITEMCOLL_BLOCKED:
                    if (driver->itemBus != 0) {
                        driver->itemBus->OrMask(ITEMFX_HIT_BLOCKED);
                    }
                    break;
                case ITEMCOLL_DEFLECTED:
                    break;
                default:
                    break;
                }
            }
        }
    }
}

/* Item_PropagateHitToDriversInRadius without the distance check. */
extern "C" void Item_PropagateHitToAllDrivers(ItemObject *item, KartDriver *excluded)
{
    int i;
    for (i = 0; i < RACE_CONTEXT_SLOTS; i++) {
        RaceContextSlot *slot = GetRaceContextPtr()->GetIfAlive(i);
        KartDriver *driver;
        int classification;
        if (slot == 0) {
            continue;
        }
        if ((unsigned int)slot->type <= RACESLOT_KART_LAST || slot->type == RACESLOT_CPU_KART) {
            driver = slot->ownerKart;
            if (excluded != 0 && excluded == driver) {
                continue;
            }
            classification = HitDriver_Classify(driver);
            switch (classification) {
            case ITEMCOLL_HIT:
                ItemHit_Dispatch(item, 0, &item->position, driver);
                break;
            case ITEMCOLL_BLOCKED:
                if (driver->itemBus != 0) {
                    driver->itemBus->OrMask(ITEMFX_HIT_BLOCKED);
                }
                break;
            case ITEMCOLL_DEFLECTED:
                break;
            default:
                break;
            }
        }
    }
}

void ItemObject_DecrementCategoryBudget(ItemObject *item) {
    if (item != 0) {
        item->common.driver->itemStats->DecrementForItem(item->kind);
    }
}

/* ==== FadeIn and the hand joint transform (0x800dabbc) ==== */
inline void ItemObject::FadeIn(float rate) {
    sprite.alpha += rate;
    if (1.0f < sprite.alpha) sprite.alpha = 1.0f;
}

/* Places a held item at its driver's hand (hand joint (KARTJOINT_HAND)): scaled by scale and
 * the character's hand scale, raised by height (scaled) plus the
 * character's hand height, turned by yaw. Mode 1 also fades it in. */
void Item_BuildLocalTransformFromHandJoint(float height, float yaw, float scale, ItemObject *item, int mode)
{
    float root[4][4];
    float local[4][4];
    float adjust[4][4];
    float factor;
    float offset;
    if (item) {
        switch (mode) {
        case 0: break;
        case 1:
            item->FadeIn(0.1f);
            break;
        }
        factor = Item_HeldScaleForChara(item->common.driver->chara);
        item->scale = scale * factor;
        Mtx_TransposeToMtx44(root, item->common.driver->GetKartRootMtx());
        Vec rootPos;
        Mtx44_GetTranslation_ColMajor(&rootPos, root);
        Vec handPos;
        Mtx44_GetTranslation_RowMajor(&handPos, KartDriver_GetJointByIdx(item->common.driver, KARTJOINT_HAND));
        Matrix4_Copy(local, root);
        Matrix4_PreMultiplyTranslation(-rootPos.x, -rootPos.y, -rootPos.z, local, local);
        Mtx44_Translate(local, local, handPos);
        Matrix4_Identity(adjust);
        offset = Item_HeldHeightForChara(item->common.driver->chara);
        Matrix4_PreMultiplyTranslation(0.0f, height * item->scale + offset, 0.0f, adjust, adjust);
        Matrix4_PreMultiplyRotY(yaw, adjust, adjust);
        Matrix4_Multiply(local, adjust, local);
        Matrix4_Identity(adjust);
        Mtx44_Scale_Uniform(item->scale, adjust, adjust);
        Matrix4_Multiply(local, adjust, local);
        Mtx_TransposeFromMtx44(item->sprite.matrix, local);
        Mtx44_GetTranslation_RowMajor(&item->position, item->sprite.matrix);
    }
}

/* ==== Item_HoldInHand (0x800da890) ==== */
/* Puts a held item in its driver's hand (hand joint (KARTJOINT_HAND)): offset and turned by
 * rotation, scaled by baseScale and the character's hand scale. Mode 1
 * fades it in, mode 2 grows it to full size over ten frames. */
void Item_HoldInHand(ItemObject *item,
Vec offset, Vec rotation,
int mode, float baseScale)
{
    Mtx44 root;
    Mtx44 work;
    Mtx44 local;
    Vec rootPosition;
    Vec jointPosition;
    float characterScale;
    float height;
    float renderScale;

    float scale;
    if (item == 0) return;
    characterScale = Item_HeldScaleForChara(item->common.driver->chara);
    scale = baseScale * characterScale;
    switch (mode) {
    case 0: item->scale = scale; break;
    case 1:
        item->FadeIn(0.1f);
        item->scale = scale;
        break;
    case 2:
        item->scale += scale / 10.0f;
        if (scale < item->scale) item->scale = scale;
        break;
    }
    Mtx_TransposeToMtx44(root, *(Mtx *)item->common.driver->GetKartRootMtx());
    Mtx44_GetTranslation_ColMajor(&rootPosition, root);
    Mtx44_GetTranslation_RowMajor(&jointPosition,
        *(Mtx *)KartDriver_GetJointByIdx(item->common.driver, KARTJOINT_HAND));
    Matrix4_Copy(work, root);
    Matrix4_PreMultiplyTranslation(-rootPosition.x, -rootPosition.y, -rootPosition.z, work, work);
    Mtx44_Translate(work, work, jointPosition);
    Matrix4_Identity(local);
    Matrix4_PreMultiplyRotX(rotation.x, local, local);
    Matrix4_PreMultiplyRotZ(rotation.z, local, local);
    Matrix4_PreMultiplyRotY(rotation.y, local, local);
    height = Item_HeldHeightForChara(item->common.driver->chara);
    renderScale = item->scale;
    Matrix4_PreMultiplyTranslation(offset.x * renderScale, offset.y * renderScale + height, offset.z * renderScale, local, local);
    Matrix4_Multiply(work, local, work);
    Matrix4_Identity(local);
    Mtx44_Scale_Uniform(item->scale, local, local);
    Matrix4_Multiply(work, local, work);
    Mtx_TransposeFromMtx44(item->sprite.matrix, work);
    Mtx44_GetTranslation_RowMajor(&item->position, item->sprite.matrix);
}

/* Item_HoldInHand through SpriteSlot::BuildJoint12EulerTransform; mode 1
 * fades the item in. */
void Item_HoldInHandEuler(ItemObject *item,
Vec offset, Vec euler, int mode, float scale)
{
    float characterScale;
    if (item == 0) {
        return;
    }
    switch (mode) {
    case 0:
        break;
    case 1:
        item->sprite.alpha += 0.1f;
        if (1.0f < item->sprite.alpha) {
            item->sprite.alpha = 1.0f;
        }
        break;
    }
    characterScale = Item_HeldScaleForChara(item->common.driver->chara);
    item->scale = scale * characterScale;
    item->sprite.BuildJoint12EulerTransform(item->common.driver, offset, euler, item->scale);
    Mtx44_GetTranslation_RowMajor(&item->position, item->sprite.matrix);
}

/* Holds an item on the item-set hand model (attachment, see
 * Item_BuildOrUpdateAttachTransform), raised by height and turned by yaw;
 * mode 1 fades it in. */
void Item_HoldOnItemSetHand(ItemObject *item, ItemObject *attachment,
int mode, float height, float yaw, float scale)
{
    Mtx44 attachmentTransform;
    Mtx44 localTransform;
    if (item == 0) {
        return;
    }
    switch (mode) {
    case 0:
        break;
    case 1:
        item->sprite.alpha += 0.1f;
        if (1.0f < item->sprite.alpha) {
            item->sprite.alpha = 1.0f;
        }
        break;
    }
    item->scale = scale;
    Item_BuildOrUpdateAttachTransform(attachmentTransform, attachment,
        item->common.driver);
    Matrix4_Identity(localTransform);
    Mtx44_Scale_Uniform(item->scale, localTransform, localTransform);
    Matrix4_PreMultiplyRotY(yaw, localTransform, localTransform);
    Matrix4_PreMultiplyTranslation(0.0f, height * item->scale, 0.0f, localTransform, localTransform);
    Matrix4_Multiply(attachmentTransform, localTransform, attachmentTransform);
    Mtx_TransposeFromMtx44(item->sprite.matrix, attachmentTransform);
    Mtx44_GetTranslation_RowMajor(&item->position, item->sprite.matrix);
}

/* ==== launch from the kart (0x800da1e4) ==== */
static void BendLaunchVelocity(Vec *velocity, Vec position,
float yaw, float length, float bend)
{
    Vec probe;
    float heightA, heightB;
    Vec3_Set(velocity, 0.0f, 0.0f, length);
    Vec2_RotateY(velocity, velocity, yaw);
    if (ItemObject_GetGroundTypeAt(position, &heightA, 0) != 0) {
        Vec3_Set(&probe, 0.0f, 0.0f, 20.0f);
        Vec2_RotateY(&probe, &probe, yaw);
        Vec3_Add_DestFirst(&probe, &position, &probe);
        if (ItemObject_GetGroundTypeAt(probe, &heightB, 0) != 0) {
            float reciprocal;
            heightA = position.y - heightA;
            probe.y = heightB + heightA;
            Vec3_Subtract_DestFirst(velocity, &probe, &position);
            reciprocal = 1.0f / Vec3_Magnitude(velocity);
            Vec3_Scale(length * reciprocal, velocity, velocity);
        }
    }
    heightA = Vec3_ToYaw(velocity);
    Vec2_RotateY(velocity, velocity, -heightA);
    Vec2_RotateX(velocity, velocity, bend);
    Vec2_RotateY(velocity, velocity, heightA);
}

inline void ItemObject::ClampLaunchPosition(struct KartDriver *kart, Vec position,
float matrix[4][4], float inverse[4][4]) {
    Vec localPosition;
    Vec3_Copy(&localPosition, &position);
    Mtx_TransposeToMtx44(matrix, kart->GetKartRootMtx());
    Mtx44_Inverse_GaussJordan(inverse, matrix);
    Mtx44_TransformVec3(&localPosition, inverse, localPosition);
    localPosition.x = 0.0f;
    Mtx44_TransformVec3(&this->position, matrix, localPosition);
}

/* Starts an item thrown from its driver's kart: turned along its
 * direction, its velocity bent to land distance ahead (plus how far the
 * hand, hand joint (KARTJOINT_HAND), is in front of origin), its position kept clear of the
 * kart. */
void Item_InitLaunchFromKart(float distance, float bend, ItemObject *self, const Vec *origin)
{
    float inverse[4][4];
    float matrix[4][4];
    Vec jointRelative;
    if (self != 0) {
        self->sprite.alpha = 1.0f;
        self->rotation.y = Vec3_ToYaw(&self->common.dir);
        if (origin != 0) {
            Mtx44_GetTranslation_RowMajor(&jointRelative,
                KartDriver_GetJointByIdx(self->common.driver, KARTJOINT_HAND));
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
            self->ClampLaunchPosition(kart, self->position, matrix, inverse);
        }
    }
}

/* ==== Item_AccelClampVelocity (0x800da118) ==== */
void Item_AccelClampVelocity(ItemObject *item, float maxSpeed,
float increment)
{
    float speed;
    float nextSpeed;
    float inverseSpeed;
    if (item == 0) {
        return;
    }
    speed = Vec3_Magnitude(&item->velocity);
    nextSpeed = speed + increment;
    if (maxSpeed < nextSpeed) {
        nextSpeed = maxSpeed;
    }
    if (0.0f < nextSpeed) {
        if (0.0f < speed) {
            inverseSpeed = 1.0f / speed;
            Vec3_Scale(inverseSpeed * nextSpeed, &item->velocity, &item->velocity);
        } else {
            Vec3_Set(&item->velocity, 0.0f, 0.0f,
                nextSpeed);
            Vec2_RotateY(&item->velocity, &item->velocity, item->rotation.y);
        }
    } else {
        Vec3_Set(&item->velocity, 0.0f, 0.0f,
            0.0f);
    }
}

/* ==== homing (0x800d9d74), with the inline functions at the top of the file ==== */
void Item_HomingScanAndSteer(ItemObject *item, float *yaw, int scanEnabled)
{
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
    Vec origin = item->position;
    adjustment = item->HomingSteerAngle(&origin, currentYaw, scanEnabled);
    if (adjustment) {
        Vec2_RotateY(&item->velocity, &item->velocity, adjustment);
        if (yaw != 0) {
            *yaw = Vec3_ToYaw(&item->velocity);
        }
    }
}

/* ==== Item_EaseScale (0x800d9d50) ==== */
void Item_EaseScale(ItemObject *item, float scalar)
{
    if (item != 0) {
        item->scale = 0.9f * item->scale + 0.1f * scalar;
    }
}

int Item_CheckWallCollision(ItemObject *item, Vec *outNormal,
Vec *outHitPosition)
{
    Vec nextPosition;
    Vec normal;
    Vec hitPosition;
    if (item == 0) {
        return 0;
    }
    Vec3_Add_DestFirst(&nextPosition, &item->position, &item->velocity);
    if (ItemObject_RaycastWall(item->position, nextPosition, &hitPosition, &normal) != 0) {
        if (item->common.wallResponse != 0) {
            Vec3_OrthoProjectThenScaleByLen(&item->velocity, item->velocity,
                normal);
            return 0;
        }
        if (outNormal != 0) {
            Vec3_Copy(outNormal, &normal);
        }
        if (outHitPosition != 0) {
            Vec3_Copy(outHitPosition, &hitPosition);
        }
        if (item->kind != ITEM_BLACK_KOURA && item->kind != ITEM_TRIPLE_KURO_KOURA && item->kind != ITEM_JIGEN_BAKUDAN_BIG) {
            RaceVoice_OnItemHitWall(item->common.driver);
        }
        return 1;
    }
    return 0;
}

/* An item hitting a wall: plays its sound and the hit flash, puts its
 * velocity in the wall's plane at the same length
 * (Vec3_OrthoProjectThenScaleByLen), scales the horizontal part by
 * horizontalScale, sets the vertical one to verticalVelocity, and turns it
 * back by what its heading is more than 60 degrees off the normal's
 * reverse yaw. */
void Item_BounceOffWall(float horizontalScale, float verticalVelocity, ItemObject *item, Vec normal, unsigned int sound, signed char effect)
{
    float wallYaw;
    float yawDifference;
    if (item == 0) {
        return;
    }
    SoundMgr_PlaySE_Positional(sound, item->position, 0);
    DrawEffect_WallHitFlash_Spawn(item->position, item->velocity, effect,
        normal);
    Vec3_OrthoProjectThenScaleByLen(&item->velocity, item->velocity,
        normal);
    item->velocity.y = verticalVelocity;
    item->velocity.x *= horizontalScale;
    item->velocity.z *= horizontalScale;
    wallYaw = Angle_Wrap(3.141592f + Vec3_ToYaw(&normal));
    yawDifference = Angle_Wrap(Vec3_ToYaw(&item->velocity) - wallYaw);
    if (1.0471973f < FAbs_FloatAsDouble(yawDifference)) {
        if (0.0f < yawDifference) {
            yawDifference = Angle_Wrap(yawDifference - 1.0471973f);
        } else {
            yawDifference = Angle_Wrap(1.0471973f + yawDifference);
        }
        Vec2_RotateY(&item->velocity, &item->velocity, -yawDifference);
    }
}

/* Bends the item's velocity to follow the ground: aims it, at the same
 * speed, at the point *height above the ground under its next position,
 * with *height easing towards targetHeight by heightStep a frame. 0 (the
 * velocity unchanged) in a warp zone or with no ground ahead. */
int Item_AdvanceProjectileSimple(float targetHeight, float heightStep, ItemObject *item, float *height)
{
    Vec nextPosition;
    float groundY;
    struct WarpDashMgr *manager;
    float speed;
    float inverseLength;
    if (item == 0) {
        return 0;
    }
    manager = WarpDashMgr_GetInstance(0);
    if (manager->FindWarpZone(item->position.x, item->position.y,
        item->position.z) != -1) {
        return 0;
    }
    if (manager->FindDashZone(item->position.x, item->position.y,
        item->position.z) != -1) {
        return 0;
    }
    Vec3_Add_DestFirst(&nextPosition, &item->position, &item->velocity);
    if (ItemObject_GetGroundTypeAt(nextPosition, &groundY, 0) != 0) {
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
        speed = Vec3_Magnitude(&item->velocity);
        inverseLength = 1.0f / Vec3_Magnitude(&nextPosition);
        Vec3_Scale(inverseLength * speed, &item->velocity, &nextPosition);
        return 1;
    }
    return 0;
}

/* Stops a falling item clearance (times its scale) above the ground: when
 * this frame's fall would take it lower it is put there and *landed is 1.
 * 1 over ground (with its height in *outGroundY), 0 in a warp zone or with
 * no ground under it. */
int Item_AdvanceFallingDrop(ItemObject *item, float clearance, int *landed, float *outGroundY)
{
    float groundY;
    struct WarpDashMgr *manager;
    float minimumY;
    if (item != 0) {
        manager = WarpDashMgr_GetInstance(0);
        if (manager->FindWarpZone(item->position.x, item->position.y,
            item->position.z) != -1) {
            return 0;
        }
        if (manager->FindDashZone(item->position.x, item->position.y,
            item->position.z) != -1) {
            return 0;
        }
        if (ItemObject_GetGroundTypeAt(item->position, &groundY, 0) != 0) {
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

/* ==== motion: gravity, falling drop, wall bounce (0x800d957c) ==== */
extern "C" int Item_AdvanceProjectileGravity(ItemObject *item, float *height,
float targetHeight, float heightStep,
float gravity)
{
    Vec nextPosition;
    float groundY;
    struct WarpDashMgr *manager;
    float pitch;
    float speed;
    float inverseLength;
    if (item != 0) {
        manager = WarpDashMgr_GetInstance(0);
        if (manager->FindWarpZone(item->position.x, item->position.y,
            item->position.z) != -1) {
            return 0;
        }
        if (manager->FindDashZone(item->position.x, item->position.y,
            item->position.z) != -1) {
            return 0;
        }
        Vec3_Add_DestFirst(&nextPosition, &item->position, &item->velocity);
        if (ItemObject_GetGroundTypeAt(nextPosition, &groundY, 0) != 0) {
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
                if (0.0f < item->velocity.y) {
                    item->velocity.y *= 0.8f;
                }
            } else {
                speed = Vec3_Magnitude(&item->velocity);
                inverseLength = 1.0f / Vec3_Magnitude(&nextPosition);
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

/* ==== Item_OrbitAnchorKart (0x800d9340) ==== */
/* Rides along with the item that hit this one (hitBy) at *off, which
 * Item_AdvanceTrackedHomingState swings round it, spinning by spinX and
 * spinY; once that is done or keep is 0 it fades out, and 1 means it has. */
int Item_OrbitAnchorKart(ItemObject *self, Vec *off, unsigned int keep, float spinX, float spinY)
{
    int lost;
    if (self == 0) {
#ifdef __MWERKS__
        return; /* returns self, which is null */
#else
        return 0;
#endif
    }
    lost = Item_AdvanceTrackedHomingState(self->hitBy, off, 1.0f);
    if (lost || keep == 0) {
        if (Item_FadeStep(self, 0.05f)) {
            self->sprite.alpha = 0.0f;
            return 1;
        }
    }
    Vec3_Add_DestFirst(&self->position, &self->hitBy->position, off);
    self->rotation.x = Angle_Wrap(self->rotation.x + spinX);
    self->rotation.y = Angle_Wrap(self->rotation.y + spinY);
    return 0;
}

/* Pulls the item into teresa joint (KARTJOINT_TERESA) of the kart common.target, *progress
 * rising by 0.02 a frame: it moves that part of the way, shrinks from
 * tetherScale and spins by spinX / spinY. At the end the kart is given the
 * item (its hit alias) and the result is 1, as it is with no item. */
int Item_AdvanceTetherToJoint13(float tetherScale, float spinX, float spinY, ItemObject *item, float *progress)
{
    Vec jointPosition;
    if (item == 0) {
        return 1;
    }
    if (1.0f == *progress) {
        return 1;
    }
    *progress += 0.02f;
    if (1.0f < *progress) {
        *progress = 1.0f;
        item->scale = 0.0f;
        item->common.target->GrantItemIfBounded(ItemAlias_HitRemapLookup(item->kind), 0);
        return 1;
    }
    Mtx44_GetTranslation_RowMajor(
        &jointPosition, KartDriver_GetJointByIdx(item->common.target, KARTJOINT_TERESA));
    Vec3_Subtract_DestFirst(&item->velocity, &jointPosition, &item->position);
    Vec3_Scale(*progress, &item->velocity, &item->velocity);
    item->scale = tetherScale * (1.0f - *progress);
    item->rotation.x = Angle_Wrap(item->rotation.x + spinX);
    item->rotation.y = Angle_Wrap(item->rotation.y + spinY);
    return 0;
}

/* ==== hit rebound (0x800d8ff0) ==== */
void Item_PrepareHitRebound(ItemObject *item, Vec *rebound, Vec *oldPosition, unsigned int *state)
{
    Vec kartPosition;
    int allowed;
    int firstPerson;
    if (item == 0) {
        return;
    }
    Mtx44_GetTranslation_RowMajor(
        &kartPosition, item->common.target->GetKartRootMtx());
    Vec3_Subtract_DestFirst(&item->position, &item->position, &item->velocity);
    Vec3_Subtract_DestFirst(&item->position, &item->position, &item->velocity);
    Vec3_Copy(oldPosition, &item->velocity);
    Vec3_Set(&item->velocity, 0.0f, 0.0f,
        0.0f);
    Vec3_Subtract_DestFirst(rebound, &item->position, &kartPosition);
    Vec3_Scale(13.0f * (1.0f / Vec3_Magnitude(rebound)), rebound, rebound);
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
        firstPerson = 0;
    } else {
        if (item->common.target == 0) {
            firstPerson = 0;
        } else if (item->common.target->effectsEnabled != 0) {
            firstPerson = 1;
        } else {
            firstPerson = 0;
        }
        if (firstPerson != 0) {
            if (g_firstPersonView != 0) {
                firstPerson = 1;
            } else {
                firstPerson = 0;
            }
        } else {
            firstPerson = 0;
        }
    }
    if ((unsigned char)firstPerson != 0) {
        *state = 0;
    }
}

/* ==== Vec3_AddNormalizedXZ (0x800d8f6c) ==== */
void Vec3_AddNormalizedXZ(void *owner, Vec *pos, Vec dir)
{
    Vec step;
    float mag;
    if (owner == 0) {
        return;
    }
    mag = Vec3_Magnitude(&dir);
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
void Item_ComputeBiasedTargetPos(Vec *out, Vec target, KartDriver *driver)
{
    Vec kartPos;
    Vec toTarget;
    float mag;
    float charaScale;
    Mtx44_GetTranslation_RowMajor(&kartPos, driver->GetKartRootMtx());
    Vec3_Subtract_DestFirst(&toTarget, &target, &kartPos);
    mag = Vec3_HorizontalMagnitude(&toTarget);
    switch (driver->chara) {
    case CHARA_MARIO: charaScale = 1.0f; break;
    case CHARA_LUIGI: charaScale = 1.0f; break;
    case CHARA_WARIO: charaScale = 1.1f; break;
    case CHARA_PEACH: charaScale = 1.0f; break;
    case CHARA_BOWSER: charaScale = 1.2f; break;
    case CHARA_TOAD: charaScale = 1.0f; break;
    case CHARA_DK: charaScale = 1.2f; break;
    case CHARA_YOSHI: charaScale = 1.0f; break;
    case CHARA_PACMAN: charaScale = 1.0f; break;
    case CHARA_MSPACMAN: charaScale = 1.0f; break;
    case CHARA_BLINKY: charaScale = 1.0f; break;
    case CHARA_WALUIGI: charaScale = 1.0f; break;
    case CHARA_MAMETCH: charaScale = 1.0f; break;
    default: charaScale = 1.0f; break;
    }
    charaScale = 15.0f * charaScale;
    if (mag) {
        mag = 1.0f / mag;
        Vec3_ScaleXZ(&toTarget, &toTarget, mag * charaScale);
    } else {
        Vec3_Set(&toTarget, 0.0f, toTarget.y, charaScale);
    }
    Vec3_Add_DestFirst(out, &kartPos, &toTarget);
}

/* Empties the registry of items lying on the course. */
void ItemHitRegistry_Reset(void) {
    int i;

    for (i = 0; i < ITEM_HIT_SLOTS; i++) {
        g_itemHitRegistry[i].item = 0;
        g_itemHitRegistry[i].flag = 0;
        g_itemHitRegistry[i].kind = -1;
    }
    g_itemHitTotal = 0;
    g_registeredGabyouCount = 0;
    g_registeredRallyXHitCount = 0;
    g_registeredKannsyakuDamaCount = 0;
}

/* Marks entries whose item is gone (and drops them), and marks the oldest
 * ones while more than 3 are counted, so that their items go (RemoveEntry
 * then answers 1). Three tacks or Rally-X shots, or five firecrackers,
 * count as one. */
void ItemHitRegistry_PruneStale(void) {
    int i;

    for (i = 0; i < ITEM_HIT_SLOTS; i++) {
        ItemObject *it = g_itemHitRegistry[i].item;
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
                g_registeredGabyouCount--;
                if (g_registeredGabyouCount % 3 == 0) {
                    g_itemHitTotal--;
                }
            } else if (it->kind == ITEM_RARRY_X_HIT) {
                g_registeredRallyXHitCount--;
                if (g_registeredRallyXHitCount % 3 == 0) {
                    g_itemHitTotal--;
                }
            } else if (it->kind == ITEM_KANNSYAKU_DAMA) {
                g_registeredKannsyakuDamaCount--;
                if (g_registeredKannsyakuDamaCount % 5 == 0) {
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

/* The item kinds that are counted on the course (the registry below looks
 * a kind up here), 0x8032DE00. What params mean is not known. */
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
extern "C" int ItemHitRegistry_AddEntry(ItemObject *item) {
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

    for (i = 0; i < ITEM_HIT_SLOTS; i++) {
        if (g_itemHitRegistry[i].item == item) {
            return 1;
        }
        if (g_itemHitRegistry[i].item == 0) {
            g_itemHitRegistry[i].item = item;
            g_itemHitRegistry[i].flag = 0;
            g_itemHitRegistry[i].kind = item->kind;
            if (item->kind == ITEM_GABYOU || item->kind == ITEM_TRIPLE_GABYOU) {
                g_registeredGabyouCount++;
                if (g_registeredGabyouCount % 3 == 0) {
                    g_itemHitTotal++;
                }
            } else if (item->kind == ITEM_RARRY_X_HIT) {
                g_registeredRallyXHitCount++;
                if (g_registeredRallyXHitCount % 3 == 0) {
                    g_itemHitTotal++;
                }
            } else if (item->kind == ITEM_KANNSYAKU_DAMA) {
                g_registeredKannsyakuDamaCount++;
                if (g_registeredKannsyakuDamaCount % 5 == 0) {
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

/* 1 when the item has to go: it was marked (its entry is then removed) or
 * is not entered at all; 0 while it may stay. Gives the count in
 * outTotal. */
extern "C" unsigned char ItemHitRegistry_RemoveEntry(ItemObject *item, int unused, int *outTotal) {
    int i;
    int j;

    if (outTotal != 0) {
        *outTotal = g_itemHitTotal;
    }

    for (i = 0; i < ITEM_HIT_SLOTS; i++) {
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

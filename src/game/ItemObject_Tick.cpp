/* The ticks of the items held on or around the kart: hammers, the thunder
 * stick, the fake alarm, the monster shield, the fairy and others. */
#include "game/DegToRad.h"
#include "game/ItemPlaceInline.h"
#include "game/SoundIds.h"
#include "game/voice/RaceVoice.h"
#include "game/types/SpriteSlot.h"
#include "game/ItemSpriteAnim.h"
#include "game/ItemSpriteInline.h"
#include "game/JointByName.h"
#include "game/types/HSD_JObj.h"
#include "game/ItemObjectManager.h"
#include "game/MathLib.h"
#include "game/GameIds.h"
#include "game/types/ItemObject.h"
#include "game/ItemTimer.h"
#include "game/types/HornWork.h"
#include "game/types/Vec.h"
#include "game/types/HandheldItemWork.h"
#include "game/types/ScaleCurve.h"
#include "game/ItemEffectBusPrivate.h"
#include "game/DrawEffectAccess.h"
#include "game/types/HandheldPose.h"
#include "game/types/HeldPropWork.h"
#include "game/types/EffectAnchor.h"
#include "game/types/ShellHoldWork.h"
#include "game/types/HammerPose.h"
#include "game/ItemTracker.h"
/* The shared speed curve table opens the unit's .rodata; the file is built
 * with read-only strings (-rostr). The scale pulse of the giant mushroom and
 * the three rest vectors follow in .rodata in this order, ahead of the joint
 * names. */
#include "game/speed_curves.h"
#include "game/ItemStateInline.h"
#include "game/ItemDispose.h"
#include "game/SoundMgr_SE.h"
#include "game/Item.h"
#include "game/types/mem_fns.h"
#include "game/ItemTicks.h"
#include "game/DrawEffectFollowFx.h"
#include "game/DrawEffectHitFx.h"
#include "game/ItemFinish.h"
#include "game/types/math_fns.h"
#include "game/DrawEffectPool.h"
#include "game/ItemAlias.h"
#include "game/types/DrawEffect.h"
#include "game/DrawEffectItemFx.h"
#include "game/FloatStep.h"
#include "game/types/ItemLaunch.h"
#include "game/ItemHitVoice.h"
#include "game/AngleTurnInline.h"
#include "game/Lerp.h"
#include "game/DrawEffectFreeInline.h"
#include "game/KeepWithin.h"

struct PulseKey {
    float t[9];
    float v[9];
};

/* The animations of the fairy's model. */
enum FairyAnim {
    FAIRYANIM_HELD = 0,
    FAIRYANIM_USED = 1
};

/* The animations of the false alarm's model. */
enum UsoAlarmAnim {
    USOALARMANIM_HELD = 0,
    USOALARMANIM_START = 1,
    USOALARMANIM_RING = 2
};

/* ItemObject::variant of the swung items (Item_Tick_Hammer): the row of
 * g_hammerPoses. */
enum HammerKind {
    HAMMERKIND_HAMMER_L = 0,
    HAMMERKIND_HAMMER_M = 1,
    HAMMERKIND_KINOKO_HAMMER = 2,
    HAMMERKIND_PIKOPIKO_HAMMER = 3,
    HAMMERKIND_PIKOPIKO_HAMMER_W = 4,
    HAMMERKIND_10T_HAMMER = 5,
    HAMMERKIND_MONSTER_HAMMER = 6,
    HAMMERKIND_HARISEN = 7,
    HAMMERKIND_FRYING_PAN = 8,
    HAMMERKIND_DENGEKI_STICK = 9,
    HAMMERKIND_BIYOYON_PUNCH = 10,
    HAMMERKIND_SPANNER = 11,
    HAMMERKIND_DODEKA_ENPITU = 12
};

/* ItemObject::variant of the food items: the row of g_handheldItemPoses. */
enum FoodKind {
    FOODKIND_CAKE = 0,
    FOODKIND_NINNIKU = 1,
    FOODKIND_POWER_ESA = 2,
    FOODKIND_MONSTER_ESA = 3,
    FOODKIND_STAR_BANANA = 4,
    FOODKIND_MELON = 5,
    FOODKIND_HONOO_NO_MOTO = 6,
    FOODKIND_OISII_BANANA = 7,
    FOODKIND_NIKU = 8,
    FOODKIND_PRINCESS_DRINK = 9
};

/* ItemObject::variant of the kart gear: the row of g_kartGearPoses. */
enum KartGearKind {
    GEARKIND_WARIO_CAR = 0,
    GEARKIND_SHELL_BODY = 1,
    GEARKIND_TAMAGO_BODY = 2,
    GEARKIND_REIKONKA = 3,
    GEARKIND_SHIELD = 4,
    GEARKIND_HANSYA_SHIELD = 5
};

/* ItemObject::variant of the power-ups: the row of g_powerupPoses. */
enum PowerupKind {
    POWERUPKIND_STAR = 0,
    POWERUPKIND_SPECIAL_COIN_L = 1,
    POWERUPKIND_SPECIAL_COIN_M = 2,
    POWERUPKIND_FAIRY = 3,
    POWERUPKIND_MONSTER_SHIELD = 4,
    POWERUPKIND_USO_ALARM = 5
};

/* The hammers' held poses, by variant. */
HammerPose g_hammerPoses[13][2] = {
    { { ITEMMODEL_IT_L_02_HUMMER_L, SE_HAMMER_KART_HIT, 1.2f, { -1.0f, 0.25f, 0.1f }, { 0.0f, 30.0f, -90.0f } },
      { ITEMMODEL_IT_L_02_HUMMER_L, SE_HAMMER_KART_HIT, 0.0f, { -1.0f, 0.25f, 0.1f }, { 0.0f, 0.0f, 0.0f } } },
    { { ITEMMODEL_IT_L_02_HUMMER_M, SE_HAMMER_KART_HIT, 1.2f, { -1.0f, 0.25f, 0.1f }, { 0.0f, 30.0f, -90.0f } },
      { ITEMMODEL_IT_L_02_HUMMER_M, SE_HAMMER_KART_HIT, 0.0f, { -1.0f, 0.25f, 0.1f }, { 0.0f, 0.0f, 0.0f } } },
    { { ITEMMODEL_IT_Q_02_KINOKO_HUMMER, SE_ITEM_HIT, 1.2f, { -1.2f, 0.5f, 0.0f }, { 0.0f, -60.0f, -90.0f } },
      { ITEMMODEL_IT_Q_02_KINOKO_HUMMER, SE_ITEM_HIT, 0.0f, { 1.0f, 0.5f, 0.0f }, { 0.0f, 0.0f, 0.0f } } },
    { { ITEMMODEL_IT_S_02_PIKO_HUMMER, SE_PIKOPIKO_HAMMER, 1.2f, { -1.5f, 0.5f, 0.0f }, { 0.0f, 110.0f, -90.0f } },
      { ITEMMODEL_IT_S_02_PIKO_HUMMER, SE_PIKOPIKO_HAMMER, 0.0f, { 0.0f, 0.5f, 0.0f }, { 0.0f, 0.0f, 0.0f } } },
    { { ITEMMODEL_IT_S_02_PIKO_HUMMER_MS, SE_PIKOPIKO_HAMMER, 1.2f, { -1.5f, 0.5f, 0.0f }, { 0.0f, 90.0f, -90.0f } },
      { ITEMMODEL_IT_S_02_PIKO_HUMMER_MS, SE_PIKOPIKO_HAMMER, 0.0f, { 0.0f, 0.5f, 0.0f }, { 0.0f, 0.0f, 0.0f } } },
    { { ITEMMODEL_IT_R_02_10T_HUMMER, SE_HAMMER_KART_HIT, 0.72f, { -2.5f, 0.5f, 0.5f }, { 0.0f, 20.0f, -90.0f } },
      { ITEMMODEL_IT_R_02_10T_HUMMER, SE_HAMMER_KART_HIT, 0.0f, { -2.5f, 0.5f, 0.5f }, { 0.0f, 0.0f, 0.0f } } },
    { { ITEMMODEL_IT_T_02_MOMSTER_HUMMER, SE_ITEM_SHATTER, 1.0f, { -2.5f, 0.5f, 0.0f }, { 180.0f, 90.0f, 0.0f } },
      { ITEMMODEL_IT_T_02_MOMSTER_HUMMER, SE_ITEM_SHATTER, 0.0f, { -2.5f, 0.5f, 0.0f }, { 0.0f, 0.0f, 0.0f } } },
    { { ITEMMODEL_IT_P_02_HARISEN, SE_ITEM_SHATTER, 2.0f, { -0.5f, 0.0f, 0.4f }, { 0.0f, 150.0f, -90.0f } },
      { ITEMMODEL_IT_P_02_HARISEN, SE_ITEM_SHATTER, 0.0f, { -0.5f, 0.0f, 0.4f }, { 0.0f, 0.0f, 0.0f } } },
    { { ITEMMODEL_IT_M_02_FURAIPAN, SE_TARAI_HIT, 1.2f, { -1.0f, 0.5f, 0.0f }, { 0.0f, -10.0f, -90.0f } },
      { ITEMMODEL_IT_M_02_FURAIPAN, SE_TARAI_HIT, 0.0f, { -1.0f, 0.5f, 0.0f }, { 0.0f, 0.0f, 0.0f } } },
    { { ITEMMODEL_IT_C_08_THUNDER_STICK, SE_ELECTRIC_GATE_HIT, 1.2f, { -2.0f, 0.5f, 0.0f }, { 0.0f, 60.0f, -90.0f } },
      { ITEMMODEL_IT_C_08_THUNDER_STICK, SE_ELECTRIC_GATE_HIT, 0.0f, { -2.0f, 0.5f, 0.0f }, { 0.0f, 0.0f, 0.0f } } },
    { { ITEMMODEL_IT_O_02_BIYO_PUNCH, SE_ITEM_HIT, 1.2f, { 0.0f, 0.0f, 0.0f }, { 180.0f, 30.0f, 0.0f } },
      { ITEMMODEL_IT_O_02_BIYO_PUNCH, SE_ITEM_HIT, 0.0f, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f } } },
    { { ITEMMODEL_IT_U_02_SPANA, SE_HAMMER_KART_HIT, 1.2f, { 0.0f, 0.0f, 0.8f }, { 0.0f, 0.0f, -90.0f } },
      { ITEMMODEL_IT_U_02_SPANA, SE_HAMMER_KART_HIT, 0.0f, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f } } },
    { { ITEMMODEL_IT_V_02_PENCIL, SE_HAMMER_KART_HIT, 1.2f, { -0.5f, 0.5f, 1.5f }, { 0.0f, 30.0f, -90.0f } },
      { ITEMMODEL_IT_V_02_PENCIL, SE_HAMMER_KART_HIT, 0.0f, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f } } }
};

/* Mametch's thunder stick offsets, in place of its pose's (the stick grows
 * from [1] to [0]). */
Vec g_mametchStickOffsets[2] = {
    { -1.0f, 0.0f, 2.5f },
    { -1.0f, 0.0f, 0.0f }
};
HandheldPose g_handheldItemPoses[10] = {
    { 0, 1.3f, { 0.0f, 0.0f, 0.0f }, { 0.0f, 30.0f, 0.0f } },
    { 0, 0.5f, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f } },
    { 0, 1.1f, { 0.0f, 3.0f, 0.0f }, { 0.0f, 0.0f, 0.0f } },
    { 0, 1.1f, { 0.0f, 3.0f, 0.0f }, { 0.0f, 0.0f, 0.0f } },
    { 0, 0.8f, { 0.0f, 2.0f, 0.0f }, { 0.0f, 120.0f, 0.0f } },
    { 0, 1.1f, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f } },
    { 0, 1.2f, { 0.0f, 1.0f, 0.0f }, { 0.0f, 0.0f, 0.0f } },
    { 1, 1.0f, { -1.5f, 1.0f, 0.0f }, { -90.0f, 0.0f, -100.0f } },
    { 0, 0.4f, { 0.0f, 4.0f, 0.0f }, { 0.0f, -50.0f, 0.0f } },
    { 0, 0.8f, { 0.0f, 1.0f, 0.0f }, { 0.0f, -30.0f, 0.0f } }
};
EffectAnchor g_foodEffectAnchors[10] = {
    { 1.0f, 2.0f },
    { 3.0f, 4.5f },
    { 0.0f, 1.5f },
    { 0.0f, 1.8f },
    { 4.5f, 2.5f },
    { 2.5f, 2.5f },
    { 0.0f, 1.5f },
    { 2.5f, 1.5f },
    { 3.0f, 7.0f },
    { 3.0f, 2.0f }
};
HandheldPose g_kartGearPoses[6] = {
    { 0, 1.0f, { 0.0f, 2.0f, 0.0f }, { 20.0f, 125.0f, 0.0f } },
    { 0, 0.9f, { 0.0f, 3.5f, 0.0f }, { 20.0f, 150.0f, 0.0f } },
    { 0, 0.5f, { 0.0f, 2.0f, 0.0f }, { 0.0f, 150.0f, 0.0f } },
    { 0, 2.5f, { 0.0f, 1.0f, 0.0f }, { 0.0f, 0.0f, 0.0f } },
    { 0, 0.8f, { 0.0f, 0.0f, 0.0f }, { 0.0f, 150.0f, 0.0f } },
    { 0, 0.8f, { 0.0f, 0.0f, 0.0f }, { 0.0f, 150.0f, 0.0f } }
};
HandheldPose g_powerupPoses[6] = {
    { 0, 0.9f, { 0.0f, 1.5f, 0.0f }, { 0.0f, 0.0f, 0.0f } },
    { 0, 0.9f, { 0.0f, 1.0f, 0.0f }, { 0.0f, 0.0f, 0.0f } },
    { 0, 0.9f, { 0.0f, 1.0f, 0.0f }, { 0.0f, 0.0f, 0.0f } },
    { 0, 1.9f, { 0.0f, 0.5f, 0.0f }, { 0.0f, 90.0f, 0.0f } },
    { 0, 2.2f, { 0.0f, 0.7f, 0.0f }, { 0.0f, 180.0f, 0.0f } },
    { 0, 1.0f, { 0.0f, 1.0f, 0.0f }, { 0.0f, -30.0f, 0.0f } }
};
ScaleCurve g_lightAttachmentScaleCurve = { { 1.0f, 0.736f, 1.0834f, 1.26709f, 1.0f },
    { 1.0f, 0.69324f, 1.3203f, 0.6579f, 1.0f }, { 1.0f, 0.985f, 0.8814f, 1.19209f, 1.0f },
    { 80.0f, 97.0f, 108.0f, 115.0f, 120.0f } };

/* Defined below. */
void ItemObject_Tick_UsoAlarm(ItemObject *self, HandheldItemWork *work);
void ItemObject_Tick_MonsterShieldGhost(ItemObject *self);
/* The three ghosts, by variant. */
enum MonsterShieldGhost { MSHIELD_GHOST_PINK, MSHIELD_GHOST_ORANGE, MSHIELD_GHOST_LIGHT_BLUE, MSHIELD_GHOSTS };
void ItemObject_Tick_MonsterShield(ItemObject *self, HandheldItemWork *work);
void ItemObject_Tick_Fairy(ItemObject *self, HandheldItemWork *work);
static void SpinUp_Tick(ItemObject *self, HandheldItemWork *work);
void ItemObject_Tick_Star(ItemObject *self, HandheldItemWork *work);

/* A placeholder item: it waits for the launch request, then frees itself. */
void Item_Tick_AwaitInitThenFree(ItemObject *self) {
    switch (self->state) {
    case ITEM_STATE_SPAWN:
        self->state = ITEM_STATE_ACTIVE;
    case ITEM_STATE_ACTIVE:
        if (self->common.launch) {
            self->common.launch = 0;
            self->FreeToPool();
        }
        break;
    }
}

/* The hammers and other swung items held on the kart
 * (ITEM_HAMMER_L..ITEM_BIYOYON_PUNCH, ITEM_SPANNER, ITEM_DODEKA_ENPITU). The
 * item is attached to the kart's hand joint (KARTJOINT_HAND), swings over 22
 * frames when it is fired (there and back, up to twice its size), hits the kart
 * that touches it and fades out when it is let go. ITEM_DENGEKI_STICK also
 * drives a trail effect with a looping SE, ITEM_BIYOYON_PUNCH animates its
 * chain. */
void Item_Tick_Hammer(ItemObject *self) {
    ShellHoldWork *work = (ShellHoldWork *)self->work;
    Vec jointPos;
    Vec rot;
    int done = 0;

    switch (self->state) {
    case ITEM_STATE_SPAWN:
        switch (self->kind) {
        case ITEM_HAMMER_L:
            self->variant = HAMMERKIND_HAMMER_L;
            break;
        case ITEM_HAMMER_M:
            self->variant = HAMMERKIND_HAMMER_M;
            break;
        case ITEM_KINOKO_HAMMER:
            self->variant = HAMMERKIND_KINOKO_HAMMER;
            break;
        case ITEM_PIKOPIKO_HAMMER:
            self->variant = HAMMERKIND_PIKOPIKO_HAMMER;
            break;
        case ITEM_PIKOPIKO_HAMMER_W:
            self->variant = HAMMERKIND_PIKOPIKO_HAMMER_W;
            break;
        case ITEM_10T_HAMMER:
            self->variant = HAMMERKIND_10T_HAMMER;
            break;
        case ITEM_MONSTER_HAMMER:
            self->variant = HAMMERKIND_MONSTER_HAMMER;
            break;
        case ITEM_HARISEN:
            self->variant = HAMMERKIND_HARISEN;
            break;
        case ITEM_FRYING_PAN:
            self->variant = HAMMERKIND_FRYING_PAN;
            break;
        case ITEM_DENGEKI_STICK:
            self->variant = HAMMERKIND_DENGEKI_STICK;
            break;
        case ITEM_BIYOYON_PUNCH:
            self->variant = HAMMERKIND_BIYOYON_PUNCH;
            break;
        case ITEM_SPANNER:
            self->variant = HAMMERKIND_SPANNER;
            break;
        case ITEM_DODEKA_ENPITU:
            self->variant = HAMMERKIND_DODEKA_ENPITU;
            break;
        }
        self->sprite.Init(g_hammerPoses[self->variant][0].modelIndex);
        self->ShowTransparent();
        ItemTracker_AcquireLock(self);
        ItemTracker_SetTrackPhase(self, 0);
        work->swing = 1.0f;
        if (self->kind == ITEM_BIYOYON_PUNCH) {
            self->sprite.SetJointScaleByName("item_chn96_joint", 1.5f, 1.6f, 1.0f);
        }
        if (self->kind == ITEM_DENGEKI_STICK) {
            work->trail = DrawEffect_SpawnDirect(Effect_DengekiStickGlow_Init);
            work->seCh = -1;
        }
        work->timers[0] = 0;
        self->state = ITEM_STATE_ACTIVE;
    case ITEM_STATE_ACTIVE:
        break;
    }

    if (self->CheckCollision() == ITEMCOLL_HIT) {
        self->SayHit(work->driver);
        if (work->driver != ItemTracker_GetTargetKart(self)) {
            self->DispatchHit(0, 0, 0);
            SoundMgr_PlaySE_Positional(g_hammerPoses[self->variant][0].se, self->position);
        }
    }
    if (work->swing < 1.0f) {
        ItemTracker_SetTrackPhase(self, 1);
    } else {
        ItemTracker_SetTrackPhase(self, 0);
    }
    switch (work->launch) {
    case ITEM_LAUNCH_NONE:
        self->FadeIn(0.1f);
        break;
    case ITEM_LAUNCH_RELEASE:
        if (self->FadeStep(0.02f)) {
            self->sprite.alpha = 0.0f;
            done = 1;
        }
        break;
    case ITEM_LAUNCH_DISCARD:
        done = 1;
        break;
    }
    if (done) {
        if (self->kind == ITEM_DENGEKI_STICK) {
            DrawEffect_FinishAndClear(&work->trail);
            SoundMgr_EndSE(SE_ELECTRIC_LOOP, work->seCh);
        }
        ItemTracker_ReleaseLock(self);
        self->Dispose();
        return;
    }
    if (work->fired != 0) {
        work->swing = 0.0f;
        if (self->kind == ITEM_BIYOYON_PUNCH) {
            SoundMgr_PlaySE_Positional(SE_BIYOYON_PUNCH, self->position);
            work->timers[0] = 0;
        } else if (self->kind != ITEM_PIKOPIKO_HAMMER && self->kind != ITEM_PIKOPIKO_HAMMER_W) {
            SoundMgr_PlaySE_Positional(SE_HAMMER_HIT, self->position);
        }
        work->fired = 0;
    }
    if (self->kind == ITEM_BIYOYON_PUNCH) {
        if (work->timers[0] == 0) {
            work->swing += 0.05f;
        }
    } else {
        work->swing += 1.0f / 22.0f;
    }
    KeepAtMost(work->swing, 1.0f);
    if (work->swing < 1.0f) {
        self->sprite.animated = 1;
    } else self->HideInFirstPerson(work->driver);
    self->scale =
        g_hammerPoses[self->variant][0].scale * work->driver->GetItemSizeFactor() * work->driver->GetHeldItemScale();
    if (work->swing < 1.0f) {
        self->scale *= 1.0f + sinf(DEG_TO_RAD(180.0f) * work->swing);
    }
    Vec3_Lerp(&jointPos, g_hammerPoses[self->variant][1].pos, g_hammerPoses[self->variant][0].pos,
              sinf(DEG_TO_RAD(180.0f) * work->swing));
    if (work->driver->chara == CHARA_MAMETCH && self->kind == ITEM_DENGEKI_STICK) {
        Vec3_Lerp(&jointPos, g_mametchStickOffsets[1], g_mametchStickOffsets[0], sinf(DEG_TO_RAD(180.0f) * work->swing));
    }
    rot.x = DEG_TO_RAD(g_hammerPoses[self->variant][0].rot.x);
    rot.y = DEG_TO_RAD(g_hammerPoses[self->variant][0].rot.y);
    rot.z = DEG_TO_RAD(g_hammerPoses[self->variant][0].rot.z);
    self->sprite.BuildJoint12EulerTransform(work->driver, jointPos, rot, self->scale);
    self->PositionFromMatrix();
    if (self->kind == ITEM_BIYOYON_PUNCH) {
        self->sprite.SetAnim(1, 20.0f * work->swing);
        self->sprite.SetSpeed(0.0f);
    }
    if (self->kind == ITEM_DENGEKI_STICK) {
        if (self->sprite.animated) {
            work->trail->DengekiStickGlow_FollowItem(self->sprite.matrix, self->sprite.alpha);
        } else {
            work->trail->DengekiStickGlow_FollowItem(self->sprite.matrix, 0.0f);
        }
        if (work->driver->localPlayer != 0) {
            SoundMgr_LoopSE(SE_ELECTRIC_LOOP, self->position, work->seCh);
        }
    }
    Timers_Tick(work->timers);
}

/* The food items (ITEM_CAKE..ITEM_PRINCESS_DRINK). Each kind is held either by
 * the character's hand or by the kart's hand joint (KARTJOINT_HAND) with a
 * per-kind offset/rotation (on the hand joint also scaled by the driver's item
 * size), and drives a child effect until the holder lets go of it (ITEM_NIKU
 * and ITEM_PRINCESS_DRINK play an SE when dropped). */
void Item_Tick_Food(ItemObject *self) {
    HeldPropWork *work = (HeldPropWork *)self->work;
    float m[4][4];
    Vec offset;
    Vec rot;
    Vec rot2;
    Vec v;

    switch (self->state) {
    case ITEM_STATE_SPAWN:
        switch (self->kind) {
        case ITEM_CAKE:
            self->variant = FOODKIND_CAKE;
            break;
        case ITEM_NINNIKU:
            self->variant = FOODKIND_NINNIKU;
            break;
        case ITEM_POWER_ESA:
            self->variant = FOODKIND_POWER_ESA;
            break;
        case ITEM_MONSTER_ESA:
            self->variant = FOODKIND_MONSTER_ESA;
            break;
        case ITEM_STAR_BANANA:
            self->variant = FOODKIND_STAR_BANANA;
            break;
        case ITEM_MELON:
            self->variant = FOODKIND_MELON;
            break;
        case ITEM_HONOO_NO_MOTO:
            self->variant = FOODKIND_HONOO_NO_MOTO;
            break;
        case ITEM_OISII_BANANA:
            self->variant = FOODKIND_OISII_BANANA;
            break;
        case ITEM_NIKU:
            self->variant = FOODKIND_NIKU;
            break;
        case ITEM_PRINCESS_DRINK:
            self->variant = FOODKIND_PRINCESS_DRINK;
            break;
        }
        switch (self->kind) {
        case ITEM_CAKE:
            self->sprite.Init(ITEMMODEL_IT_M_00_CAKE);
            break;
        case ITEM_NINNIKU:
            self->sprite.Init(ITEMMODEL_IT_O_04_GARLIC_BALL);
            break;
        case ITEM_POWER_ESA:
            self->sprite.InitBillboard(ITEMMODEL_IT_S_00_POWER_ESA);
            break;
        case ITEM_MONSTER_ESA:
            self->sprite.InitBillboard(ITEMMODEL_IT_T_04_MONSTER_ESA);
            break;
        case ITEM_STAR_BANANA:
            self->sprite.Init(ITEMMODEL_IT_R_00_STAR_BANANA);
            break;
        case ITEM_MELON:
            self->sprite.Init(ITEMMODEL_IT_P_04_MELON);
            break;
        case ITEM_HONOO_NO_MOTO:
            self->sprite.InitBillboard(ITEMMODEL_IT_N_02_BASE_FIRE);
            break;
        case ITEM_OISII_BANANA:
            self->sprite.Init(ITEMMODEL_IT_R_04_DELICIOUS_BANANA);
            break;
        case ITEM_NIKU:
            self->sprite.Init(ITEMMODEL_IT_N_04_MERT);
            break;
        case ITEM_PRINCESS_DRINK:
            self->sprite.Init(ITEMMODEL_IT_M_04_PRINCESS_DRINK);
            break;
        }
        self->sprite.flags = SPRITE_OWN_ANIM;
        self->ShowTransparent();
        switch (self->kind) {
        case ITEM_POWER_ESA:
        case ITEM_STAR_BANANA:
        case ITEM_PRINCESS_DRINK:
            work->fx = DrawEffect_SpawnDirect(Effect_MutekiRings_Init);
            break;
        case ITEM_CAKE:
        case ITEM_NINNIKU:
        case ITEM_MONSTER_ESA:
        case ITEM_MELON:
        case ITEM_OISII_BANANA:
        case ITEM_NIKU:
            work->fx = DrawEffect_SpawnDirect(Effect_RefreshStandby_Init);
            break;
        }
        self->state = ITEM_STATE_ACTIVE;
    case ITEM_STATE_ACTIVE:
        break;
    }

    if (work->launch) {
        switch (self->kind) {
        case ITEM_OISII_BANANA:
            break;
        case ITEM_NIKU:
            SoundMgr_PlaySE_Positional(SE_NIKU, self->position);
            break;
        case ITEM_PRINCESS_DRINK:
            SoundMgr_PlaySE_Positional(SE_PRINCESS_DRINK, self->position);
            break;
        }
        DrawEffect_FinishAndClear(&work->fx);
        self->Dispose();
        return;
    }
    self->FadeIn(0.1f);
    self->scale =
        g_handheldItemPoses[self->variant].scale * work->driver->GetItemSizeFactor() * work->driver->GetHeldItemScale();
    if (g_handheldItemPoses[self->variant].onKart) {
        work->driver->GetJointTranslation(KARTJOINT_HAND, &self->position);
        Vec3_Copy(&offset, &g_handheldItemPoses[self->variant].ofs);
        rot.x = DEG_TO_RAD(g_handheldItemPoses[self->variant].rot.x);
        rot.y = DEG_TO_RAD(g_handheldItemPoses[self->variant].rot.y);
        rot.z = DEG_TO_RAD(g_handheldItemPoses[self->variant].rot.z);
        self->sprite.BuildJoint12EulerTransform(work->driver, offset, rot, self->scale);
    } else {
        rot2.x = DEG_TO_RAD(g_handheldItemPoses[self->variant].rot.x);
        rot2.y = DEG_TO_RAD(g_handheldItemPoses[self->variant].rot.y);
        rot2.z = DEG_TO_RAD(g_handheldItemPoses[self->variant].rot.z);
        self->HoldInHand(g_handheldItemPoses[self->variant].ofs, rot2, ITEMHOLD_AS_IS,
                                       g_handheldItemPoses[self->variant].scale);
    }
    self->HideInFirstPerson(work->driver);
    self->sprite.TickAnim();
    switch (self->kind) {
    case ITEM_OISII_BANANA:
        JointByName_GetWorldPosition(&v, &self->sprite, "item_center_joint");
        break;
    case ITEM_STAR_BANANA:
        JointByName_GetWorldPosition(&v, &self->sprite, "item_center_joint");
        break;
    case ITEM_CAKE:
        JointByName_GetWorldPosition(&v, &self->sprite, "item_center_joint");
        break;
    default:
        Vec3_Set(&v, 0.0f, g_foodEffectAnchors[self->variant].y, 0.0f);
        self->GetMatrix44(m);
        Mtx44_TransformVec3(&v, m, v);
        break;
    }
    float size = self->scale * g_foodEffectAnchors[self->variant].scale;
    switch (self->kind) {
    case ITEM_POWER_ESA:
    case ITEM_STAR_BANANA:
    case ITEM_PRINCESS_DRINK:
        if (self->sprite.animated) {
            work->fx->MutekiRings_FollowItem(v, size, self->sprite.alpha);
        } else {
            work->fx->MutekiRings_FollowItem(v, size, 0.0f);
        }
        break;
    case ITEM_CAKE:
    case ITEM_NINNIKU:
    case ITEM_MONSTER_ESA:
    case ITEM_MELON:
    case ITEM_OISII_BANANA:
    case ITEM_NIKU:
        if (self->sprite.animated) {
            work->fx->RefreshStandby_FollowItem(v, size, self->sprite.alpha);
        } else {
            work->fx->RefreshStandby_FollowItem(v, size, 0.0f);
        }
        break;
    }
    Timers_Tick(work->timers);
}

/* Picks the mushroom's model and puts it in the hand. */
static inline void Mushroom_Spawn(ItemObject *self, HeldPropWork *work) {
    switch (self->kind) {
    case ITEM_MIRACLE_KINOKO:
        self->sprite.Init(ITEMMODEL_IT_Q_00_MIRACLE_KINOKO);
        break;
    case ITEM_DASH_KINOKO:
        self->sprite.Init(ITEMMODEL_IT_F_00_DASH_KINOKO);
        break;
    case ITEM_GENKI_KINOKO:
        self->sprite.Init(ITEMMODEL_IT_Q_04_GENKI_KINOKO);
        break;
    case ITEM_KYODAIKA_KINOKO:
        self->sprite.Init(ITEMMODEL_IT_F_04_BIG_KINOKO);
        break;
    case ITEM_KYUUSYUU_KINOKO:
        self->sprite.Init(ITEMMODEL_IT_F_01_KYUSYU_KINOKO);
        break;
    case ITEM_NURUNURU_KINOKO:
        self->sprite.Init(ITEMMODEL_IT_F_03_NURU_KINOKO);
        break;
    case ITEM_TOUMEI_KINOKO:
        self->sprite.Init(ITEMMODEL_IT_F_02_TOUMEI_KINOKO);
        break;
    case ITEM_HEAVY_KINOKO:
        self->sprite.Init(ITEMMODEL_IT_F_07_HEAVY_KINOKO);
        break;
    }
    self->sprite.flags = SPRITE_OWN_ANIM;
    self->ShowTransparent();
    work->fade = 0.0f;
    work->phase = 0.0f;
    work->driver->GetJointTranslation(KARTJOINT_HAND, &self->position);
    switch (self->kind) {
    case ITEM_MIRACLE_KINOKO:
        work->fx = DrawEffect_SpawnDirect(Effect_MutekiRings_Init);
        break;
    case ITEM_DASH_KINOKO:
        break;
    case ITEM_GENKI_KINOKO:
        self->sprite.SetAnim(3);
        work->fx = DrawEffect_SpawnDirect(Effect_RefreshStandby_Init);
        break;
    case ITEM_KYODAIKA_KINOKO:
        break;
    case ITEM_KYUUSYUU_KINOKO:
        work->fx = DrawEffect_SpawnDirect(Effect_Kyuusyuu_Init);
        break;
    case ITEM_NURUNURU_KINOKO:
        self->sprite.ShowJoint("item_a_nuru_k_joint");
        self->sprite.HideJoint("item_b_nuru_effect_joint");
        work->child = ItemObject_AllocFromPool(Item_Tick_Null);
        if (work->child != 0) {
            work->child->sprite.Init(ITEMMODEL_IT_F_03_NURU_KINOKO);
            work->child->sprite.SetTranslateDxDy(0.0f, -(1.0f / 120.0f));
            work->child->sprite.HideJoint("item_a_nuru_k_joint");
            work->child->sprite.ShowJoint("item_b_nuru_effect_joint");
            work->child->sprite.SetMatrixSourceEnabled(1);
        }
        break;
    }
    work->timers[0] = 0;
    self->SetState(ITEM_STATE_ACTIVE);
}

/* The mushrooms (ITEM_MIRACLE_KINOKO..ITEM_HEAVY_KINOKO) held by the
 * character until the holder lets go of it. ITEM_KYODAIKA_KINOKO pulses its
 * scale along per-axis keyframe curves, ITEM_NURUNURU_KINOKO keeps a second
 * sprite nudged toward the camera, ITEM_TOUMEI_KINOKO flickers, and the
 * others drive a child effect from a named joint. */
void Item_Tick_Mushroom(ItemObject *self) {
    HeldPropWork *work = (HeldPropWork *)self->work;
    float m[4][4];
    float scaled[4][4];
    float translation[4][4];
    float stretch[3];
    Vec v;
    Vec itemCenter;
    Vec f01Center;
    Vec d;

    switch (self->state) {
    case ITEM_STATE_SPAWN:
        Mushroom_Spawn(self, work);
    case ITEM_STATE_ACTIVE:
        break;
    }

    if (work->launch) {
        Item_FreeAndClear(&work->child);
        DrawEffect_FinishAndClear(&work->fx);
        self->Dispose();
        return;
    }
    if (self->kind == ITEM_MIRACLE_KINOKO) {
        Item_BuildLocalTransformFromHandJoint(1.0f, DEG_TO_RAD(165.0f), 1.0f, self, ITEMHOLD_AS_IS);
    } else {
        Item_BuildLocalTransformFromHandJoint(0.0f, DEG_TO_RAD(165.0f), 1.0f, self, ITEMHOLD_AS_IS);
    }
    if (self->kind == ITEM_KYODAIKA_KINOKO) {
        PulseKey keys[3] = {
            { { 0.0f, 8.0f, 17.0f, 45.0f, 73.0f, 101.0f, 150.0f, 178.0f, 200.0f },
              { 1.0f, 2.6036f, 1.5072f, 1.8807f, 1.6317f, 1.706f, 1.706f, 0.9572f, 1.0f } },
            { { 0.0f, 11.0f, 20.0f, 48.0f, 76.0f, 101.0f, 150.0f, 182.0f, 200.0f },
              { 1.0f, 2.4396f, 1.381f, 1.7734f, 1.6317f, 1.6995f, 1.6995f, 0.8798f, 1.0f } },
            { { 0.0f, 10.0f, 19.0f, 47.0f, 75.0f, 101.0f, 150.0f, 185.0f, 200.0f },
              { 1.0f, 2.6036f, 1.381f, 1.8801f, 1.6317f, 1.7006f, 1.7006f, 0.8881f, 1.0f } },
        };
        for (int i = 0; i < 3; i++) {
            PulseKey *k = &keys[i];
            float *out = &stretch[i];
            if (work->phase <= k->t[0]) {
                *out = k->v[1];
            } else if (k->t[8] <= work->phase) {
                *out = k->v[8];
            } else {
                for (int j = 0; j < 8; j++) {
                    if (k->t[j] <= work->phase && work->phase < k->t[j + 1]) {
                        *out = (work->phase - k->t[j]) * ((k->v[j + 1] - k->v[j]) / (k->t[j + 1] - k->t[j])) +
                               k->v[j];
                    }
                }
            }
            *out = 0.5f * *out + 0.5f;
        }
        self->Stretch(m, scaled, stretch);
        Float_GrowTo(&work->phase, 1.0f, 101.0f);
    }
    self->sprite.TickAnim();
    Float_StepUp(&work->fade, 0.1f, 1.0f);
    self->sprite.alpha = work->fade;
    self->HideInFirstPerson(work->driver);
    switch (self->kind) {
    case ITEM_MIRACLE_KINOKO:
        if (work->fx != 0) {
            JointByName_GetWorldPosition(&v, &self->sprite, "it_q_00_center_joint");
            if (self->sprite.animated) {
                work->fx->MutekiRings_FollowItem(v, 2.0f * self->scale, self->sprite.alpha);
            } else {
                work->fx->MutekiRings_FollowItem(v, 2.0f * self->scale, 0.0f);
            }
        }
        break;
    case ITEM_GENKI_KINOKO:
        if (work->fx != 0) {
            JointByName_GetWorldPosition(&itemCenter, &self->sprite, "item_center_joint");
            if (self->sprite.animated) {
                work->fx->RefreshStandby_FollowItem(itemCenter, 2.5f * self->scale, self->sprite.alpha);
            } else {
                work->fx->RefreshStandby_FollowItem(itemCenter, 2.5f * self->scale, 0.0f);
            }
        }
        break;
    case ITEM_KYUUSYUU_KINOKO:
        if (work->fx != 0) {
            JointByName_GetWorldPosition(&f01Center, &self->sprite, "it_f_01_center_joint");
            if (self->sprite.animated) {
                work->fx->Kyuusyuu_FollowItem(f01Center, 0.7f * self->scale, self->sprite.alpha);
            } else {
                work->fx->Kyuusyuu_FollowItem(f01Center, 0.7f * self->scale, 0.0f);
            }
        }
        break;
    case ITEM_NURUNURU_KINOKO:
        if (work->child != 0) {
            Mtx_Copy(work->child->sprite.matrix, self->sprite.matrix);
            Vec3_Copy(&work->child->position, &self->position);
            Vec3_Copy(&work->child->rotation, &self->rotation);
            work->child->scale = self->scale;
            if (self->sprite.animated) {
                work->child->sprite.alpha = self->sprite.alpha;
            } else {
                work->child->sprite.alpha = 0.0f;
            }
            Vec3_Subtract_DestFirst(&d, &g_drawEffectCamera.eye, &work->child->position);
            Vec3_SetLength(&d, &d, 0.1f);
            work->child->GetMatrix44(translation);
            Mtx44_Translate(translation, translation, d);
            work->child->sprite.SetMatrix(translation);
        }
        if (work->timers[0] == 0) {
            work->timers[0] = 60;
        }
        break;
    case ITEM_TOUMEI_KINOKO:
        Angle_TurnBy(work->phase, 2.0f);
        self->sprite.alpha *= 0.2f * sinf(work->phase) + 0.6f;
        break;
    }
    Timers_Tick(work->timers);
}

/* The kart bodies and gear (ITEM_WARIO_CAR..ITEM_HANSYA_SHIELD). The item
 * stays in the character's hand with a per-kind offset/rotation
 * (ITEM_REIKONKA spins) until the holder lets go of it, and a child effect
 * follows it each frame. */
void Item_Tick_KartGear(ItemObject *self) {
    HeldPropWork *work = (HeldPropWork *)self->work;
    float m[4][4];
    Vec rot;

    switch (self->state) {
    case ITEM_STATE_SPAWN:
        switch (self->kind) {
        case ITEM_WARIO_CAR:
            self->variant = GEARKIND_WARIO_CAR;
            break;
        case ITEM_SHELL_BODY:
            self->variant = GEARKIND_SHELL_BODY;
            break;
        case ITEM_TAMAGO_BODY:
            self->variant = GEARKIND_TAMAGO_BODY;
            break;
        case ITEM_REIKONKA:
            self->variant = GEARKIND_REIKONKA;
            break;
        case ITEM_SHIELD:
            self->variant = GEARKIND_SHIELD;
            break;
        case ITEM_HANSYA_SHIELD:
            self->variant = GEARKIND_HANSYA_SHIELD;
            break;
        }
        switch (self->kind) {
        case ITEM_WARIO_CAR:
            self->sprite.Init(ITEMMODEL_IT_O_00_WARIO_CAR);
            break;
        case ITEM_SHELL_BODY:
            self->sprite.Init(ITEMMODEL_IT_N_00_SHELL_BODY);
            break;
        case ITEM_TAMAGO_BODY:
            self->sprite.Init(ITEMMODEL_IT_P_00_EGG_BODY);
            break;
        case ITEM_REIKONKA:
            self->sprite.Init(ITEMMODEL_IT_T_05_REIKONKA);
            break;
        case ITEM_SHIELD:
            self->sprite.InitBillboard(ITEMMODEL_IT_G_00_SHIELD);
            break;
        case ITEM_HANSYA_SHIELD:
            self->sprite.InitBillboard(ITEMMODEL_IT_G_01_REFLECT_SHIELD);
            break;
        }
        self->sprite.flags = SPRITE_OWN_ANIM;
        self->ShowTransparent();
        work->spin = 0.0f;
        switch (self->kind) {
        case ITEM_WARIO_CAR:
        case ITEM_SHELL_BODY:
        case ITEM_TAMAGO_BODY:
            work->fx = DrawEffect_SpawnDirect(Effect_MutekiRings_Init);
            break;
        case ITEM_REIKONKA:
            break;
        case ITEM_SHIELD:
        case ITEM_HANSYA_SHIELD:
            work->fx = DrawEffect_SpawnDirect(Effect_ShieldSphere_Init);
            if (work->fx != 0 && self->kind == ITEM_HANSYA_SHIELD) {
                work->fx->variant = SHIELDFX_REFLECT;
            }
            break;
        }
        self->state = ITEM_STATE_ACTIVE;
    case ITEM_STATE_ACTIVE:
        break;
    }

    if (work->launch) {
        DrawEffect_FinishAndClear(&work->fx);
        self->Dispose();
        return;
    }
    self->FadeIn(0.1f);
    rot.x = DEG_TO_RAD(g_kartGearPoses[self->variant].rot.x);
    rot.y = DEG_TO_RAD(g_kartGearPoses[self->variant].rot.y);
    rot.z = DEG_TO_RAD(g_kartGearPoses[self->variant].rot.z);
    if (self->kind == ITEM_REIKONKA) {
        Angle_TurnBy(work->spin, 5.0f);
        Angle_Turn(rot.y, work->spin);
    }
    self->HoldInHand(g_kartGearPoses[self->variant].ofs, rot, ITEMHOLD_AS_IS,
                                   g_kartGearPoses[self->variant].scale);
    self->HideInFirstPerson(work->driver);
    self->sprite.TickAnim();
    self->GetMatrix44(m);
    if (work->fx != 0) {
        Vec v;
        switch (self->kind) {
        case ITEM_WARIO_CAR:
            Vec3_Set(&v, 0.0f, 1.0f, 0.0f);
            Mtx44_TransformVec3(&v, m, v);
            if (self->sprite.animated) {
                work->fx->MutekiRings_FollowItem(v, 2.0f * self->scale, self->sprite.alpha);
            } else {
                work->fx->MutekiRings_FollowItem(v, 2.0f * self->scale, 0.0f);
            }
            break;
        case ITEM_SHELL_BODY:
            if (self->sprite.animated) {
                work->fx->MutekiRings_FollowItem(self->position, 2.6f * self->scale,
                                                     self->sprite.alpha);
            } else {
                work->fx->MutekiRings_FollowItem(self->position, 2.6f * self->scale, 0.0f);
            }
            break;
        case ITEM_TAMAGO_BODY:
            Vec3_Set(&v, 0.0f, 4.0f, 0.0f);
            Mtx44_TransformVec3(&v, m, v);
            if (self->sprite.animated) {
                work->fx->MutekiRings_FollowItem(v, 1.1f * (4.0f * self->scale),
                                                     self->sprite.alpha);
            } else {
                work->fx->MutekiRings_FollowItem(v, 1.1f * (4.0f * self->scale), 0.0f);
            }
            break;
        case ITEM_SHIELD:
        case ITEM_HANSYA_SHIELD:
            if (self->sprite.animated) {
                work->fx->ShieldSphere_FollowItem(self->position, 1.3 * self->scale, self->sprite.alpha);
            } else {
                work->fx->ShieldSphere_FollowItem(self->position, 1.3 * self->scale, 0.0f);
            }
            break;
        }
    }
}

/* Runs the item's own behaviour. */
static inline void Powerup_React(ItemObject *self, HandheldItemWork *work) {
    switch (self->kind) {
    case ITEM_STAR:
        ItemObject_Tick_Star(self, work);
        break;
    case ITEM_SPECIAL_COIN_L:
        SpinUp_Tick(self, work);
        break;
    case ITEM_SPECIAL_COIN_M:
        SpinUp_Tick(self, work);
        break;
    case ITEM_FAIRY:
        ItemObject_Tick_Fairy(self, work);
        break;
    case ITEM_MONSTER_SHIELD:
        ItemObject_Tick_MonsterShield(self, work);
        break;
    case ITEM_USO_ALARM:
        ItemObject_Tick_UsoAlarm(self, work);
        break;
    }
}

/* Picks the item's model, its animation or colour and the glow around it. */
static inline void Powerup_Spawn(ItemObject *self, HandheldItemWork *work) {
    switch (self->kind) {
    case ITEM_STAR:
        self->variant = POWERUPKIND_STAR;
        break;
    case ITEM_SPECIAL_COIN_L:
        self->variant = POWERUPKIND_SPECIAL_COIN_L;
        break;
    case ITEM_SPECIAL_COIN_M:
        self->variant = POWERUPKIND_SPECIAL_COIN_M;
        break;
    case ITEM_FAIRY:
        self->variant = POWERUPKIND_FAIRY;
        break;
    case ITEM_MONSTER_SHIELD:
        self->variant = POWERUPKIND_MONSTER_SHIELD;
        break;
    case ITEM_USO_ALARM:
        self->variant = POWERUPKIND_USO_ALARM;
        break;
    }
    switch (self->kind) {
    case ITEM_STAR:
        self->sprite.Init(ITEMMODEL_IT_L_00_STAR);
        break;
    case ITEM_SPECIAL_COIN_L:
        self->sprite.Init(ITEMMODEL_IT_L_04_SPECIAL_COIN_L);
        break;
    case ITEM_SPECIAL_COIN_M:
        self->sprite.Init(ITEMMODEL_IT_L_04_SPECIAL_COIN_M);
        break;
    case ITEM_FAIRY:
        self->sprite.Init(ITEMMODEL_IT_S_04_FAIRY);
        break;
    case ITEM_MONSTER_SHIELD:
        self->sprite.Init(ITEMMODEL_IT_T_00_MONSTER_SHIELD);
        break;
    case ITEM_USO_ALARM:
        self->sprite.Init(ITEMMODEL_IT_E_04_USO_ALARM);
        break;
    }
    self->sprite.flags = SPRITE_OWN_ANIM;
    self->sprite.alpha = 0.0f;
    work->applyTransform = 1;
    work->angle = 0.0f;
    switch (self->kind) {
    case ITEM_STAR:
        work->fx = DrawEffect_SpawnDirect(Effect_MutekiRings_Init);
        break;
    case ITEM_SPECIAL_COIN_L:
    case ITEM_SPECIAL_COIN_M:
        work->fx = DrawEffect_SpawnDirect(Effect_RefreshStandby_Init);
        break;
    case ITEM_FAIRY:
        self->sprite.SetAnim(FAIRYANIM_HELD);
        work->fx = DrawEffect_SpawnDirect(Effect_RefreshStandby_Init);
        break;
    case ITEM_MONSTER_SHIELD:
        self->sprite.HideJoint("itrm_pink_joint");
        self->sprite.ShowJoint("itrm_orange_joint");
        self->sprite.HideJoint("itrm_mizuiro_joint");
        work->fx = DrawEffect_SpawnDirect(Effect_MutekiRings_Init);
        break;
    case ITEM_USO_ALARM:
        self->sprite.SetAnim(USOALARMANIM_HELD);
        break;
    }
    self->sprite.SetMatrixSourceEnabled(1);
    self->state = ITEM_STATE_ACTIVE;
}

/* ITEM_STAR..ITEM_USO_ALARM (star, the two special coins, fairy, monster
 * shield, fake alarm). Holds the item in the character's hand with a
 * per-kind offset and rotation, launches or drops it on the hold flag, then
 * runs the kind's own tick. A child effect follows the item each frame. */
void Item_Tick_Powerup(ItemObject *self) {
    float inv[4][4];
    float m[4][4];
    Vec offset;
    Vec rot;
    HandheldItemWork *work = (HandheldItemWork *)self->work;

    switch (self->state) {
    case ITEM_STATE_SPAWN:
        Powerup_Spawn(self, work);
    case ITEM_STATE_ACTIVE:
        self->FadeIn(0.1f);
        Vec3_Copy(&offset, &g_powerupPoses[self->variant].ofs);
        rot.x = DEG_TO_RAD(g_powerupPoses[self->variant].rot.x);
        rot.y = DEG_TO_RAD(g_powerupPoses[self->variant].rot.y);
        rot.z = DEG_TO_RAD(g_powerupPoses[self->variant].rot.z);
        if (self->kind == ITEM_STAR || self->kind == ITEM_SPECIAL_COIN_L ||
            self->kind == ITEM_SPECIAL_COIN_M) {
            Angle_TurnBy(work->angle, 5.0f);
            Angle_Turn(rot.y, work->angle);
            offset.y += (1.0f + sinf(work->angle)) / 2.0f;
        }
        self->HoldInHand(offset, rot, ITEMHOLD_AS_IS, g_powerupPoses[self->variant].scale);
        self->HideInFirstPerson(work->driver);
        switch (work->launch) {
        case ITEM_LAUNCH_RELEASE:
            work->launch = 0;
            self->sprite.SetMatrixSourceEnabled(0);
            DrawEffect_FinishAndClear(&work->fx);
            self->sprite.alpha = 1.0f;
            if (work->driver != 0) {
                work->driver->GetRootMatrix44(inv, inv);
                Mtx44_TransformVec3(&work->offset, inv, self->position);
            }
            self->SetState(ITEM_STATE_REACT);
            break;
        case ITEM_LAUNCH_DISCARD:
            work->launch = 0;
            DrawEffect_FinishAndClear(&work->fx);
            self->SetState(ITEM_STATE_DONE);
            return;
        }
        break;
    case ITEM_STATE_REACT:
        Powerup_React(self, work);
        break;
    case ITEM_STATE_DONE:
        self->Dispose();
        return;
    }

    if (work->applyTransform != 0) {
        self->sprite.SetTransform(self->position, self->rotation, self->scale);
    }
    self->sprite.TickAnim();
    self->GetMatrix44(m);
    if (work->fx != 0) {
        float joint[4][4];
        Vec v;
        switch (self->kind) {
        case ITEM_STAR:
            Vec3_Set(&v, 0.0f, 2.5f, 0.0f);
            Mtx44_TransformVec3(&v, m, v);
            if (self->sprite.animated) {
                work->fx->MutekiRings_FollowItem(v, 2.0f * self->scale, self->sprite.alpha);
            } else {
                work->fx->MutekiRings_FollowItem(v, 2.0f * self->scale, 0.0f);
            }
            break;
        case ITEM_SPECIAL_COIN_L:
        case ITEM_SPECIAL_COIN_M:
            Vec3_Set(&v, 0.0f, 2.5f, 0.0f);
            Mtx44_TransformVec3(&v, m, v);
            if (self->sprite.animated) {
                work->fx->RefreshStandby_FollowItem(v, 2.5f * self->scale, self->sprite.alpha);
            } else {
                work->fx->RefreshStandby_FollowItem(v, 2.5f * self->scale, 0.0f);
            }
            break;
        case ITEM_FAIRY:
            Vec3_Set(&v, 0.0f, 1.5f, 0.0f);
            Mtx44_TransformVec3(&v, m, v);
            if (self->sprite.animated) {
                work->fx->RefreshStandby_FollowItem(v, 1.3f * self->scale, self->sprite.alpha);
            } else {
                work->fx->RefreshStandby_FollowItem(v, 1.3f * self->scale, 0.0f);
            }
            break;
        case ITEM_MONSTER_SHIELD:
            Vec3_Set(&v, 0.0f, 1.0f, 0.0f);
            Mtx44_TransformVec3(&v, m, v);
            if (self->sprite.animated) {
                work->fx->MutekiRings_FollowItem(v, self->scale, self->sprite.alpha);
            } else {
                work->fx->MutekiRings_FollowItem(v, self->scale, 0.0f);
            }
            break;
        case ITEM_USO_ALARM:
            JointByName_GetMatrix4x4Transposed(joint, &self->sprite, "item_light_joint");
            if (self->sprite.animated) {
                work->fx->UsoAlarmLights_FollowItem(joint, self->sprite.alpha);
            } else {
                work->fx->UsoAlarmLights_FollowItem(joint, 0.0f);
            }
            break;
        }
    }
    Timers_Tick(work->timers);
}

/* The star (ITEM_STAR) once released. Rises off the kart for three frames,
 * spins above it while following it, and leaves a sparkle every 5 frames; it
 * fades out after 20. */
void ItemObject_Tick_Star(ItemObject *self, HandheldItemWork *work) {

    switch (self->step) {
    case ITEM_STEP_SETUP:
        work->speed = 2.0f;
        work->timers[0] = 20;
        work->timers[1] = 0;
        self->step++;
    case ITEM_STEP_RUN:
        break;
    }

    if (work->timers[0] == 0) {
        self->sprite.alpha -= 0.1f;
        if (self->sprite.alpha < 0.0f) {
            self->sprite.animated = 0;
            self->SetState(ITEM_STATE_DONE);
            return;
        }
    }

    work->speed -= 0.5f;
    if (work->speed < 0.0f) {
        work->speed = 0.0f;
    }
    work->offset.y += work->speed;
    Angle_TurnBy(self->rotation.y, 20.0f);

    if (work->driver != 0) {
        float m[4][4];
        work->driver->GetRootMatrix44(m);
        Mtx44_TransformVec3(&self->position, m, work->offset);
    }

    if (work->driver->IsFirstPersonViewer()) {
        self->sprite.animated = 0;
    } else {
        self->sprite.animated = 1;
    }

    if (work->timers[1] == 0) {
        DrawEffect *spark = DrawEffect_SpawnDirect(Effect_KartSparkle_Update);
        if (spark != 0) {
            Vec3_Copy(&spark->pos, &self->position);
            spark->work.driver = work->driver;
        }
        work->timers[1] = 5;
    }
}

/* With the coin sound, spins up off the kart (rising more slowly each frame),
 * then fades out; kept at its offset from the kart. */
static void SpinUp_Tick(ItemObject *self, HandheldItemWork *work) {

    switch (self->step) {
    case ITEM_STEP_SETUP:
        work->speed = 2.0f;
        SoundMgr_PlaySE_Positional(SE_COIN, self->position);
        self->step++;
    case ITEM_STEP_RUN:
        break;
    }
    work->speed -= 0.2f;
    if (work->speed < 0.0f && self->FadeStep(0.1f)) {
        self->Finish();
        return;
    }
    work->offset.y += work->speed;
    Angle_TurnBy(self->rotation.y, 20.0f);
    if (work->driver != 0) {
        float root[4][4];
        work->driver->GetRootMatrix44(root);
        Mtx44_TransformVec3(&self->position, root, work->offset);
    }
    self->HideInFirstPerson(work->driver);
}

/* The fairy's steps (0 is ITEM_STEP_SETUP). */
enum FairyStep {
    FAIRY_SPIRAL_OUT = 1, /* first turn */
    FAIRY_SPIRAL_IN = 2,  /* second turn */
    FAIRY_FADE_OUT = 3
};

/* The fairy (ITEM_FAIRY) once released circles the kart for two turns,
 * spiralling outward and then back in, with a bob that dips on both turns and
 * rises as it fades out. It leaves a sparkle every other frame. */
void ItemObject_Tick_Fairy(ItemObject *self, HandheldItemWork *work) {
    float root[4][4];

    switch (self->step) {
    case ITEM_STEP_SETUP:
        self->StartSpriteAnim(FAIRYANIM_USED);
        work->angle = 0.0f;
        work->timers[0] = 0;
        self->step++;
    case FAIRY_SPIRAL_OUT:
        if (DEG_TO_RAD(360.0f) < work->angle) {
            work->angle -= DEG_TO_RAD(360.0f);
            self->step++;
        }
        break;
    case FAIRY_SPIRAL_IN:
        if (DEG_TO_RAD(360.0f) < work->angle) {
            self->step++;
        }
        break;
    case FAIRY_FADE_OUT:
        if (self->FadeStep(0.1f)) {
            self->Finish();
            return;
        }
        break;
    }

    work->offset.y += 0.15f;
    float radius = Vec3_HorizontalMagnitude(&work->offset);
    Vec3_ScaleXZ(&work->offset, &work->offset, 1.0f / radius);
    if (self->step == FAIRY_SPIRAL_OUT) {
        radius += 0.15f;
    } else {
        radius -= 0.1f;
    }
    Vec *offset = &work->offset;
    Vec3_ScaleXZ(offset, offset, radius);
    Vec2_RotateY(&work->offset, &work->offset, DEG_TO_RAD(10.0f));
    work->angle += DEG_TO_RAD(10.0f);
    if (work->driver != 0) {
        Vec place;
        Vec3_Copy(&place, &work->offset);
        if (self->step != FAIRY_FADE_OUT) {
            place.y += -10.0f * (Math_FAbs(Angle_Wrap(work->angle)) / DEG_TO_RAD(180.0f));
        } else {
            place.y += 5.0f * (Math_FAbs(Angle_Wrap(work->angle)) / DEG_TO_RAD(180.0f));
        }
        work->driver->GetRootMatrix44(root);
        Mtx44_TransformVec3(&self->position, root, place);
    }
    if (work->driver != 0) {
        work->driver->GetRootMatrix44(root);
        self->rotation.y = AngleStepTowards_Shortest(
            self->rotation.y,
            Angle_Wrap(work->angle + Mtx44_GetYawOfPosZ(root) + DEG_TO_RAD(90.0f)), DEG_TO_RAD(90.0f));
    }
    if (work->timers[0] == 0) {
        DrawEffect *spark = DrawEffect_SpawnDirect(Effect_KartSparkle_Update);
        if (spark != 0) {
            Vec3_Copy(&spark->pos, &self->position);
            spark->work.driver = work->driver;
        }
        work->timers[0] = 2;
    }
    self->HideInFirstPerson(work->driver);
}

/* The monster shield's steps (0 is ITEM_STEP_SETUP). */
enum MonsterShieldStep {
    MSHIELD_HALF_TURN = 1,
    MSHIELD_GHOSTS_OUT = 2 /* the three ghosts are spawned */
};

/* The monster shield (ITEM_MONSTER_SHIELD) once released swings its offset
 * around the kart; after half a turn it spawns the three ghosts, and it
 * retires itself after a full turn. The offset radius and height blend toward
 * kart-scaled targets as it turns. */
void ItemObject_Tick_MonsterShield(ItemObject *self, HandheldItemWork *work) {
    float rest;

    switch (self->step) {
    default:
        break;
    case MSHIELD_GHOSTS_OUT: /* Children have been spawned; continue the orbit below. */
        break;
    case ITEM_STEP_SETUP:
        work->angle = DEG_TO_RAD(360.0f) - Vec3_ToYaw(&work->offset);
        work->angleStart = work->angle;
        SoundMgr_PlaySE_Positional(SE_MONSTER_SHIELD, self->position);
        self->step++;
    case MSHIELD_HALF_TURN:
        if (work->angle < DEG_TO_RAD(180.0f)) {
            for (int i = 0; i < MSHIELD_GHOSTS; i++) {
                ItemObject *child = ItemObject_AllocFromPool(ItemObject_Tick_MonsterShieldGhost);
                if (child != 0) {
                    child->variant = (unsigned char)i;
                    child->common.driver = work->driver;
                }
            }
            self->step++;
        }
        break;
    }

    Vec2_RotateY(&work->offset, &work->offset, DEG_TO_RAD(12.0f));
    work->angle -= DEG_TO_RAD(12.0f);
    if (work->angle < 0.0f) {
        self->sprite.animated = 0;
        self->SetState(ITEM_STATE_DONE);
        return;
    }
    self->sprite.alpha = work->angle / DEG_TO_RAD(180.0f);
    KeepAtLeast(self->sprite.alpha, 0.0f);
    float span = work->angleStart - DEG_TO_RAD(180.0f);
    float t = (span - (work->angle - DEG_TO_RAD(180.0f))) / span;
    KeepAtMost(t, 1.0f);
    float radius = 5.0f * work->driver->GetItemSizeFactor();
    float len = Vec3_HorizontalMagnitude(&work->offset);
    Vec3_ScaleXZ(&work->offset, &work->offset, 1.0f / len);
    rest = 1.0f - t;
    Vec3_ScaleXZ(&work->offset, &work->offset, radius * t + len * rest);
    radius = 3.0f * work->driver->GetItemSizeFactor();
    work->offset.y = radius * t + work->offset.y * rest;
    if (work->driver != 0) {
        float m[4][4];
        work->driver->GetRootMatrix44(m);
        Mtx44_TransformVec3(&self->position, m, work->offset);
    }
    if (work->driver != 0) {
        self->rotation.y =
            Angle_Wrap(DEG_TO_RAD(180.0f) + Mtx_GetYawOfPosZ(work->driver->GetKartRootMtx()));
    }
    self->HideInFirstPerson(work->driver);
}

/* One of the three ghosts of the monster shield (ITEM_MONSTER_SHIELD)
 * orbiting a kart. The variant picks the ghost: it shows only that ghost's
 * joint (pink, orange or light blue) and offsets the orbit start by 120
 * degrees per slot. It circles the kart, faces it, and fades out once the
 * driver's ITEMFX_INVINCIBLE drops or its 600-frame life ends. */
void ItemObject_Tick_MonsterShieldGhost(ItemObject *self) {
    HandheldItemWork *work = (HandheldItemWork *)self->work;
    float root[4][4];
    Vec scaled;
    Vec kart;

    switch (self->state) {
    case ITEM_STATE_SPAWN:
        self->sprite.Init(ITEMMODEL_IT_T_00_MONSTER_SHIELD);
        switch (self->variant) {
        case MSHIELD_GHOST_PINK:
            self->sprite.ShowJoint("itrm_pink_joint");
            self->sprite.HideJoint("itrm_orange_joint");
            self->sprite.HideJoint("itrm_mizuiro_joint");
            break;
        case MSHIELD_GHOST_ORANGE:
            self->sprite.HideJoint("itrm_pink_joint");
            self->sprite.ShowJoint("itrm_orange_joint");
            self->sprite.HideJoint("itrm_mizuiro_joint");
            break;
        case MSHIELD_GHOST_LIGHT_BLUE:
            self->sprite.HideJoint("itrm_pink_joint");
            self->sprite.HideJoint("itrm_orange_joint");
            self->sprite.ShowJoint("itrm_mizuiro_joint");
            break;
        }
        self->sprite.alpha = 0.0f;
        Vec3_Set(&work->offset, 0.0f, 3.0f, 5.0f);
        if (self->variant == MSHIELD_GHOST_ORANGE) {
            Vec2_RotateY(&work->offset, &work->offset, DEG_TO_RAD(120.0f));
        }
        if (self->variant == MSHIELD_GHOST_LIGHT_BLUE) {
            Vec2_RotateY(&work->offset, &work->offset, DEG_TO_RAD(240.0f));
        }
        work->timers[0] = 600;
        self->state = ITEM_STATE_ACTIVE;
    case ITEM_STATE_ACTIVE:
        self->scale = 2.0f * work->driver->GetItemSizeFactor();
        Vec2_RotateY(&work->offset, &work->offset, DEG_TO_RAD(5.0f));
        if (work->driver != 0) {
            work->driver->GetRootMatrix44(root);
            Vec3_Scale(work->driver->GetItemSizeFactor(), &scaled, &work->offset);
            Mtx44_TransformVec3(&self->position, root, scaled);
        }
        if (work->driver != 0) {
            work->driver->GetRootPosition(&kart);
            self->rotation.y = Vec3_HorizontalYawTo(&kart, &self->position);
        }
        if (!work->driver->itemBus->HasFlag(ITEMFX_INVINCIBLE)) {
            work->timers[0] = 0;
        }
        if (work->timers[0] != 0) {
            self->FadeIn(0.1f);
        } else if (self->FadeStep(0.1f)) {
            self->sprite.animated = 0;
            self->FreeToPool();
            return;
        }
        break;
    }

    self->HideInFirstPerson(work->driver);
    self->sprite.SetTransform(self->position, self->rotation, self->scale);
    Timers_Tick(work->timers);
}

static void Vec_SetUniform(Vec *out, float value) {
    out->x = value;
    out->y = value;
    out->z = value;
}

/* The fake alarm's steps (0 is ITEM_STEP_SETUP). */
enum UsoAlarmStep {
    USOALARM_RING = 1,   /* its first animation */
    USOALARM_LIGHTS = 2, /* 180 frames of the second, with the lights */
    USOALARM_FADE_OUT = 3
};

/* Pulled out: rings for 180 frames with its lights on. */
static inline void StartRinging(ItemObject *self, HandheldItemWork *work) {
    if (self->sprite.state == SPRITE_ANIM_DONE) {
        work->timers[0] = 180;
        self->StartSpriteAnim(USOALARMANIM_RING);
        work->applyTransform = 1;
        work->fx = DrawEffect_SpawnDirect(Effect_UsoAlarmLights_Init);
        self->step++;
    }
}

/* The fake alarm (ITEM_USO_ALARM) once released, attached over the kart. It
 * hits all drivers at once, plays its first animation with its scale following
 * a 4-segment curve, then the second for 180 frames with its lights, and fades
 * out. All the while it eases toward a point above and behind the kart. */
void ItemObject_Tick_UsoAlarm(ItemObject *self, HandheldItemWork *work) {

    switch (self->step) {
    case ITEM_STEP_SETUP:
        work->t = 0.0f;
        self->sprite.SetAnim(USOALARMANIM_START);
        self->sprite.SetSpeed(2.0f);
        work->applyTransform = 0;
        self->PropagateHitToAllDrivers(work->driver);
        self->step++;
    case USOALARM_RING:
        StartRinging(self, work);
        break;
    case USOALARM_LIGHTS:
        if (work->timers[0] == 0) {
            self->step++;
        }
        break;
    case USOALARM_FADE_OUT:
        if (self->FadeStep(0.1f)) {
            DrawEffect_FinishAndClear(&work->fx);
            self->sprite.animated = 0;
            self->SetState(ITEM_STATE_DONE);
            return;
        }
        break;
    }

    work->t = 0.05f;
    KeepAtMost(work->t, 1.0f);
    Vec restOffset = { 0.0f, 15.0f, 10.0f };
    Vec3_Lerp(&work->offset, restOffset, work->offset, work->t);
    float t = work->t;
    self->rotation.x = BlendTo(0.0f, self->rotation.x, t);
    if (work->driver != 0) {
        float root[4][4];
        work->driver->GetRootMatrix44(root);
        Mtx44_TransformVec3(&self->position, root, work->offset);
    }
    if (work->applyTransform == 0) {
        Vec scale;
        self->sprite.SetPositionFromVec(self->position);
        self->sprite.SetRotationQuatFromVec(self->rotation);
        t = 80.0f + self->sprite.frame;
        Vec *size = &scale;
        Vec_SetUniform(size, self->scale);
        ScaleCurve *curve = &g_lightAttachmentScaleCurve;
        for (int i = 0; i < 4; i++) {
            if (curve->t[i] <= t && t <= curve->t[i + 1]) {
                const ScaleCurve *key = curve;
                float blend = (1.0f / (curve->t[i + 1] - curve->t[i])) * (t - curve->t[i]);
                size->x *= blend * (key->x[i + 1] - key->x[i]) + key->x[i];
                size->y *= blend * (key->y[i + 1] - key->y[i]) + key->y[i];
                size->z *= blend * (key->z[i + 1] - key->z[i]) + key->z[i];
            }
        }
        self->sprite.SetScaleXYZ(size->x, size->y, size->z);
    }
    self->HideInFirstPerson(work->driver);
}

/* Stops the conga loop, if it plays. */
static inline void StopCongaLoop(HornWork *work) {
    if (work->sePlaying != 0) {
        SoundMgr_StopSE_OrSpecial(SE_CONGA_LOOP, 0);
        work->sePlaying = 0;
    }
}

/* Ends the conga item. */
static inline void EndConga(ItemObject *self, HornWork *work) {
    StopCongaLoop(work);
    self->sprite.animated = 0;
    self->Dispose();
}

/* The conga's steps, and the sub steps of both. */
enum CongaStep {
    CONGA_IN_HAND = 0,
    CONGA_BEAT = 1 /* above and behind the kart */
};
enum CongaSubStep {
    CONGA_FADE_IN = 0,
    CONGA_FADE_OUT = 1
};

/* Every 30 frames the drums reach the karts within 200. */
static inline void Conga_HitAround(ItemObject *self, HornWork *work) {
    if (work->timers[0] == 0) {
        ItemObject hit;
        memcpy(&hit, self, sizeof(ItemObject));
        hit.kind = ITEM_CONGA;
        hit.sprite.modelIndex = ITEMMODEL_NONE_9B;
        ((HornWork *)hit.work)->aliased = work->aliased;
        Vec3_Copy(&hit.position, &self->position);
        hit.scale = 200.0f;
        hit.PropagateHitToDriversInRadius(work->driver);
        work->timers[0] = 30;
    }
}

/* The conga (ITEM_CONGA, it_r_05_conga.dat), a drum whose beat hits karts
 * around the holder. CONGA_IN_HAND shows the conga in the character's hand and
 * fades it in, starting its SE once it is triggered. CONGA_BEAT shows it above
 * and behind the kart and hits the drivers in range every 30 frames, then fades
 * out. */
void Item_Tick_Conga(ItemObject *self) {
    HornWork *work = (HornWork *)self->work;
    float root[4][4];
    float m[4][4];

    switch (self->state) {
    case ITEM_STATE_SPAWN:
        self->sprite.Init(ITEMMODEL_IT_R_05_CONGA);
        self->ShowTransparent();
        work->timers[0] = 0;
        work->sePlaying = 0;
        self->SetState(ITEM_STATE_ACTIVE);
        self->subStep = CONGA_FADE_IN;
    case ITEM_STATE_ACTIVE:
        switch (self->step) {
        case CONGA_IN_HAND: {
            switch (self->subStep) {
            case CONGA_FADE_IN:
                self->FadeIn(0.1f);
                if (work->blast | (work->launch == ITEM_LAUNCH_RELEASE)) {
                    if (work->sePlaying == 0) {
                        SoundMgr_PlaySE_Positional(SE_CONGA_LOOP, self->position);
                        work->sePlaying = 1;
                    }
                    self->subStep = CONGA_FADE_OUT;
                }
                break;
            case CONGA_FADE_OUT:
                if (self->FadeStep(0.1f)) {
                    self->sprite.alpha = 0.0f;
                    if (work->blast != 0) {
                        self->SetStep(CONGA_BEAT);
                    } else {
                        EndConga(self, work);
                        return;
                    }
                }
                break;
            }
            Vec offset = { 0.0f, 0.4f, 0.0f };
            Vec rotations = { 0.0f, DEG_TO_RAD(150.0f), 0.0f };
            self->HoldInHand(offset, rotations, ITEMHOLD_AS_IS, 1.4f);
            break;
        }
        case CONGA_BEAT:
            switch (self->subStep) {
            case CONGA_FADE_IN:
                self->FadeIn(0.1f);
                Conga_HitAround(self, work);
                if (work->launch) {
                    self->subStep = CONGA_FADE_OUT;
                }
                break;
            case CONGA_FADE_OUT:
                if (self->FadeStep(0.1f)) {
                    StopCongaLoop(work);
                    self->sprite.alpha = 0.0f;
                    self->sprite.animated = 0;
                    self->Dispose();
                    return;
                }
                break;
            }
            self->scale = 1.5f * work->driver->GetHeldItemScale();
            work->driver->GetRootMatrix44(root);
            Matrix4_Identity(m);
            Matrix4_PreMultiplyRotY(DEG_TO_RAD(180.0f), m, m);
            Matrix4_PreMultiplyTranslation(0.0f, 8.0f, -8.0f, m, m);
            Matrix4_Multiply(root, m, root);
            self->PlaceScaled(root, m);
            break;
        }
        if (work->launch == ITEM_LAUNCH_DISCARD) {
            work->launch = 0;
            EndConga(self, work);
            return;
        }
        break;
    }

    self->HideInFirstPerson(work->driver);
    Timers_Tick(work->timers);
}

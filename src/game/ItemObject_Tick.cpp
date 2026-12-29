/* 0x800DFF34..0x800E3C30: the ticks of the items held on or around the kart:
 * hammers, the thunder stick, the fake alarm, the monster shield, the fairy
 * and others. */
#include "game/DegToRad.h"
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
/* The shared speed curve table opens the unit's .rodata (0x8032E060); the
 * file is built with read-only strings (-rostr). The scale pulse of the
 * giant mushroom and the three rest vectors follow in .rodata in this
 * order, ahead of the joint names. */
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

struct PulseKey {
    float t[9];
    float v[9];
};

struct PulseTable {
    PulseKey axis[3];
};

static const PulseTable s_pulseTable = { {
    { { 0.0f, 8.0f, 17.0f, 45.0f, 73.0f, 101.0f, 150.0f, 178.0f, 200.0f },
      { 1.0f, 2.6036f, 1.5072f, 1.8807f, 1.6317f, 1.706f, 1.706f, 0.9572f, 1.0f } },
    { { 0.0f, 11.0f, 20.0f, 48.0f, 76.0f, 101.0f, 150.0f, 182.0f, 200.0f },
      { 1.0f, 2.4396f, 1.381f, 1.7734f, 1.6317f, 1.6995f, 1.6995f, 0.8798f, 1.0f } },
    { { 0.0f, 10.0f, 19.0f, 47.0f, 75.0f, 101.0f, 150.0f, 185.0f, 200.0f },
      { 1.0f, 2.6036f, 1.381f, 1.8801f, 1.6317f, 1.7006f, 1.7006f, 0.8881f, 1.0f } },
} };
static const Vec s_lightAttachmentRestOffset = { 0.0f, 15.0f, 10.0f };
static const Vec s_congaHeldOffset = { 0.0f, 0.4f, 0.0f };
static const Vec s_congaHeldRotations = { 0.0f, DEG_TO_RAD(150.0f), 0.0f };

/* ItemObject::variant of the swung items (Item_Tick_Hammer): the row of g_hammerPoses. */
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

/* The hammers' held poses, by variant (.data 0x80420808..0x80420F28). */
HammerPose g_hammerPoses[13][2] = {
    { { 1, 92, 1.2f, { -1.0f, 0.25f, 0.1f }, { 0.0f, 30.0f, -90.0f } }, { 1, 92, 0.0f, { -1.0f, 0.25f, 0.1f }, { 0.0f, 0.0f, 0.0f } } }, /* it_l_02_hummer_l.dat */
    { { 2, 92, 1.2f, { -1.0f, 0.25f, 0.1f }, { 0.0f, 30.0f, -90.0f } }, { 2, 92, 0.0f, { -1.0f, 0.25f, 0.1f }, { 0.0f, 0.0f, 0.0f } } }, /* it_l_02_hummer_m.dat */
    { { 3, 203, 1.2f, { -1.2f, 0.5f, 0.0f }, { 0.0f, -60.0f, -90.0f } }, { 3, 203, 0.0f, { 1.0f, 0.5f, 0.0f }, { 0.0f, 0.0f, 0.0f } } }, /* it_q_02_kinoko_hummer.dat */
    { { 4, 192, 1.2f, { -1.5f, 0.5f, 0.0f }, { 0.0f, 110.0f, -90.0f } }, { 4, 192, 0.0f, { 0.0f, 0.5f, 0.0f }, { 0.0f, 0.0f, 0.0f } } }, /* it_s_02_piko_hummer.dat */
    { { 5, 192, 1.2f, { -1.5f, 0.5f, 0.0f }, { 0.0f, 90.0f, -90.0f } }, { 5, 192, 0.0f, { 0.0f, 0.5f, 0.0f }, { 0.0f, 0.0f, 0.0f } } }, /* it_s_02_piko_hummer_ms.dat */
    { { 6, 92, 0.72f, { -2.5f, 0.5f, 0.5f }, { 0.0f, 20.0f, -90.0f } }, { 6, 92, 0.0f, { -2.5f, 0.5f, 0.5f }, { 0.0f, 0.0f, 0.0f } } }, /* it_r_02_10t_hummer.dat */
    { { 7, 187, 1.0f, { -2.5f, 0.5f, 0.0f }, { 180.0f, 90.0f, 0.0f } }, { 7, 187, 0.0f, { -2.5f, 0.5f, 0.0f }, { 0.0f, 0.0f, 0.0f } } }, /* it_t_02_momster_hummer.dat */
    { { 9, 187, 2.0f, { -0.5f, 0.0f, 0.4f }, { 0.0f, 150.0f, -90.0f } }, { 9, 187, 0.0f, { -0.5f, 0.0f, 0.4f }, { 0.0f, 0.0f, 0.0f } } }, /* it_p_02_harisen.dat */
    { { 10, 133, 1.2f, { -1.0f, 0.5f, 0.0f }, { 0.0f, -10.0f, -90.0f } }, { 10, 133, 0.0f, { -1.0f, 0.5f, 0.0f }, { 0.0f, 0.0f, 0.0f } } }, /* it_m_02_furaipan.dat */
    { { 8, 144, 1.2f, { -2.0f, 0.5f, 0.0f }, { 0.0f, 60.0f, -90.0f } }, { 8, 144, 0.0f, { -2.0f, 0.5f, 0.0f }, { 0.0f, 0.0f, 0.0f } } }, /* it_c_08_thunder_stick.dat */
    { { 11, 203, 1.2f, { 0.0f, 0.0f, 0.0f }, { 180.0f, 30.0f, 0.0f } }, { 11, 203, 0.0f, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f } } }, /* it_o_02_biyo_punch.dat */
    { { 129, 92, 1.2f, { 0.0f, 0.0f, 0.8f }, { 0.0f, 0.0f, -90.0f } }, { 129, 92, 0.0f, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f } } }, /* it_u_02_spana.dat */
    { { 134, 92, 1.2f, { -0.5f, 0.5f, 1.5f }, { 0.0f, 30.0f, -90.0f } }, { 134, 92, 0.0f, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f } } } /* it_v_02_pencil.dat */
};
/* Mametch's thunder stick offsets, in place of its pose's (the stick grows
 * from [1] to [0]). */
Vec g_mametchStickOffsets[2] = {
    { -1.0f, 0.0f, 2.5f },
    { -1.0f, 0.0f, 0.0f }
};
HandheldPose g_handheldItemPoses[10] = {
    { 0, { 0 }, 1.3f, { 0.0f, 0.0f, 0.0f }, { 0.0f, 30.0f, 0.0f } },
    { 0, { 0 }, 0.5f, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f } },
    { 0, { 0 }, 1.1f, { 0.0f, 3.0f, 0.0f }, { 0.0f, 0.0f, 0.0f } },
    { 0, { 0 }, 1.1f, { 0.0f, 3.0f, 0.0f }, { 0.0f, 0.0f, 0.0f } },
    { 0, { 0 }, 0.8f, { 0.0f, 2.0f, 0.0f }, { 0.0f, 120.0f, 0.0f } },
    { 0, { 0 }, 1.1f, { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f } },
    { 0, { 0 }, 1.2f, { 0.0f, 1.0f, 0.0f }, { 0.0f, 0.0f, 0.0f } },
    { 1, { 0 }, 1.0f, { -1.5f, 1.0f, 0.0f }, { -90.0f, 0.0f, -100.0f } },
    { 0, { 0 }, 0.4f, { 0.0f, 4.0f, 0.0f }, { 0.0f, -50.0f, 0.0f } },
    { 0, { 0 }, 0.8f, { 0.0f, 1.0f, 0.0f }, { 0.0f, -30.0f, 0.0f } }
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
    { 0, { 0 }, 1.0f, { 0.0f, 2.0f, 0.0f }, { 20.0f, 125.0f, 0.0f } },
    { 0, { 0 }, 0.9f, { 0.0f, 3.5f, 0.0f }, { 20.0f, 150.0f, 0.0f } },
    { 0, { 0 }, 0.5f, { 0.0f, 2.0f, 0.0f }, { 0.0f, 150.0f, 0.0f } },
    { 0, { 0 }, 2.5f, { 0.0f, 1.0f, 0.0f }, { 0.0f, 0.0f, 0.0f } },
    { 0, { 0 }, 0.8f, { 0.0f, 0.0f, 0.0f }, { 0.0f, 150.0f, 0.0f } },
    { 0, { 0 }, 0.8f, { 0.0f, 0.0f, 0.0f }, { 0.0f, 150.0f, 0.0f } }
};
HandheldPose g_powerupPoses[6] = {
    { 0, { 0 }, 0.9f, { 0.0f, 1.5f, 0.0f }, { 0.0f, 0.0f, 0.0f } },
    { 0, { 0 }, 0.9f, { 0.0f, 1.0f, 0.0f }, { 0.0f, 0.0f, 0.0f } },
    { 0, { 0 }, 0.9f, { 0.0f, 1.0f, 0.0f }, { 0.0f, 0.0f, 0.0f } },
    { 0, { 0 }, 1.9f, { 0.0f, 0.5f, 0.0f }, { 0.0f, 90.0f, 0.0f } },
    { 0, { 0 }, 2.2f, { 0.0f, 0.7f, 0.0f }, { 0.0f, 180.0f, 0.0f } },
    { 0, { 0 }, 1.0f, { 0.0f, 1.0f, 0.0f }, { 0.0f, -30.0f, 0.0f } }
};
ScaleCurve g_lightAttachmentScaleCurve = { { 1.0f, 0.736f, 1.0834f, 1.26709f, 1.0f }, { 1.0f, 0.69324f, 1.3203f, 0.6579f, 1.0f }, { 1.0f, 0.985f, 0.8814f, 1.19209f, 1.0f }, { 80.0f, 97.0f, 108.0f, 115.0f, 120.0f } };

/* Defined below. */
void ItemObject_Tick_UsoAlarm(ItemObject *self, HandheldItemWork *sub);
void ItemObject_Tick_MonsterShieldGhost(ItemObject *self);
void ItemObject_Tick_MonsterShield(ItemObject *self, HandheldItemWork *w);
void ItemObject_Tick_Fairy(ItemObject *self, HandheldItemWork *sub);
static void SpinDrop_Tick(ItemObject *self, HandheldItemWork *sub);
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
 * item is attached to the kart's hand joint (KARTJOINT_HAND), grows in with a
 * sine pulse after being fired, hits the kart that touches it and fades out
 * on the hold flag 0x18C. ITEM_DENGEKI_STICK also drives a trail effect with
 * a looping SE, ITEM_BIYOYON_PUNCH animates its chain. */
void Item_Tick_Hammer(ItemObject *self) {
    ShellHoldWork *w = (ShellHoldWork *)self->work;
    Vec lp;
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
        self->sprite.SetMatrixSourceEnabled(1);
        self->sprite.alpha = 0.0f;
        ItemTracker_AcquireLock(self);
        ItemTracker_SetTrackPhase(self, 0);
        w->grow = 1.0f;
        if (self->kind == ITEM_BIYOYON_PUNCH) {
            self->sprite.SetJointScaleByName("item_chn96_joint", 1.5f, 1.6f, 1.0f);
        }
        if (self->kind == ITEM_DENGEKI_STICK) {
            w->trail = DrawEffect_SpawnDirect(Effect_DengekiStickGlow_Init);
            w->seCh = -1;
        }
        w->timers[0] = 0;
        self->state = ITEM_STATE_ACTIVE;
    case ITEM_STATE_ACTIVE:
        break;
    }

    if (self->CheckCollision() == ITEMCOLL_HIT) {
        RaceVoice_OnItemHitKart(w->driver, ItemTracker_GetTargetKart(self),
                                ItemAlias_HitRemapLookup(self->kind), 0);
        if (w->driver != ItemTracker_GetTargetKart(self)) {
            self->DispatchHit(0, 0, 0);
            SoundMgr_PlaySE_Positional(g_hammerPoses[self->variant][0].se, self->position, 0);
        }
    }
    if (w->grow < 1.0f) {
        ItemTracker_SetTrackPhase(self, 1);
    } else {
        ItemTracker_SetTrackPhase(self, 0);
    }
    switch (w->release) {
    case 0:
        self->sprite.alpha += 0.1f;
        if (1.0f < self->sprite.alpha) {
            self->sprite.alpha = 1.0f;
        }
        break;
    case 1:
        if (Item_FadeStep(self, 0.02f)) {
            self->sprite.alpha = 0.0f;
            done = 1;
        }
        break;
    case 2:
        done = 1;
        break;
    }
    if (done) {
        if (self->kind == ITEM_DENGEKI_STICK) {
            if (w->trail != 0) {
                w->trail->finished = 1;
            }
            w->trail = 0;
            if (w->seCh >= 0) {
                SoundMgr_StopSE_OrSpecial(SE_ELECTRIC_LOOP, w->seCh);
                w->seCh = -1;
            }
        }
        ItemTracker_ReleaseLock(self);
        Item_Dispose(self);
        return;
    }
    if (w->fired != 0) {
        w->grow = 0.0f;
        if (self->kind == ITEM_BIYOYON_PUNCH) {
            SoundMgr_PlaySE_Positional(SE_BIYOYON_PUNCH, self->position, 0);
            w->timers[0] = 0;
        } else if (self->kind != ITEM_PIKOPIKO_HAMMER && self->kind != ITEM_PIKOPIKO_HAMMER_W) {
            SoundMgr_PlaySE_Positional(SE_HAMMER_HIT, self->position, 0);
        }
        w->fired = 0;
    }
    if (self->kind == ITEM_BIYOYON_PUNCH) {
        if (w->timers[0] == 0) {
            w->grow += 0.05f;
        }
    } else {
        w->grow += 1.0f / 22.0f;
    }
    if (1.0f < w->grow) {
        w->grow = 1.0f;
    }
    if (w->grow < 1.0f) {
        self->sprite.animated = 1;
    } else Item_HideInFirstPerson(self, w->driver);
    self->scale =
        g_hammerPoses[self->variant][0].scale * w->driver->GetItemSizeFactor() * w->driver->GetHeldItemScale();
    if (w->grow < 1.0f) {
        self->scale *= (1.0f + sinf(DEG_TO_RAD(180.0f) * w->grow));
    }
    Vec3_Lerp(&lp, g_hammerPoses[self->variant][1].pos, g_hammerPoses[self->variant][0].pos,
              sinf(DEG_TO_RAD(180.0f) * w->grow));
    if (w->driver->chara == CHARA_MAMETCH && self->kind == ITEM_DENGEKI_STICK) {
        Vec3_Lerp(&lp, g_mametchStickOffsets[1], g_mametchStickOffsets[0], sinf(DEG_TO_RAD(180.0f) * w->grow));
    }
    rot.x = DEG_TO_RAD(g_hammerPoses[self->variant][0].rot.x);
    rot.y = DEG_TO_RAD(g_hammerPoses[self->variant][0].rot.y);
    rot.z = DEG_TO_RAD(g_hammerPoses[self->variant][0].rot.z);
    self->sprite.BuildJoint12EulerTransform(w->driver, lp, rot, self->scale);
    Mtx44_GetTranslation_RowMajor(&self->position, self->sprite.matrix);
    if (self->kind == ITEM_BIYOYON_PUNCH) {
        self->sprite.SetAnim(1, 20.0f * w->grow);
        self->sprite.SetSpeed(0.0f);
    }
    if (self->kind == ITEM_DENGEKI_STICK) {
        if (self->sprite.animated) {
            w->trail->DengekiStickGlow_FollowItem(self->sprite.matrix, self->sprite.alpha);
        } else {
            w->trail->DengekiStickGlow_FollowItem(self->sprite.matrix, 0.0f);
        }
        if (w->driver->localPlayer != 0) {
            if (w->seCh < 0) {
                w->seCh = SoundMgr_FindFreeSEChannel(SE_ELECTRIC_LOOP);
                if (w->seCh >= 0) {
                    SoundMgr_PlaySE_Positional(SE_ELECTRIC_LOOP, self->position, w->seCh);
                }
            } else {
                SoundMgr_PlaySE_WithChannel(SE_ELECTRIC_LOOP, self->position, w->seCh);
            }
        }
    }
    ItemObject_TickTimers(w->timers);
}

/* The food items (ITEM_CAKE..ITEM_PRINCESS_DRINK). Each kind is held either
 * by the character's hand or by the kart's hand joint (KARTJOINT_HAND) with a
 * per-kind offset/rotation, scaled by the driver's boost bonus, and drives a
 * child effect until the release flag is set (ITEM_NIKU and
 * ITEM_PRINCESS_DRINK play an SE when dropped). */
void Item_Tick_Food(ItemObject *self) {
    HeldPropWork *w = (HeldPropWork *)self->work;
    float m[4][4];
    Vec ofs;
    Vec rot;
    Vec rot2;
    Vec v;
    float k;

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
        self->sprite.SetMatrixSourceEnabled(1);
        self->sprite.alpha = 0.0f;
        switch (self->kind) {
        case ITEM_POWER_ESA:
        case ITEM_STAR_BANANA:
        case ITEM_PRINCESS_DRINK:
            w->fx = DrawEffect_SpawnDirect(Effect_MutekiRings_Init);
            break;
        case ITEM_CAKE:
        case ITEM_NINNIKU:
        case ITEM_MONSTER_ESA:
        case ITEM_MELON:
        case ITEM_OISII_BANANA:
        case ITEM_NIKU:
            w->fx = DrawEffect_SpawnDirect(Effect_RefreshStandby_Init);
            break;
        }
        self->state = ITEM_STATE_ACTIVE;
    case ITEM_STATE_ACTIVE:
        break;
    }

    if (w->release) {
        switch (self->kind) {
        case ITEM_OISII_BANANA:
            break;
        case ITEM_NIKU:
            SoundMgr_PlaySE_Positional(SE_NIKU, self->position, 0);
            break;
        case ITEM_PRINCESS_DRINK:
            SoundMgr_PlaySE_Positional(SE_PRINCESS_DRINK, self->position, 0);
            break;
        }
        if (w->fx != 0) {
            w->fx->finished = 1;
        }
        w->fx = 0;
        Item_Dispose(self);
        return;
    }
    self->sprite.alpha += 0.1f;
    if (1.0f < self->sprite.alpha) {
        self->sprite.alpha = 1.0f;
    }
    self->scale =
        g_handheldItemPoses[self->variant].scale * w->driver->GetItemSizeFactor() * w->driver->GetHeldItemScale();
    if (g_handheldItemPoses[self->variant].onKart) {
        Mtx44_GetTranslation_RowMajor(&self->position, KartDriver_GetJointByIdx(w->driver, KARTJOINT_HAND));
        Vec3_Copy(&ofs, &g_handheldItemPoses[self->variant].ofs);
        rot.x = DEG_TO_RAD(g_handheldItemPoses[self->variant].rot.x);
        rot.y = DEG_TO_RAD(g_handheldItemPoses[self->variant].rot.y);
        rot.z = DEG_TO_RAD(g_handheldItemPoses[self->variant].rot.z);
        self->sprite.BuildJoint12EulerTransform(w->driver, ofs, rot, self->scale);
    } else {
        rot2.x = DEG_TO_RAD(g_handheldItemPoses[self->variant].rot.x);
        rot2.y = DEG_TO_RAD(g_handheldItemPoses[self->variant].rot.y);
        rot2.z = DEG_TO_RAD(g_handheldItemPoses[self->variant].rot.z);
        self->HoldInHand(g_handheldItemPoses[self->variant].ofs, rot2, 0,
                                       g_handheldItemPoses[self->variant].scale);
    }
    Item_HideInFirstPerson(self, w->driver);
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
        Mtx_TransposeToMtx44(m, self->sprite.matrix);
        Mtx44_TransformVec3(&v, m, v);
        break;
    }
    k = self->scale * g_foodEffectAnchors[self->variant].scale;
    switch (self->kind) {
    case ITEM_POWER_ESA:
    case ITEM_STAR_BANANA:
    case ITEM_PRINCESS_DRINK:
        if (self->sprite.animated) {
            w->fx->MutekiRings_FollowItem(v, k, self->sprite.alpha);
        } else {
            w->fx->MutekiRings_FollowItem(v, k, 0.0f);
        }
        break;
    case ITEM_CAKE:
    case ITEM_NINNIKU:
    case ITEM_MONSTER_ESA:
    case ITEM_MELON:
    case ITEM_OISII_BANANA:
    case ITEM_NIKU:
        if (self->sprite.animated) {
            w->fx->RefreshStandby_FollowItem(v, k, self->sprite.alpha);
        } else {
            w->fx->RefreshStandby_FollowItem(v, k, 0.0f);
        }
        break;
    }
    ItemObject_TickTimers(w->timers);
}

/* The mushrooms (ITEM_MIRACLE_KINOKO..ITEM_HEAVY_KINOKO) held by the
 * character until the release flag is set. ITEM_KYODAIKA_KINOKO pulses its
 * scale along per-axis keyframe curves, ITEM_NURUNURU_KINOKO keeps a second
 * sprite nudged toward the camera, ITEM_TOUMEI_KINOKO flickers, and the
 * others drive a child effect from a named joint. */
void Item_Tick_Mushroom(ItemObject *self) {
    HeldPropWork *w = (HeldPropWork *)self->work;
    float m[4][4];
    float sm[4][4];
    float tm[4][4];
    Vec s;
    Vec v;
    Vec itemCenter;
    Vec f01Center;
    Vec d;
    PulseKey *k;
    float *out;

    switch (self->state) {
    case ITEM_STATE_SPAWN:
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
        self->sprite.SetMatrixSourceEnabled(1);
        self->sprite.alpha = 0.0f;
        w->u14.fade = 0.0f;
        w->phase = 0.0f;
        Mtx44_GetTranslation_RowMajor(&self->position, KartDriver_GetJointByIdx(w->driver, KARTJOINT_HAND));
        switch (self->kind) {
        case ITEM_MIRACLE_KINOKO:
            w->fx = DrawEffect_SpawnDirect(Effect_MutekiRings_Init);
            break;
        case ITEM_DASH_KINOKO:
            break;
        case ITEM_GENKI_KINOKO:
            self->sprite.SetAnim(3, 0.0f);
            w->fx = DrawEffect_SpawnDirect(Effect_RefreshStandby_Init);
            break;
        case ITEM_KYODAIKA_KINOKO:
            break;
        case ITEM_KYUUSYUU_KINOKO:
            w->fx = DrawEffect_SpawnDirect(Effect_Kyuusyuu_Init);
            break;
        case ITEM_NURUNURU_KINOKO:
            self->sprite.SetJointVisibilityByName("item_a_nuru_k_joint", JOBJ_HIDDEN, 0);
            self->sprite.SetJointVisibilityByName("item_b_nuru_effect_joint", JOBJ_HIDDEN, 1);
            w->child = ItemObject_AllocFromPool(Item_Tick_Null);
            if (w->child != 0) {
                w->child->sprite.Init(ITEMMODEL_IT_F_03_NURU_KINOKO);
                w->child->sprite.SetTranslateDxDy(0.0f, -(1.0f / 120.0f));
                w->child->sprite.SetJointVisibilityByName("item_a_nuru_k_joint", JOBJ_HIDDEN, 1);
                w->child->sprite.SetJointVisibilityByName("item_b_nuru_effect_joint", JOBJ_HIDDEN, 0);
                w->child->sprite.SetMatrixSourceEnabled(1);
            }
            break;
        }
        w->timers[0] = 0;
        Item_SetState(self, ITEM_STATE_ACTIVE);
    case ITEM_STATE_ACTIVE:
        break;
    }

    if (w->release) {
        Item_FreeAndClear(&w->child);
        if (w->fx != 0) {
            w->fx->finished = 1;
        }
        w->fx = 0;
        Item_Dispose(self);
        return;
    }
    if (self->kind == ITEM_MIRACLE_KINOKO) {
        Item_BuildLocalTransformFromHandJoint(1.0f, DEG_TO_RAD(165.0f), 1.0f, self, 0);
    } else {
        Item_BuildLocalTransformFromHandJoint(0.0f, DEG_TO_RAD(165.0f), 1.0f, self, 0);
    }
    if (self->kind == ITEM_KYODAIKA_KINOKO) {
        PulseTable tbl = s_pulseTable;
        k = tbl.axis;
        out = &s.x;
        for (int i = 0; i < 3; i++) {
            if (w->phase <= k->t[0]) {
                *out = k->v[1];
            } else if (k->t[8] <= w->phase) {
                *out = k->v[8];
            } else {
                for (int j = 0; j < 8; j++) {
                    if (k->t[j] <= w->phase && w->phase < k->t[j + 1]) {
                        *out = (w->phase - k->t[j]) * ((k->v[j + 1] - k->v[j]) / (k->t[j + 1] - k->t[j])) +
                               k->v[j];
                    }
                }
            }
            *out = 0.5f * *out + 0.5f;
            k++;
            out++;
        }
        Mtx_TransposeToMtx44(m, self->sprite.matrix);
        Matrix4_Identity(sm);
        Mtx44_Scale_PerAxis(sm, sm, s.x, s.y, s.z);
        Matrix4_Multiply(m, sm, m);
        Mtx_TransposeFromMtx44(self->sprite.matrix, m);
        w->phase += 1.0f;
        if (101.0f <= w->phase) {
            w->phase = 101.0f;
        }
    }
    self->sprite.TickAnim();
    w->u14.fade += 0.1f;
    if (1.0f < w->u14.fade) {
        w->u14.fade = 1.0f;
    }
    self->sprite.alpha = w->u14.fade;
    Item_HideInFirstPerson(self, w->driver);
    switch (self->kind) {
    case ITEM_MIRACLE_KINOKO:
        if (w->fx != 0) {
            JointByName_GetWorldPosition(&v, &self->sprite, "it_q_00_center_joint");
            if (self->sprite.animated) {
                w->fx->MutekiRings_FollowItem(v, 2.0f * self->scale, self->sprite.alpha);
            } else {
                w->fx->MutekiRings_FollowItem(v, 2.0f * self->scale, 0.0f);
            }
        }
        break;
    case ITEM_GENKI_KINOKO:
        if (w->fx != 0) {
            JointByName_GetWorldPosition(&itemCenter, &self->sprite, "item_center_joint");
            if (self->sprite.animated) {
                w->fx->RefreshStandby_FollowItem(itemCenter, 2.5f * self->scale, self->sprite.alpha);
            } else {
                w->fx->RefreshStandby_FollowItem(itemCenter, 2.5f * self->scale, 0.0f);
            }
        }
        break;
    case ITEM_KYUUSYUU_KINOKO:
        if (w->fx != 0) {
            JointByName_GetWorldPosition(&f01Center, &self->sprite, "it_f_01_center_joint");
            if (self->sprite.animated) {
                w->fx->Kyuusyuu_FollowItem(f01Center, 0.7f * self->scale, self->sprite.alpha);
            } else {
                w->fx->Kyuusyuu_FollowItem(f01Center, 0.7f * self->scale, 0.0f);
            }
        }
        break;
    case ITEM_NURUNURU_KINOKO:
        if (w->child != 0) {
            Mtx_Copy(w->child->sprite.matrix, self->sprite.matrix);
            Vec3_Copy(&w->child->position, &self->position);
            Vec3_Copy(&w->child->rotation, &self->rotation);
            w->child->scale = self->scale;
            if (self->sprite.animated) {
                w->child->sprite.alpha = self->sprite.alpha;
            } else {
                w->child->sprite.alpha = 0.0f;
            }
            Vec3_Subtract_DestFirst(&d, &g_drawEffectCamera.eye, &w->child->position);
            Vec3_SetLength(&d, &d, 0.1f);
            Mtx_TransposeToMtx44(tm, w->child->sprite.matrix);
            Mtx44_Translate(tm, tm, d);
            Mtx_TransposeFromMtx44(w->child->sprite.matrix, tm);
        }
        if (w->timers[0] == 0) {
            w->timers[0] = 60;
        }
        break;
    case ITEM_TOUMEI_KINOKO:
        w->phase = Angle_Wrap(DEG_TO_RAD(2.0f) + w->phase);
        self->sprite.alpha *= 0.2f * sinf(w->phase) + 0.6f;
        break;
    }
    ItemObject_TickTimers(w->timers);
}

/* The kart bodies and gear (ITEM_WARIO_CAR..ITEM_HANSYA_SHIELD). The item
 * stays in the character's hand with a per-kind offset/rotation
 * (ITEM_REIKONKA spins) until the release flag is set, and a child effect
 * follows it each frame. */
void Item_Tick_KartGear(ItemObject *self) {
    HeldPropWork *w = (HeldPropWork *)self->work;
    float m[4][4];
    Vec rot;
    Vec v;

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
        self->sprite.SetMatrixSourceEnabled(1);
        self->sprite.alpha = 0.0f;
        w->u14.spin = 0.0f;
        switch (self->kind) {
        case ITEM_WARIO_CAR:
        case ITEM_SHELL_BODY:
        case ITEM_TAMAGO_BODY:
            w->fx = DrawEffect_SpawnDirect(Effect_MutekiRings_Init);
            break;
        case ITEM_REIKONKA:
            break;
        case ITEM_SHIELD:
        case ITEM_HANSYA_SHIELD:
            w->fx = DrawEffect_SpawnDirect(Effect_ShieldSphere_Init);
            if (w->fx != 0 && self->kind == ITEM_HANSYA_SHIELD) {
                w->fx->variant = 1;
            }
            break;
        }
        self->state = ITEM_STATE_ACTIVE;
    case ITEM_STATE_ACTIVE:
        break;
    }

    if (w->release) {
        if (w->fx != 0) {
            w->fx->finished = 1;
        }
        w->fx = 0;
        Item_Dispose(self);
        return;
    }
    self->sprite.alpha += 0.1f;
    if (1.0f < self->sprite.alpha) {
        self->sprite.alpha = 1.0f;
    }
    rot.x = DEG_TO_RAD(g_kartGearPoses[self->variant].rot.x);
    rot.y = DEG_TO_RAD(g_kartGearPoses[self->variant].rot.y);
    rot.z = DEG_TO_RAD(g_kartGearPoses[self->variant].rot.z);
    if (self->kind == ITEM_REIKONKA) {
        w->u14.spin = Angle_Wrap(DEG_TO_RAD(5.0f) + w->u14.spin);
        rot.y = Angle_Wrap(rot.y + w->u14.spin);
    }
    self->HoldInHand(g_kartGearPoses[self->variant].ofs, rot, 0,
                                   g_kartGearPoses[self->variant].scale);
    Item_HideInFirstPerson(self, w->driver);
    self->sprite.TickAnim();
    Mtx_TransposeToMtx44(m, self->sprite.matrix);
    if (w->fx != 0) {
        switch (self->kind) {
        case ITEM_WARIO_CAR:
            Vec3_Set(&v, 0.0f, 1.0f, 0.0f);
            Mtx44_TransformVec3(&v, m, v);
            if (self->sprite.animated) {
                w->fx->MutekiRings_FollowItem(v, 2.0f * self->scale, self->sprite.alpha);
            } else {
                w->fx->MutekiRings_FollowItem(v, 2.0f * self->scale, 0.0f);
            }
            break;
        case ITEM_SHELL_BODY:
            if (self->sprite.animated) {
                w->fx->MutekiRings_FollowItem(self->position, 2.6f * self->scale,
                                                     self->sprite.alpha);
            } else {
                w->fx->MutekiRings_FollowItem(self->position, 2.6f * self->scale, 0.0f);
            }
            break;
        case ITEM_TAMAGO_BODY:
            Vec3_Set(&v, 0.0f, 4.0f, 0.0f);
            Mtx44_TransformVec3(&v, m, v);
            if (self->sprite.animated) {
                w->fx->MutekiRings_FollowItem(v, 1.1f * (4.0f * self->scale),
                                                     self->sprite.alpha);
            } else {
                w->fx->MutekiRings_FollowItem(v, 1.1f * (4.0f * self->scale), 0.0f);
            }
            break;
        case ITEM_SHIELD:
        case ITEM_HANSYA_SHIELD:
            if (self->sprite.animated) {
                w->fx->ShieldSphere_FollowItem(self->position, 1.3 * self->scale, self->sprite.alpha);
            } else {
                w->fx->ShieldSphere_FollowItem(self->position, 1.3 * self->scale, 0.0f);
            }
            break;
        }
    }
}

/* ITEM_STAR..ITEM_USO_ALARM (star, the two special coins, fairy, monster
 * shield, fake alarm). Holds the item in the character's hand with a
 * per-kind offset and rotation, launches or drops it on the hold flag, then
 * runs the kind's own tick. A child effect follows the item each frame. */
void Item_Tick_Powerup(ItemObject *self) {
    float inv[4][4];
    float m[4][4];
    float jm[4][4];
    Vec ofs;
    Vec rot;
    Vec v;
    HandheldItemWork *sub = (HandheldItemWork *)self->work;

    switch (self->state) {
    case ITEM_STATE_SPAWN:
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
        sub->applyTransform = 1;
        sub->u14.angle = 0.0f;
        switch (self->kind) {
        case ITEM_STAR:
            sub->fx = DrawEffect_SpawnDirect(Effect_MutekiRings_Init);
            break;
        case ITEM_SPECIAL_COIN_L:
        case ITEM_SPECIAL_COIN_M:
            sub->fx = DrawEffect_SpawnDirect(Effect_RefreshStandby_Init);
            break;
        case ITEM_FAIRY:
            self->sprite.SetAnim(0, 0.0f);
            sub->fx = DrawEffect_SpawnDirect(Effect_RefreshStandby_Init);
            break;
        case ITEM_MONSTER_SHIELD:
            self->sprite.SetJointVisibilityByName("itrm_pink_joint", JOBJ_HIDDEN, 1);
            self->sprite.SetJointVisibilityByName("itrm_orange_joint", JOBJ_HIDDEN, 0);
            self->sprite.SetJointVisibilityByName("itrm_mizuiro_joint", JOBJ_HIDDEN, 1);
            sub->fx = DrawEffect_SpawnDirect(Effect_MutekiRings_Init);
            break;
        case ITEM_USO_ALARM:
            self->sprite.SetAnim(0, 0.0f);
            break;
        }
        self->sprite.SetMatrixSourceEnabled(1);
        self->state = ITEM_STATE_ACTIVE;
    case ITEM_STATE_ACTIVE:
        self->sprite.alpha += 0.1f;
        if (1.0f < self->sprite.alpha) {
            self->sprite.alpha = 1.0f;
        }
        Vec3_Copy(&ofs, &g_powerupPoses[self->variant].ofs);
        rot.x = DEG_TO_RAD(g_powerupPoses[self->variant].rot.x);
        rot.y = DEG_TO_RAD(g_powerupPoses[self->variant].rot.y);
        rot.z = DEG_TO_RAD(g_powerupPoses[self->variant].rot.z);
        if (self->kind == ITEM_STAR || self->kind == ITEM_SPECIAL_COIN_L ||
            self->kind == ITEM_SPECIAL_COIN_M) {
            sub->u14.angle = Angle_Wrap(DEG_TO_RAD(5.0f) + sub->u14.angle);
            rot.y = Angle_Wrap(rot.y + sub->u14.angle);
            ofs.y += (1.0f + sinf(sub->u14.angle)) / 2.0f;
        }
        self->HoldInHand(ofs, rot, 0, g_powerupPoses[self->variant].scale);
        Item_HideInFirstPerson(self, sub->driver);
        switch (sub->launch) {
        case ITEM_LAUNCH_RELEASE:
            sub->launch = 0;
            self->sprite.SetMatrixSourceEnabled(0);
            if (sub->fx != 0) {
                sub->fx->finished = 1;
            }
            sub->fx = 0;
            self->sprite.alpha = 1.0f;
            if (sub->driver != 0) {
                Mtx_TransposeToMtx44(inv, sub->driver->GetKartRootMtx());
                Mtx44_Inverse_GaussJordan(inv, inv);
                Mtx44_TransformVec3(&sub->offset, inv, self->position);
            }
            Item_SetState(self, ITEM_STATE_REACT);
            break;
        case ITEM_LAUNCH_DISCARD:
            sub->launch = 0;
            if (sub->fx != 0) {
                sub->fx->finished = 1;
            }
            sub->fx = 0;
            Item_SetState(self, ITEM_STATE_DONE);
            return;
        }
        break;
    case ITEM_STATE_REACT:
        switch (self->kind) {
        case ITEM_STAR:
            ItemObject_Tick_Star(self, sub);
            break;
        case ITEM_SPECIAL_COIN_L:
            SpinDrop_Tick(self, sub);
            break;
        case ITEM_SPECIAL_COIN_M:
            SpinDrop_Tick(self, sub);
            break;
        case ITEM_FAIRY:
            ItemObject_Tick_Fairy(self, sub);
            break;
        case ITEM_MONSTER_SHIELD:
            ItemObject_Tick_MonsterShield(self, sub);
            break;
        case ITEM_USO_ALARM:
            ItemObject_Tick_UsoAlarm(self, sub);
            break;
        }
        break;
    case ITEM_STATE_DONE:
        Item_Dispose(self);
        return;
    }

    if (sub->applyTransform != 0) {
        self->sprite.SetTransform(self->position, self->rotation, self->scale);
    }
    self->sprite.TickAnim();
    Mtx_TransposeToMtx44(m, self->sprite.matrix);
    if (sub->fx != 0) {
        switch (self->kind) {
        case ITEM_STAR:
            Vec3_Set(&v, 0.0f, 2.5f, 0.0f);
            Mtx44_TransformVec3(&v, m, v);
            if (self->sprite.animated) {
                sub->fx->MutekiRings_FollowItem(v, 2.0f * self->scale, self->sprite.alpha);
            } else {
                sub->fx->MutekiRings_FollowItem(v, 2.0f * self->scale, 0.0f);
            }
            break;
        case ITEM_SPECIAL_COIN_L:
        case ITEM_SPECIAL_COIN_M:
            Vec3_Set(&v, 0.0f, 2.5f, 0.0f);
            Mtx44_TransformVec3(&v, m, v);
            if (self->sprite.animated) {
                sub->fx->RefreshStandby_FollowItem(v, 2.5f * self->scale, self->sprite.alpha);
            } else {
                sub->fx->RefreshStandby_FollowItem(v, 2.5f * self->scale, 0.0f);
            }
            break;
        case ITEM_FAIRY:
            Vec3_Set(&v, 0.0f, 1.5f, 0.0f);
            Mtx44_TransformVec3(&v, m, v);
            if (self->sprite.animated) {
                sub->fx->RefreshStandby_FollowItem(v, 1.3f * self->scale, self->sprite.alpha);
            } else {
                sub->fx->RefreshStandby_FollowItem(v, 1.3f * self->scale, 0.0f);
            }
            break;
        case ITEM_MONSTER_SHIELD:
            Vec3_Set(&v, 0.0f, 1.0f, 0.0f);
            Mtx44_TransformVec3(&v, m, v);
            if (self->sprite.animated) {
                sub->fx->MutekiRings_FollowItem(v, self->scale, self->sprite.alpha);
            } else {
                sub->fx->MutekiRings_FollowItem(v, self->scale, 0.0f);
            }
            break;
        case ITEM_USO_ALARM:
            JointByName_GetMatrix4x4Transposed(jm, &self->sprite, "item_light_joint");
            if (self->sprite.animated) {
                sub->fx->UsoAlarmLights_FollowItem(jm, self->sprite.alpha);
            } else {
                sub->fx->UsoAlarmLights_FollowItem(jm, 0.0f);
            }
            break;
        }
    }
    ItemObject_TickTimers(sub->timers);
}

/* The star (ITEM_STAR) once released. Falls with decaying speed, follows the
 * owner kart's root matrix, and drops an orbit spark every 5 frames. */
void ItemObject_Tick_Star(ItemObject *self, HandheldItemWork *work) {
    float m[4][4];

    switch (self->step) {
    case ITEM_STEP_SETUP:
        work->u14.speed = 2.0f;
        work->timers[0] = 0x14;
        work->timers[1] = 0;
        self->step++;
    case ITEM_STEP_RUN:
        break;
    }

    if (work->timers[0] == 0) {
        self->sprite.alpha -= 0.1f;
        if (self->sprite.alpha < 0.0f) {
            self->sprite.animated = 0;
            Item_SetState(self, ITEM_STATE_DONE);
            return;
        }
    }

    work->u14.speed -= 0.5f;
    if (work->u14.speed < 0.0f) {
        work->u14.speed = 0.0f;
    }
    work->offset.y += work->u14.speed;
    self->rotation.y = Angle_Wrap(DEG_TO_RAD(20.0f) + self->rotation.y);

    if (work->driver != 0) {
        Mtx_TransposeToMtx44(m, work->driver->GetKartRootMtx());
        Mtx44_TransformVec3(&self->position, m, work->offset);
    }

    if (work->driver->IsFirstPersonViewer()) {
        self->sprite.animated = 0;
    } else {
        self->sprite.animated = 1;
    }

    if (work->timers[1] == 0) {
        DrawEffect *spark = DrawEffect_SpawnDirect(Effect_KartOrbitSpark_Update);
        if (spark != 0) {
            Vec3_Copy(&spark->pos, &self->position);
            spark->work.driver = work->driver;
        }
        work->timers[1] = 5;
    }
}

/* With the coin sound, spins up off the kart (rising more slowly each frame),
 * then fades out; kept at its offset from the kart. */
static void SpinDrop_Tick(ItemObject *self, HandheldItemWork *sub) {
    float root[4][4];

    switch (self->step) {
    case ITEM_STEP_SETUP:
        sub->u14.angle = 2.0f;
        SoundMgr_PlaySE_Positional(SE_COIN, self->position, 0);
        self->step++;
    case ITEM_STEP_RUN:
        break;
    }
    sub->u14.angle -= 0.2f;
    if (sub->u14.angle < 0.0f) {
        if (Item_FadeStep(self, 0.1f)) {
            Item_Finish(self);
            return;
        }
    }
    sub->offset.y += sub->u14.angle;
    self->rotation.y = Angle_Wrap(DEG_TO_RAD(20.0f) + self->rotation.y);
    if (sub->driver != 0) {
        Mtx_TransposeToMtx44(root, sub->driver->GetKartRootMtx());
        Mtx44_TransformVec3(&self->position, root, sub->offset);
    }
    Item_HideInFirstPerson(self, sub->driver);
}

/* The fairy's steps (0 is ITEM_STEP_SETUP). */
enum FairyStep {
    FAIRY_SPIRAL_OUT = 1, /* first turn */
    FAIRY_SPIRAL_IN = 2,  /* second turn */
    FAIRY_FADE_OUT = 3
};

/* The fairy (ITEM_FAIRY) once released circles the kart for two turns,
 * spiralling outward and then back in, with a bob that dips on both turns and
 * rises as it fades out. It leaves an orbit spark every other frame. */
void ItemObject_Tick_Fairy(ItemObject *self, HandheldItemWork *sub) {
    float root[4][4];
    Vec v;

    switch (self->step) {
    case ITEM_STEP_SETUP:
        Item_StartSpriteAnim(self, 1);
        sub->u14.angle = 0.0f;
        sub->timers[0] = 0;
        self->step++;
    case FAIRY_SPIRAL_OUT:
        if (DEG_TO_RAD(360.0f) < sub->u14.angle) {
            sub->u14.angle -= DEG_TO_RAD(360.0f);
            self->step++;
        }
        break;
    case FAIRY_SPIRAL_IN:
        if (DEG_TO_RAD(360.0f) < sub->u14.angle) {
            self->step++;
        }
        break;
    case FAIRY_FADE_OUT:
        if (Item_FadeStep(self, 0.1f)) {
            Item_Finish(self);
            return;
        }
        break;
    }

    sub->offset.y += 0.15f;
    float h = Vec3_HorizontalMagnitude(&sub->offset);
    Vec3_ScaleXZ(&sub->offset, &sub->offset, 1.0f / h);
    {
        if (self->step == FAIRY_SPIRAL_OUT) {
            h += 0.15f;
        } else {
            h -= 0.1f;
        }
        Vec *p = &sub->offset;
        Vec3_ScaleXZ(p, p, h);
    }
    Vec2_RotateY(&sub->offset, &sub->offset, DEG_TO_RAD(10.0f));
    sub->u14.angle += DEG_TO_RAD(10.0f);
    if (sub->driver != 0) {
        Vec3_Copy(&v, &sub->offset);
        if (self->step != FAIRY_FADE_OUT) {
            v.y += -10.0f * (Math_FAbs(Angle_Wrap(sub->u14.angle)) / DEG_TO_RAD(180.0f));
        } else {
            v.y += 5.0f * (Math_FAbs(Angle_Wrap(sub->u14.angle)) / DEG_TO_RAD(180.0f));
        }
        Mtx_TransposeToMtx44(root, sub->driver->GetKartRootMtx());
        Mtx44_TransformVec3(&self->position, root, v);
    }
    if (sub->driver != 0) {
        Mtx_TransposeToMtx44(root, sub->driver->GetKartRootMtx());
        self->rotation.y = AngleStepTowards_Shortest(
            self->rotation.y,
            Angle_Wrap(DEG_TO_RAD(90.0f) + (sub->u14.angle + Mtx44_GetYawOfPosZ(root))), DEG_TO_RAD(90.0f));
    }
    if (sub->timers[0] == 0) {
        DrawEffect *e = DrawEffect_SpawnDirect(Effect_KartOrbitSpark_Update);
        if (e != 0) {
            Vec3_Copy(&e->pos, &self->position);
            e->work.driver = sub->driver;
        }
        sub->timers[0] = 2;
    }
    Item_HideInFirstPerson(self, sub->driver);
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
void ItemObject_Tick_MonsterShield(ItemObject *self, HandheldItemWork *w) {
    float u;
    float t;

    switch (self->step) {
    default:
        break;
    case MSHIELD_GHOSTS_OUT: /* Children have been spawned; continue the orbit below. */
        break;
    case ITEM_STEP_SETUP:
        w->u14.angle = DEG_TO_RAD(360.0f) - Vec3_ToYaw(&w->offset);
        w->angleStart = w->u14.angle;
        SoundMgr_PlaySE_Positional(SE_MONSTER_SHIELD, self->position, 0);
        self->step++;
    case MSHIELD_HALF_TURN:
        if (w->u14.angle < DEG_TO_RAD(180.0f)) {
            for (int i = 0; i < 3; i++) {
                ItemObject *child = ItemObject_AllocFromPool(ItemObject_Tick_MonsterShieldGhost);
                if (child != 0) {
                    child->variant = (unsigned char)i;
                    child->common.driver = w->driver;
                }
            }
            self->step++;
        }
        break;
    }

    Vec2_RotateY(&w->offset, &w->offset, DEG_TO_RAD(12.0f));
    w->u14.angle -= DEG_TO_RAD(12.0f);
    if (w->u14.angle < 0.0f) {
        self->sprite.animated = 0;
        Item_SetState(self, ITEM_STATE_DONE);
        return;
    }
    self->sprite.alpha = w->u14.angle / DEG_TO_RAD(180.0f);
    if (self->sprite.alpha < 0.0f) {
        self->sprite.alpha = 0.0f;
    }
    {
        float span = w->angleStart - DEG_TO_RAD(180.0f);
        t = (span - (w->u14.angle - DEG_TO_RAD(180.0f))) / span;
    }
    if (1.0f < t) {
        t = 1.0f;
    }
    {
        float radius = 5.0f * w->driver->GetItemSizeFactor();
        float len = Vec3_HorizontalMagnitude(&w->offset);
        Vec3_ScaleXZ(&w->offset, &w->offset, 1.0f / len);
        u = 1.0f - t;
        Vec3_ScaleXZ(&w->offset, &w->offset, radius * t + len * u);
        radius = 3.0f * w->driver->GetItemSizeFactor();
        w->offset.y = radius * t + w->offset.y * u;
    }
    if (w->driver != 0) {
        float m[4][4];
        Mtx_TransposeToMtx44(m, w->driver->GetKartRootMtx());
        Mtx44_TransformVec3(&self->position, m, w->offset);
    }
    if (w->driver != 0) {
        self->rotation.y =
            Angle_Wrap(DEG_TO_RAD(180.0f) + Mtx_GetYawOfPosZ(w->driver->GetKartRootMtx()));
    }
    Item_HideInFirstPerson(self, w->driver);
}

/* One of the three ghosts of the monster shield (ITEM_MONSTER_SHIELD)
 * orbiting a kart. The variant picks the ghost: it shows only that ghost's
 * joint (pink, orange or light blue) and offsets the orbit start by 120
 * degrees per slot. It circles the kart, faces it, and fades out once the
 * driver's ITEMFX_INVINCIBLE drops or its 600-frame life ends. */
void ItemObject_Tick_MonsterShieldGhost(ItemObject *self) {
    HandheldItemWork *w = (HandheldItemWork *)self->work;
    float root[4][4];
    Vec scaled;
    Vec kart;

    switch (self->state) {
    case ITEM_STATE_SPAWN:
        self->sprite.Init(ITEMMODEL_IT_T_00_MONSTER_SHIELD);
        switch (self->variant) {
        case 0:
            self->sprite.SetJointVisibilityByName("itrm_pink_joint", JOBJ_HIDDEN, 0);
            self->sprite.SetJointVisibilityByName("itrm_orange_joint", JOBJ_HIDDEN, 1);
            self->sprite.SetJointVisibilityByName("itrm_mizuiro_joint", JOBJ_HIDDEN, 1);
            break;
        case 1:
            self->sprite.SetJointVisibilityByName("itrm_pink_joint", JOBJ_HIDDEN, 1);
            self->sprite.SetJointVisibilityByName("itrm_orange_joint", JOBJ_HIDDEN, 0);
            self->sprite.SetJointVisibilityByName("itrm_mizuiro_joint", JOBJ_HIDDEN, 1);
            break;
        case 2:
            self->sprite.SetJointVisibilityByName("itrm_pink_joint", JOBJ_HIDDEN, 1);
            self->sprite.SetJointVisibilityByName("itrm_orange_joint", JOBJ_HIDDEN, 1);
            self->sprite.SetJointVisibilityByName("itrm_mizuiro_joint", JOBJ_HIDDEN, 0);
            break;
        }
        self->sprite.alpha = 0.0f;
        Vec3_Set(&w->offset, 0.0f, 3.0f, 5.0f);
        if (self->variant == 1) {
            Vec2_RotateY(&w->offset, &w->offset, DEG_TO_RAD(120.0f));
        }
        if (self->variant == 2) {
            Vec2_RotateY(&w->offset, &w->offset, DEG_TO_RAD(240.0f));
        }
        w->timers[0] = 600;
        self->state = ITEM_STATE_ACTIVE;
    case ITEM_STATE_ACTIVE:
        self->scale = 2.0f * w->driver->GetItemSizeFactor();
        Vec2_RotateY(&w->offset, &w->offset, DEG_TO_RAD(5.0f));
        if (w->driver != 0) {
            Mtx_TransposeToMtx44(root, w->driver->GetKartRootMtx());
            Vec3_Scale(w->driver->GetItemSizeFactor(), &scaled, &w->offset);
            Mtx44_TransformVec3(&self->position, root, scaled);
        }
        if (w->driver != 0) {
            Mtx44_GetTranslation_RowMajor(&kart, w->driver->GetKartRootMtx());
            self->rotation.y = Vec3_HorizontalYawTo(&kart, &self->position);
        }
        if (!(w->driver->itemBus->mask & ITEMFX_INVINCIBLE)) {
            w->timers[0] = 0;
        }
        if (w->timers[0] != 0) {
            self->sprite.alpha += 0.1f;
            if (1.0f < self->sprite.alpha) {
                self->sprite.alpha = 1.0f;
            }
        } else {
            if (Item_FadeStep(self, 0.1f)) {
                self->sprite.animated = 0;
                self->FreeToPool();
                return;
            }
        }
        break;
    }

    Item_HideInFirstPerson(self, w->driver);
    self->sprite.SetTransform(self->position, self->rotation, self->scale);
    ItemObject_TickTimers(w->timers);
}

/* Keep both terms when this general interpolation is inlined at a zero
 * target. */
static float LerpScalar(float a, float b, float t) {
    return a * t + b * (1.0f - t);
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

/* The fake alarm (ITEM_USO_ALARM) once released, attached over the kart. It
 * hits all drivers, then on the trigger flag switches to its second animation
 * for 180 frames with a child effect, and fades out. Its offset eases toward
 * a rest point and its scale pulses along a 4-segment keyframe curve. */
void ItemObject_Tick_UsoAlarm(ItemObject *self, HandheldItemWork *sub) {
    float root[4][4];
    Vec scale;

    switch (self->step) {
    case ITEM_STEP_SETUP:
        sub->u14.angle = 0.0f;
        self->sprite.SetAnim(1, 0.0f);
        self->sprite.SetSpeed(2.0f);
        sub->applyTransform = 0;
        self->PropagateHitToAllDrivers(sub->driver);
        self->step++;
    case USOALARM_RING:
        if (self->sprite.state == SPRITE_ANIM_DONE) {
            sub->timers[0] = 180;
            Item_StartSpriteAnim(self, 2);
            sub->applyTransform = 1;
            sub->fx = DrawEffect_SpawnDirect(Effect_UsoAlarmLights_Init);
            self->step++;
        }
        break;
    case USOALARM_LIGHTS:
        if (sub->timers[0] == 0) {
            self->step++;
        }
        break;
    case USOALARM_FADE_OUT:
        if (Item_FadeStep(self, 0.1f)) {
            if (sub->fx != 0) {
                sub->fx->finished = 1;
            }
            sub->fx = 0;
            self->sprite.animated = 0;
            Item_SetState(self, ITEM_STATE_DONE);
            return;
        }
        break;
    }

    sub->u14.angle = 0.05f;
    if (1.0f < sub->u14.angle) {
        sub->u14.angle = 1.0f;
    }
    Vec3_Lerp(&sub->offset, s_lightAttachmentRestOffset, sub->offset, sub->u14.angle);
    float t = sub->u14.angle;
    self->rotation.x = LerpScalar(0.0f, self->rotation.x, t);
    if (sub->driver != 0) {
        Mtx_TransposeToMtx44(root, sub->driver->GetKartRootMtx());
        Mtx44_TransformVec3(&self->position, root, sub->offset);
    }
    if (sub->applyTransform == 0) {
        self->sprite.SetPositionFromVec(self->position);
        self->sprite.SetRotationQuatFromVec(self->rotation);
        t = 80.0f + self->sprite.frame;
        Vec *sp = &scale;
        Vec_SetUniform(sp, self->scale);
        ScaleCurve *c = &g_lightAttachmentScaleCurve;
        for (int i = 0; i < 4; i++) {
            if (c->t[i] <= t && t <= c->t[i + 1]) {
                const ScaleCurve *key = c;
                float f = (1.0f / (c->t[i + 1] - c->t[i])) * (t - c->t[i]);
                sp->x *= (f * (key->x[i + 1] - key->x[i]) + key->x[i]);
                sp->y *= (f * (key->y[i + 1] - key->y[i]) + key->y[i]);
                sp->z *= (f * (key->z[i + 1] - key->z[i]) + key->z[i]);
            }
        }
        self->sprite.SetScaleXYZ(sp->x, sp->y, sp->z);
    }
    Item_HideInFirstPerson(self, sub->driver);
}

/* The conga's steps, and the sub steps of both. */
enum CongaStep {
    CONGA_IN_HAND = 0,
    CONGA_BEAT = 1 /* the ring over the kart */
};
enum CongaSubStep {
    CONGA_FADE_IN = 0,
    CONGA_FADE_OUT = 1
};

/* The conga (ITEM_CONGA, it_r_05_conga.dat), a drum whose beat hits karts
 * around the holder. CONGA_IN_HAND shows the conga in the character's hand and
 * fades it in, starting its SE once it is triggered. CONGA_BEAT grows the ring
 * over the kart (scaled by the Kinopio boost bonus) and hits drivers in
 * range every 30 frames, then fades out. */
void Item_Tick_Conga(ItemObject *self) {
    HornWork *w = (HornWork *)self->work;
    ItemObject hit;
    float root[4][4];
    float m[4][4];

    switch (self->state) {
    case ITEM_STATE_SPAWN:
        self->sprite.Init(ITEMMODEL_IT_R_05_CONGA);
        self->sprite.SetMatrixSourceEnabled(1);
        self->sprite.alpha = 0.0f;
        w->timers[0] = 0;
        w->sePlaying = 0;
        Item_SetState(self, ITEM_STATE_ACTIVE);
        self->subStep = CONGA_FADE_IN;
    case ITEM_STATE_ACTIVE:
        switch (self->step) {
        case CONGA_IN_HAND:
            switch (self->subStep) {
            case CONGA_FADE_IN:
                self->sprite.alpha += 0.1f;
                if (1.0f < self->sprite.alpha) {
                    self->sprite.alpha = 1.0f;
                }
                if (w->blast | (w->launch == ITEM_LAUNCH_RELEASE)) {
                    if (w->sePlaying == 0) {
                        SoundMgr_PlaySE_Positional(SE_CONGA_LOOP, self->position, 0);
                        w->sePlaying = 1;
                    }
                    self->subStep = CONGA_FADE_OUT;
                }
                break;
            case CONGA_FADE_OUT:
                if (Item_FadeStep(self, 0.1f)) {
                    self->sprite.alpha = 0.0f;
                    if (w->blast != 0) {
                        Item_SetStep(self, CONGA_BEAT);
                    } else {
                        if (w->sePlaying != 0) {
                            SoundMgr_StopSE_OrSpecial(SE_CONGA_LOOP, 0);
                            w->sePlaying = 0;
                        }
                        self->sprite.animated = 0;
                        Item_Dispose(self);
                        return;
                    }
                }
                break;
            }
            self->HoldInHand(s_congaHeldOffset, s_congaHeldRotations, 0, 1.4f);
            break;
        case CONGA_BEAT:
            switch (self->subStep) {
            case CONGA_FADE_IN:
                self->sprite.alpha += 0.1f;
                if (1.0f < self->sprite.alpha) {
                    self->sprite.alpha = 1.0f;
                }
                if (w->timers[0] == 0) {
                    memcpy(&hit, self, sizeof(ItemObject));
                    hit.kind = ITEM_CONGA;
                    hit.sprite.modelIndex = 0x9B; /* no_model */
                    ((HornWork *)hit.work)->aliased = w->aliased;
                    Vec3_Copy(&hit.position, &self->position);
                    hit.scale = 200.0f;
                    hit.PropagateHitToDriversInRadius(w->driver);
                    w->timers[0] = 30;
                }
                if (w->launch) {
                    self->subStep = CONGA_FADE_OUT;
                }
                break;
            case CONGA_FADE_OUT:
                if (Item_FadeStep(self, 0.1f)) {
                    if (w->sePlaying != 0) {
                        SoundMgr_StopSE_OrSpecial(SE_CONGA_LOOP, 0);
                        w->sePlaying = 0;
                    }
                    self->sprite.alpha = 0.0f;
                    self->sprite.animated = 0;
                    Item_Dispose(self);
                    return;
                }
                break;
            }
            self->scale = 1.5f * w->driver->GetHeldItemScale();
            Mtx_TransposeToMtx44(root, w->driver->GetKartRootMtx());
            Matrix4_Identity(m);
            Matrix4_PreMultiplyRotY(DEG_TO_RAD(180.0f), m, m);
            Matrix4_PreMultiplyTranslation(0.0f, 8.0f, -8.0f, m, m);
            Matrix4_Multiply(root, m, root);
            Matrix4_Identity(m);
            Mtx44_Scale_Uniform(self->scale, m, m);
            Matrix4_Multiply(root, m, root);
            Mtx_TransposeFromMtx44(self->sprite.matrix, root);
            Mtx44_GetTranslation_RowMajor(&self->position, self->sprite.matrix);
            break;
        }
        if (w->launch == ITEM_LAUNCH_DISCARD) {
            w->launch = 0;
            if (w->sePlaying != 0) {
                SoundMgr_StopSE_OrSpecial(SE_CONGA_LOOP, 0);
                w->sePlaying = 0;
            }
            self->sprite.animated = 0;
            Item_Dispose(self);
            return;
        }
        break;
    }

    Item_HideInFirstPerson(self, w->driver);
    for (int i = 0; i < 4; i++) {
        ItemObject_TickTimer(&w->timers[i]);
    }
}

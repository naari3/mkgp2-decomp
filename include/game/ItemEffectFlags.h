#ifndef GAME_ITEMEFFECTFLAGS_H
#define GAME_ITEMEFFECTFLAGS_H

/* The bits of a kart's item effect flags (ItemEffectBus::mask). The build
 * passes -enum int, so a 64-bit enum is not possible; these constants fold
 * like the literals they replace. Each bit is named after what sets it:
 * ItemEffectBus::ApplyItemEventSet (hit by an item), ApplyItemConfirm (the
 * kart's own item) or the code named in the comment. */
typedef unsigned long long ItemEffectMask;

static const ItemEffectMask ITEMFX_ITEM_TOUCHED    = 0x0000000000000001ULL;  /* set with ITEMFX_ITEM_STRUCK; nothing tests it */
static const ItemEffectMask ITEMFX_TERESA          = 0x0000000000000002ULL;
static const ItemEffectMask ITEMFX_SQUASH          = 0x0000000000000004ULL;  /* squashes the rivals' face icon (EnmyFaceEffect.cpp); nothing sets it */
static const ItemEffectMask ITEMFX_DEKATIBI_TIYA   = 0x0000000000000008ULL;  /* big tyres */
static const ItemEffectMask ITEMFX_KAKUKAKU_TIYA   = 0x0000000000000010ULL;  /* square tyres */
static const ItemEffectMask ITEMFX_PUNCTURE        = 0x0000000000000020ULL;  /* tacks, harisenbon: one tyre goes flat */
static const ItemEffectMask ITEMFX_SHIELD          = 0x0000000000000040ULL;
static const ItemEffectMask ITEMFX_REIKONKA        = 0x0000000000000080ULL;
static const ItemEffectMask ITEMFX_REFRESH         = 0x0000000000000100ULL;  /* food and drink items */
static const ItemEffectMask ITEMFX_PIE             = 0x0000000000000200ULL;
static const ItemEffectMask ITEMFX_HANSYA_SHIELD   = 0x0000000000000400ULL;
static const ItemEffectMask ITEMFX_ENRAKU          = 0x0000000000000800ULL;  /* also ITEM_ENRAKU_HIT */
static const ItemEffectMask ITEMFX_KLAXON_USE      = 0x0000000000001000ULL;
static const ItemEffectMask ITEMFX_KLAXON_HIT      = 0x0000000000002000ULL;
static const ItemEffectMask ITEMFX_CHANGE_SMOKE_1  = 0x0000000000004000ULL;  /* spawns the change smoke; nothing sets these two */
static const ItemEffectMask ITEMFX_CHANGE_SMOKE_2  = 0x0000000000008000ULL;
static const ItemEffectMask ITEMFX_ITEM_STRUCK     = 0x0000000000010000ULL;  /* an item reached the kart: ItemEffectBus::MarkItemStruck sets it, TickStruckFrames clears it a frame later */
static const ItemEffectMask ITEMFX_DENGEKI_STICK   = 0x0000000000020000ULL;
static const ItemEffectMask ITEMFX_OIL             = 0x0000000000040000ULL;  /* nebaneba oil */
static const ItemEffectMask ITEMFX_FIRE            = 0x0000000000080000ULL;
static const ItemEffectMask ITEMFX_AMA_GUMO        = 0x0000000000100000ULL;  /* rain cloud */
static const ItemEffectMask ITEMFX_RAI_UN          = 0x0000000000200000ULL;  /* thunder cloud */
static const ItemEffectMask ITEMFX_YUKI_GUMO       = 0x0000000000400000ULL;  /* snow cloud */
static const ItemEffectMask ITEMFX_JUMP_FUUIN      = 0x0000000000800000ULL;
static const ItemEffectMask ITEMFX_ONCHI_USE       = 0x0000000001000000ULL;
static const ItemEffectMask ITEMFX_ONCHI_HIT       = 0x0000000002000000ULL;
static const ItemEffectMask ITEMFX_HIGH_BEAM       = 0x0000000004000000ULL;
static const ItemEffectMask ITEMFX_HIGH_BEAM_HIT   = 0x0000000008000000ULL;
static const ItemEffectMask ITEMFX_HEAVY_KINOKO    = 0x0000000010000000ULL;
static const ItemEffectMask ITEMFX_INVINCIBLE      = 0x0000000020000000ULL;  /* the star items */
static const ItemEffectMask ITEMFX_ITEM_FUUIN      = 0x0000000040000000ULL;
static const ItemEffectMask ITEMFX_RANK_LOST       = 0x0000000080000000ULL;  /* car.cpp: the kart fell back a place this frame */
static const ItemEffectMask ITEMFX_BONK            = 0x0000000100000000ULL;  /* RegisterBonkPosition */
static const ItemEffectMask ITEMFX_ONARA          = 0x0000000200000000ULL;  /* the onara cloud: KartFx_ScreenTint_Update tints the kart green */
static const ItemEffectMask ITEMFX_BOSS_GARAGA     = 0x0000000400000000ULL;
static const ItemEffectMask ITEMFX_RAKUGAKI        = 0x0000000800000000ULL;
static const ItemEffectMask ITEMFX_HANAKUSO        = 0x0000001000000000ULL;
static const ItemEffectMask ITEMFX_KINOKO_NO_KONA  = 0x0000002000000000ULL;
static const ItemEffectMask ITEMFX_BIKUURI_BALL    = 0x0000004000000000ULL;  /* also ITEM_BIKUURI_BALL_HIT */
static const ItemEffectMask ITEMFX_INVISIBLE       = 0x0000008000000000ULL;  /* toumei kinoko, reikonka */
static const ItemEffectMask ITEMFX_STAR_ITEM       = 0x0000010000000000ULL;  /* set with ITEMFX_INVINCIBLE; nothing tests it */
static const ItemEffectMask ITEMFX_SPIN            = 0x0000020000000000ULL;  /* CarBodyDamage, clEnemyHitPosture */
static const ItemEffectMask ITEMFX_PUMP            = 0x0000040000000000ULL;
static const ItemEffectMask ITEMFX_PUMP_HIT        = 0x0000080000000000ULL;
static const ItemEffectMask ITEMFX_GUNYA_GUMMI     = 0x0000100000000000ULL;
static const ItemEffectMask ITEMFX_BANANA_TRAIN    = 0x0000200000000000ULL;
static const ItemEffectMask ITEMFX_MAGNET          = 0x0000400000000000ULL;  /* coins home in from ten times as far; KartFx_Kyuusyuu_Update draws the rings */
static const ItemEffectMask ITEMFX_SUPER_STAR      = 0x0000800000000000ULL;
static const ItemEffectMask ITEMFX_UNIBO           = 0x0001000000000000ULL;
static const ItemEffectMask ITEMFX_USA_MIMI        = 0x0002000000000000ULL;
static const ItemEffectMask ITEMFX_HIGE_MISSILE    = 0x0004000000000000ULL;
static const ItemEffectMask ITEMFX_DODEKA_ENPITU   = 0x0008000000000000ULL;
static const ItemEffectMask ITEMFX_KAMEN           = 0x0010000000000000ULL;
static const ItemEffectMask ITEMFX_OJAMA_FRAME     = 0x0020000000000000ULL;
static const ItemEffectMask ITEMFX_KART_HIT_COOLDOWN = 0x0040000000000000ULL;  /* car.cpp: kartHitCooldown is running */
static const ItemEffectMask ITEMFX_UNHITTABLE      = 0x0080000000000000ULL;  /* items pass the kart by: car.cpp while itemHitCooldown runs or the guard is on, clCGameRB every frame */
static const ItemEffectMask ITEMFX_ITEM_HIT        = 0x0100000000000000ULL;  /* hammers, bananas, shells, bombs */
static const ItemEffectMask ITEMFX_DIZZY           = 0x0200000000000000ULL;  /* tarai, mame block: stars circle the head */
static const ItemEffectMask ITEMFX_BANANA_TRAIN_DONE = 0x0400000000000000ULL;  /* the train has run out; ends the kart's train effect */
static const ItemEffectMask ITEMFX_KIN_STUCK       = 0x0800000000000000ULL;  /* JigenBakudanItem: a memai or handle kin sticks to the kart */
static const ItemEffectMask ITEMFX_MEMAI_KIN       = 0x1000000000000000ULL;
static const ItemEffectMask ITEMFX_HANDLE_KIN      = 0x2000000000000000ULL;
static const ItemEffectMask ITEMFX_THUNDER_SHOCK   = 0x4000000000000000ULL;  /* Item_Kumo: the thunder cloud strikes */
static const ItemEffectMask ITEMFX_HIT_BLOCKED     = 0x8000000000000000ULL;  /* Item.cpp: an item reached the kart but could not hit it */

/* The groups ItemEffectBus::ClearGroups clears: handling (Teresa, odd and
 * flat tyres, the dengeki stick, oil), weather (clouds, the off-key speaker),
 * buffs (shields, reikonka, heavy kinoko, the star items, invisibility) and
 * bombs (dengeki stick, fire, boss garaga, item hit). */
enum ItemEffectGroup {
    ITEMFX_GROUP_HANDLING = 0x01,
    ITEMFX_GROUP_02 = 0x02,
    ITEMFX_GROUP_04 = 0x04,
    ITEMFX_GROUP_08 = 0x08,
    ITEMFX_GROUP_BOMB = 0x10,
    ITEMFX_GROUP_BUFF = 0x20,
    ITEMFX_GROUP_40 = 0x40,
    ITEMFX_GROUP_WEATHER = 0x80
};

#endif

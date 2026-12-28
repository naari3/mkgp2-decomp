/* 0x8009107C..0x80091FD4: ItemEffectBus, the item effects a kart is under
 * (KartDriver::itemBus) and what starting and ending them does to the
 * driver. */
#include "game/ItemEffectBusPrivate.h"
#include "game/GameIds.h"
#include "game/types/KartDriver.h"
#include "game/types/KartTireFX.h"

/* ASSUMED: compiled-out assertions (the conditions cannot be recovered).
 * With four, the callers no longer auto-inline Commit (three are not enough);
 * the unit used to get that from `#pragma auto_inline off`. */
#define ITEMEFFECTBUS_ASSERT(cond) ((void)0)

struct ItemEffectBus;

/* Start of the kart's frame (clCarObject::MainUpdate): keep the old flags in
 * snapshot and clear the listed ones. */
void ItemEffectBus::SnapshotAndFullReset() {
    this->snapshot = this->mask;
    Commit(this->mask & ~(0x1ULL | ITEMFX_REFRESH | ITEMFX_PIE | ITEMFX_ENRAKU | ITEMFX_KLAXON_HIT | 0x4000ULL | 0x8000ULL
                          | ITEMFX_HIGH_BEAM_HIT | ITEMFX_RANK_LOST | ITEMFX_BONK | ITEMFX_ONARA
                          | ITEMFX_KINOKO_NO_KONA | ITEMFX_UNHITTABLE | ITEMFX_DIZZY));
    this->nextTarget = 0;
    this->bonkPending = 0;
    this->positionPending = 0;
    this->position[0] = 0.0f;
    this->position[1] = 0.0f;
    this->position[2] = 0.0f;
}

/* Keeps the old flags in snapshot and clears ITEMFX_REFRESH and bits
 * 0x4000 and 0x8000. */
void ItemEffectBus::SnapshotAndClearSpawnFlags() {
    this->snapshot = this->mask;
    Commit(this->mask & ~(ITEMFX_REFRESH | 0x4000ULL | 0x8000ULL));
}

/* Clears ITEMFX_THUNDER_SHOCK and ITEMFX_HIT_BLOCKED, and ITEMFX_ITEM_STRUCK
 * once struckFrames has run out. */
void ItemEffectBus::TickStruckFrames() {
    const ItemEffectMask kStruck = ITEMFX_ITEM_STRUCK;
    ItemEffectMask clear = (ITEMFX_THUNDER_SHOCK | ITEMFX_HIT_BLOCKED);

    if (this->struckFrames > 0) {
        this->struckFrames--;
    } else {
        clear |= kStruck;
    }
    ClearMask(clear);
}

/* Sets the flags in mask (through Commit). */
void ItemEffectBus::OrMask(unsigned long long mask) {
    Commit(mask | this->mask);
}

/* Clears the flags in mask (through Commit). */
void ItemEffectBus::ClearMask(unsigned long long mask) {
    Commit(this->mask & ~mask);
}

/* The kart used an item on itself: sets that item's flags (the shield, the
 * star and the other invincible items, the foods' ITEMFX_REFRESH, ...).
 * Reikonka and the invisibility mushroom replace every flag. */
void ItemEffectBus::ApplyItemConfirm(int item) {
    const ItemEffectMask kKyuusyuuKinoko = 0x0ULL;
    const ItemEffectMask kShield = ITEMFX_SHIELD;
    const ItemEffectMask kNurunuruKinoko = 0x0ULL;
    const ItemEffectMask kKlaxon = ITEMFX_KLAXON_USE;
    const ItemEffectMask kOnchiSpeaker = ITEMFX_ONCHI_USE;
    const ItemEffectMask kHansyaShield = ITEMFX_HANSYA_SHIELD;
    const ItemEffectMask kHighBeam = ITEMFX_HIGH_BEAM;
    const ItemEffectMask kHeavyKinoko = ITEMFX_HEAVY_KINOKO;
    const ItemEffectMask kBananaTrain = ITEMFX_BANANA_TRAIN;
    const ItemEffectMask kSuperStar = ITEMFX_SUPER_STAR;
    const ItemEffectMask kMagnet = ITEMFX_MAGNET;
    const ItemEffectMask kUnibo = ITEMFX_UNIBO;
    const ItemEffectMask kPump = ITEMFX_PUMP;
    ItemEffectMask mask = this->mask;

    switch (item) {
    case 0x142:
        mask |= kKyuusyuuKinoko;
        break;
    case ITEM_SHIELD:
        mask |= kShield;
        break;
    case ITEM_NURUNURU_KINOKO:
        mask |= kNurunuruKinoko;
        break;
    case ITEM_KLAXON:
        mask |= kKlaxon;
        break;
    case ITEM_ONCHI_SPEAKER:
        mask |= kOnchiSpeaker;
        break;
    case ITEM_HANSYA_SHIELD:
        mask |= kHansyaShield;
        break;
    case ITEM_HIGH_BEAM:
        mask |= kHighBeam;
        break;
    case ITEM_HEAVY_KINOKO:
        mask |= kHeavyKinoko;
        break;
    case ITEM_KYUUSYUU_KINOKO:
        mask |= kKyuusyuuKinoko;
        break;
    case ITEM_BANANA_TRAIN:
        mask |= kBananaTrain;
        break;
    case ITEM_POWER_ESA:
    case ITEM_STAR_BANANA:
    case ITEM_PRINCESS_DRINK:
    case ITEM_MIRACLE_KINOKO:
    case ITEM_WARIO_CAR:
    case ITEM_SHELL_BODY:
    case ITEM_TAMAGO_BODY:
    case ITEM_STAR:
    case ITEM_MONSTER_SHIELD:
        mask |= ITEMFX_SHIELD | ITEMFX_INVINCIBLE | 0x0000010000000000ULL;
        break;
    case ITEM_REIKONKA:
        mask = (ITEMFX_REIKONKA | ITEMFX_INVISIBLE);
        break;
    case ITEM_TOUMEI_KINOKO:
        mask = ITEMFX_INVISIBLE;
        break;
    case ITEM_CAKE:
    case ITEM_NINNIKU:
    case ITEM_MONSTER_ESA:
    case ITEM_MELON:
    case ITEM_OISII_BANANA:
    case ITEM_NIKU:
    case ITEM_GENKI_KINOKO:
    case ITEM_SPECIAL_COIN_L:
    case ITEM_SPECIAL_COIN_M:
    case ITEM_FAIRY:
    case ITEM_EIYO_DRINK:
    case ITEM_MAME_DRINK:
        mask |= (ITEMFX_SHIELD | ITEMFX_REFRESH);
        break;
    case ITEM_SUPER_STAR:
        mask |= kSuperStar;
        break;
    case ITEM_MAGNET:
        mask |= kMagnet;
        break;
    case ITEM_UNIBO:
        mask |= kUnibo;
        break;
    case ITEM_PUMP:
        mask |= kPump;
        break;
    case ITEM_DASH_KINOKO:
    case ITEM_KYODAIKA_KINOKO:
    case ITEM_BANANA_TRAIN_CAR:
        break;
    }
    Commit(mask);
}

/* An item reached the kart: sets ITEMFX_ITEM_STRUCK (and bit 0x1) for this
 * frame and returns whether the hit lands, 0 under a shield, the hansya
 * shield, reikonka or ITEMFX_ITEM_HIT. */
int ItemEffectBus::MarkItemStruck(int id) {
    this->struckFrames = 1;
    Commit(this->mask | ITEMFX_ITEM_STRUCK | 0x1ULL);
    if (this->mask & ITEMFX_SHIELD) {
        return 0;
    }
    if (this->mask & ITEMFX_HANSYA_SHIELD) {
        return 0;
    }
    if (this->mask & ITEMFX_REIKONKA) {
        return 0;
    }
    if (this->mask & ITEMFX_ITEM_HIT) {
        return 0;
    }
    return 1;
}

/* The item `event` hit the kart (HitPostureMgr, the attract demo): clears
 * ITEMFX_MEMAI_KIN, ITEMFX_HANDLE_KIN and ITEMFX_THUNDER_SHOCK and sets the
 * item's flag; mode is kept in actionMode (1: a puncture takes the left
 * tyre). */
void ItemEffectBus::ApplyItemEventSet(unsigned int event, int mode) {
    ItemEffectMask add = 0;
    this->actionMode = mode;
    Commit(this->mask & ~(ITEMFX_MEMAI_KIN | ITEMFX_HANDLE_KIN | ITEMFX_THUNDER_SHOCK));
    switch (event) {
    case ITEM_KINOKO_NO_KONA:
        add = ITEMFX_KINOKO_NO_KONA;
        break;
    case ITEM_HIGE_MISSILE:
        add = ITEMFX_HIGE_MISSILE;
        break;
    case ITEM_DODEKA_ENPITU:
        add = ITEMFX_DODEKA_ENPITU;
        break;
    case ITEM_KAMEN:
        add = ITEMFX_KAMEN;
        break;
    case ITEM_OJAMA_FRAME:
        add = ITEMFX_OJAMA_FRAME;
        break;
    case ITEM_HONOO_NO_MOTO:
    case ITEM_HONOO_NO_MOTO_HIT:
    case ITEM_FIRE_BALL_M:
    case ITEM_FIRE_BALL_L:
    case ITEM_KILLER_2_HIT:
        add = ITEMFX_FIRE;
        break;
    case ITEM_TARAI:
    case ITEM_GOLD_TARAI:
    case ITEM_MAME_BLOCK:
        add = ITEMFX_DIZZY;
        break;
    case ITEM_HANAKUSO_BAKUDAN:
        add = ITEMFX_HANAKUSO;
        break;
    case ITEM_RAKUGAKI_PEN:
        add = ITEMFX_RAKUGAKI;
        break;
    case ITEM_TRIPLE_RAKUGAKI_PEN:
        add = ITEMFX_RAKUGAKI;
        break;
    case ITEM_TERESA:
        add = ITEMFX_TERESA;
        break;
    case ITEM_HARISENBON:
        add = ITEMFX_PUNCTURE;
        break;
    case ITEM_GABYOU:
        add = ITEMFX_PUNCTURE;
        break;
    case ITEM_UNIBO_HIT:
        add = ITEMFX_PUNCTURE;
        break;
    case ITEM_DEKATIBI_TIYA:
        add = ITEMFX_DEKATIBI_TIYA;
        break;
    case ITEM_KAKUKAKU_TIYA:
        add = ITEMFX_KAKUKAKU_TIYA;
        break;
    case ITEM_PIE:
        add = ITEMFX_PIE;
        break;
    case ITEM_ENRAKU_HIT:
        add = ITEMFX_ENRAKU;
        break;
    case ITEM_ENRAKU:
        add = ITEMFX_ENRAKU;
        break;
    case ITEM_NEBANEBA_OIL:
    case ITEM_NEBANEBA_OIL_HIT:
        add = ITEMFX_OIL;
        break;
    case ITEM_RAI_UN:
        add = ITEMFX_RAI_UN;
        break;
    case ITEM_YUKI_GUMO:
        add = ITEMFX_YUKI_GUMO;
        break;
    case ITEM_AMA_GUMO:
        add = ITEMFX_AMA_GUMO;
        break;
    case ITEM_HIGH_BEAM_HIT:
        add = ITEMFX_HIGH_BEAM_HIT;
        break;
    case ITEM_BIKUURI_BALL_HIT:
    case ITEM_BIKUURI_BALL:
        add = ITEMFX_BIKUURI_BALL;
        break;
    case ITEM_AKIKAN:
        add = 0x0000000000000000ULL;
        break;
    case ITEM_ONARA_HIT:
        add = ITEMFX_ONARA;
        break;
    case ITEM_BOSS_GARAGA:
        add = ITEMFX_BOSS_GARAGA;
        break;
    case ITEM_JUMP_FUUIN_MISILE:
        add = ITEMFX_JUMP_FUUIN;
        break;
    case ITEM_GUNYA_GUMMI:
        add = ITEMFX_GUNYA_GUMMI;
        break;
    case ITEM_DENGEKI_STICK:
    /* 0x116..0x121: ids past the end of g_itemClassTable (278 rows), with no
     * names; car.cpp marks a kart struck by ITEM_DENGEKI_STICK as 0x11C. */
    case 0x11C:
        add = (ITEMFX_DENGEKI_STICK | ITEMFX_ITEM_HIT);
        break;
    case ITEM_HAMMER_L:
    case ITEM_HAMMER_M:
    case ITEM_KINOKO_HAMMER:
    case ITEM_PIKOPIKO_HAMMER:
    case ITEM_PIKOPIKO_HAMMER_W:
    case ITEM_10T_HAMMER:
    case ITEM_HARISEN:
    case ITEM_BIYOYON_PUNCH:
    case ITEM_JIGEN_BAKUDAN_SMALL:
    case ITEM_BANANA:
    case ITEM_GOLD_BANANA:
    case ITEM_JUMBO_BANANA:
    case ITEM_BANANA_HOU_2_HIT:
    case ITEM_TARU:
    case ITEM_GOROGOR_TAMAGO:
    case ITEM_MIDORI_KOURA:
    case ITEM_BLACK_KOURA:
    case ITEM_GOLD_KOURA:
    case ITEM_WANWAN:
    case ITEM_TATUMAKI_HIT:
    case ITEM_RARRY_X:
    case ITEM_BOMB_EXPLOSION:
    case ITEM_PETIT_MONSTER:
    case ITEM_POOKA:
    case ITEM_SPANNER:
    case ITEM_NISE_MARIO_COIN:
    case ITEM_NEZUMI_BAKUDAN:
    case 0x121:
        add = ITEMFX_ITEM_HIT;
        break;
    case ITEM_PUMP_HIT:
        add = ITEMFX_PUMP_HIT;
        break;
    case ITEM_ITEM_FUUIN_MISILE:
        add = ITEMFX_ITEM_FUUIN;
        break;
    case ITEM_USA_MIMI:
        add = ITEMFX_USA_MIMI;
        break;
    case ITEM_KLAXON:
        add = ITEMFX_KLAXON_HIT;
        break;
    case ITEM_ONCHI_SPEAKER:
        add = ITEMFX_ONCHI_HIT;
        break;
    }
    add |= this->mask;
    Commit(add);
}

/* ASSUMED: a set of flags takes the new ones by reference. The pool holds
 * the four values ApplyItemEventClear adds, which plain `bits |= 0x1` does
 * not give (the compiler puts those in the instruction). */
static inline void AddFlags(unsigned int &flags, const unsigned int &add) { flags |= add; }

static inline void KartDriver_SetNoItems(KartDriver *driver, unsigned char on) {
    driver->noItems = on;
}

/* The hit of item `event` is over: clears its flag, for most items through
 * the flag group ClearByTable8 clears. */
void ItemEffectBus::ApplyItemEventClear(unsigned int event) {
    const unsigned int kGroupHandling = 0x1;
    const unsigned int kGroupWeather = 0x80;
    const unsigned int kGroupBuff = 0x20;
    const unsigned int kGroupBomb = 0x10;
    unsigned int bits = 0;

    this->slipYawRate = 0.0f;
    switch (event) {
    case ITEM_TERESA:
    case ITEM_HARISENBON:
    case ITEM_GABYOU:
    case ITEM_NEBANEBA_OIL:
    case ITEM_NEBANEBA_OIL_HIT:
    case ITEM_PIE:
    case ITEM_ONBORO_HANDLE:
    case ITEM_DEKATIBI_TIYA:
    case ITEM_KAKUKAKU_TIYA:
    case ITEM_UNIBO_HIT:
        AddFlags(bits, kGroupHandling);
        break;
    case ITEM_ONCHI_SPEAKER:
    case ITEM_RAI_UN:
    case ITEM_YUKI_GUMO:
    case ITEM_AMA_GUMO:
        AddFlags(bits, kGroupWeather);
        break;
    case ITEM_CAKE:
    case ITEM_NINNIKU:
    case ITEM_POWER_ESA:
    case ITEM_MONSTER_ESA:
    case ITEM_STAR_BANANA:
    case ITEM_MELON:
    case ITEM_OISII_BANANA:
    case ITEM_NIKU:
    case ITEM_PRINCESS_DRINK:
    case ITEM_MIRACLE_KINOKO:
    case ITEM_GENKI_KINOKO:
    case ITEM_KYODAIKA_KINOKO:
    case ITEM_NURUNURU_KINOKO:
    case ITEM_TOUMEI_KINOKO:
    case ITEM_HEAVY_KINOKO:
    case ITEM_WARIO_CAR:
    case ITEM_SHELL_BODY:
    case ITEM_TAMAGO_BODY:
    case ITEM_REIKONKA:
    case ITEM_SHIELD:
    case ITEM_STAR:
    case ITEM_SPECIAL_COIN_L:
    case ITEM_SPECIAL_COIN_M:
    case ITEM_FAIRY:
    case ITEM_MONSTER_SHIELD:
    case ITEM_EIYO_DRINK:
    case ITEM_MAME_DRINK:
        AddFlags(bits, kGroupBuff);
        break;
    case ITEM_KYUUSYUU_KINOKO:
    case ITEM_HANSYA_SHIELD:
        KartDriver_SetNoItems(this->driver, 0);
        AddFlags(bits, kGroupBuff);
        break;
    case ITEM_HAMMER_L:
    case ITEM_HAMMER_M:
    case ITEM_KINOKO_HAMMER:
    case ITEM_PIKOPIKO_HAMMER:
    case ITEM_PIKOPIKO_HAMMER_W:
    case ITEM_10T_HAMMER:
    case ITEM_DENGEKI_STICK:
    case ITEM_HARISEN:
    case ITEM_BIYOYON_PUNCH:
    case ITEM_HONOO_NO_MOTO:
    case ITEM_JIGEN_BAKUDAN_SMALL:
    case ITEM_BANANA:
    case ITEM_GOLD_BANANA:
    case ITEM_JUMBO_BANANA:
    case ITEM_BANANA_HOU_2_HIT:
    case ITEM_TARU:
    case ITEM_GOROGOR_TAMAGO:
    case ITEM_MIDORI_KOURA:
    case ITEM_BLACK_KOURA:
    case ITEM_GOLD_KOURA:
    case ITEM_HONOO_NO_MOTO_HIT:
    case ITEM_WANWAN:
    case ITEM_TATUMAKI_HIT:
    case ITEM_FIRE_BALL_M:
    case ITEM_FIRE_BALL_L:
    case ITEM_RARRY_X:
    case ITEM_BOMB_EXPLOSION:
    case ITEM_PETIT_MONSTER:
    case ITEM_KILLER_2_HIT:
    case ITEM_POOKA:
    case ITEM_SPANNER:
    case ITEM_NISE_MARIO_COIN:
    case ITEM_NEZUMI_BAKUDAN:
    case 0x11C:
    case 0x121:
        this->slipYawRate = 0.0f;
        AddFlags(bits, kGroupBomb);
        break;
    case ITEM_JUMP_FUUIN_MISILE:
        ClearMask(ITEMFX_JUMP_FUUIN);
        break;
    case ITEM_AKIKAN:
        ClearMask(0x0ULL);
        break;
    case ITEM_ITEM_FUUIN_MISILE:
        ClearMask(ITEMFX_ITEM_FUUIN);
        break;
    case ITEM_HANAKUSO_BAKUDAN:
        ClearMask(ITEMFX_HANAKUSO);
        break;
    case ITEM_RAKUGAKI_PEN:
        ClearMask(ITEMFX_RAKUGAKI);
        break;
    case ITEM_TRIPLE_RAKUGAKI_PEN:
        ClearMask(ITEMFX_RAKUGAKI);
        break;
    case ITEM_KINOKO_NO_KONA:
        ClearMask(ITEMFX_KINOKO_NO_KONA);
        break;
    case ITEM_GUNYA_GUMMI:
        ClearMask(ITEMFX_GUNYA_GUMMI);
        break;
    case ITEM_USA_MIMI:
        ClearMask(ITEMFX_USA_MIMI);
        break;
    case ITEM_HIGE_MISSILE:
        ClearMask(ITEMFX_HIGE_MISSILE);
        break;
    case ITEM_DODEKA_ENPITU:
        ClearMask(ITEMFX_DODEKA_ENPITU);
        break;
    case ITEM_KAMEN:
        ClearMask(ITEMFX_KAMEN);
        break;
    case ITEM_OJAMA_FRAME:
        ClearMask(ITEMFX_OJAMA_FRAME);
        break;
    case ITEM_BIKUURI_BALL_HIT:
    case ITEM_BIKUURI_BALL:
        ClearMask(ITEMFX_BIKUURI_BALL);
        break;
    case ITEM_SUPER_STAR:
        ClearMask(ITEMFX_SUPER_STAR);
        break;
    case ITEM_MAGNET:
        ClearMask(ITEMFX_MAGNET);
        break;
    case ITEM_UNIBO:
        ClearMask(ITEMFX_UNIBO);
        break;
    case ITEM_BANANA_TRAIN:
        ClearMask((ITEMFX_BANANA_TRAIN | ITEMFX_BANANA_TRAIN_DONE));
        break;
    case ITEM_PUMP:
        ClearMask(ITEMFX_PUMP);
        break;
    case ITEM_PUMP_HIT:
        ClearMask(ITEMFX_PUMP_HIT);
        break;
    default:
        return;
    }
    ClearByTable8(bits);
}

void ItemEffectBus::RegisterBonkPosition(float x, float y, float z) {
    this->bonkPosition[0] = x;
    this->bonkPosition[1] = y;
    this->bonkPosition[2] = z;
    this->bonkPending = 1;
    Commit(this->mask | ITEMFX_BONK);
}

/* ItemEffectBus::ClearByTable8's masks, one per flag bit, and the flags
 * ItemEffectBus::ApplyItemEventClear picks per item. The group names come
 * from the bits: handling (Teresa, odd and flat tyres, the dengeki stick,
 * oil), weather (clouds, the off-key speaker), buffs (shields, reikonka, heavy
 * kinoko, the star items, invisibility) and bombs (dengeki stick, fire, boss
 * garaga, item hit). Flags 0x2, 0x4,
 * 0x8 and 0x40 have empty masks; car.cpp passes 0x40. */

void ItemEffectBus::ClearByTable8(unsigned int flags) {
    const ItemEffectMask kHandling = (ITEMFX_TERESA | ITEMFX_DEKATIBI_TIYA | ITEMFX_KAKUKAKU_TIYA | ITEMFX_PUNCTURE
                                       | ITEMFX_DENGEKI_STICK | ITEMFX_OIL);
    const ItemEffectMask kFlag02 = 0x0ULL;
    const ItemEffectMask kFlag04 = 0x0ULL;
    const ItemEffectMask kFlag08 = 0x0ULL;
    const ItemEffectMask kBomb = (ITEMFX_DENGEKI_STICK | ITEMFX_FIRE | ITEMFX_BOSS_GARAGA | ITEMFX_ITEM_HIT);
    const ItemEffectMask kBuff = (ITEMFX_SHIELD | ITEMFX_REIKONKA | ITEMFX_HANSYA_SHIELD | ITEMFX_HEAVY_KINOKO
                                   | ITEMFX_INVINCIBLE | ITEMFX_INVISIBLE | 0x0000010000000000ULL);
    const ItemEffectMask kFlag40 = 0x0ULL;
    const ItemEffectMask kWeather = (ITEMFX_AMA_GUMO | ITEMFX_RAI_UN | ITEMFX_YUKI_GUMO | ITEMFX_ONCHI_HIT);
    ItemEffectMask clear = 0;

    if (flags & 0x1) {
        clear |= kHandling;
    }
    if (flags & 0x2) {
        clear |= kFlag02;
    }
    if (flags & 0x4) {
        clear |= kFlag04;
    }
    if (flags & 0x8) {
        clear |= kFlag08;
    }
    if (flags & 0x10) {
        clear |= kBomb;
    }
    if (flags & 0x20) {
        clear |= kBuff;
    }
    if (flags & 0x40) {
        clear |= kFlag40;
    }
    if (flags & 0x80) {
        clear |= kWeather;
    }
    Commit(this->mask & ~clear);
}

/* No flags, nothing pending. */
ItemEffectBus::ItemEffectBus(KartDriver *driver) {
    this->driver = driver;
    bonkPending = 0;
    nextTarget = 0;
    mask = 0;
    snapshot = 0;
    positionPending = 0;
    timer24 = 0.0f;
    slipYawRate = 0.0f;
    timer48 = 0.0f;
    heldItemType = 0;
    struckFrames = 0;
}

ItemEffectBus::~ItemEffectBus() {}

/* Every flag change goes through here: sets the kart's tyre stage when an
 * oil, puncture, odd tyre or snow flag starts, and back to normal when the
 * last of them ends, then stores mask. */
void ItemEffectBus::Commit(ItemEffectMask mask) {
    ITEMEFFECTBUS_ASSERT(this != 0);
    ITEMEFFECTBUS_ASSERT(this->driver != 0);
    ITEMEFFECTBUS_ASSERT(mask != 0);
    ITEMEFFECTBUS_ASSERT(this->actionMode >= 0);
    if (mask & ITEMFX_OIL) {
        if (!(this->mask & ITEMFX_OIL)) {
            this->driver->SetTireStage(TIRE_STAGE_OIL);
        }
    } else if (mask & ITEMFX_PUNCTURE) {
        if (!(this->mask & ITEMFX_PUNCTURE)) {
            if (this->actionMode == 1) {
                this->driver->SetLeftTireStage(TIRE_STAGE_PUNK);
            } else {
                this->driver->SetRightTireStage(TIRE_STAGE_PUNK);
            }
        }
    } else if (mask & ITEMFX_DEKATIBI_TIYA) {
        if (!(this->mask & ITEMFX_DEKATIBI_TIYA)) {
            this->driver->SetTireStage(TIRE_STAGE_NORMAL);
        }
    } else if (mask & ITEMFX_KAKUKAKU_TIYA) {
        if (!(this->mask & ITEMFX_KAKUKAKU_TIYA)) {
            this->driver->SetTireStage(TIRE_STAGE_KAKU);
        }
    } else if (mask & ITEMFX_YUKI_GUMO) {
        if (!(this->mask & ITEMFX_YUKI_GUMO)) {
            this->driver->SetTireStage(TIRE_STAGE_SNOW);
        }
    } else if (this->mask & (ITEMFX_DEKATIBI_TIYA | ITEMFX_KAKUKAKU_TIYA | ITEMFX_PUNCTURE | ITEMFX_OIL | ITEMFX_YUKI_GUMO)) {
        /* a tire effect has just ended */
        this->driver->SetTireStage(TIRE_STAGE_NORMAL);
    }
    this->mask = mask;
}

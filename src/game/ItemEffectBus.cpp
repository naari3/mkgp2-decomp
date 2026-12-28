#include "game/ItemEffectBusPrivate.h"
#include "game/GameIds.h"
#include "game/types/KartDriver.h"

/* Item-effect state and driver action dispatch. Unconverted bodies retain the original assembly. */


/* ASSUMED: compiled-out assertions (the conditions cannot be recovered).
 * With four, the callers no longer auto-inline Commit (three are not enough);
 * the unit used to get that from `#pragma auto_inline off`. */
#define ITEMEFFECTBUS_ASSERT(cond) ((void)0)

/* Native body; exception tables are compiler emitted. */
void ItemEffectBus::Commit(ItemEffectMask mask) {
    ITEMEFFECTBUS_ASSERT(this != 0);
    ITEMEFFECTBUS_ASSERT(this->driver != 0);
    ITEMEFFECTBUS_ASSERT(mask != 0);
    ITEMEFFECTBUS_ASSERT(this->actionMode >= 0);
    if (mask & ITEMFX_OIL) {
        if (!(this->mask & ITEMFX_OIL)) {
            this->driver->SetTiresVisible(2);
        }
    } else if (mask & ITEMFX_PUNCTURE) {
        if (!(this->mask & ITEMFX_PUNCTURE)) {
            if (this->actionMode == 1) {
                this->driver->SetLeftTireStage(3);
            } else {
                this->driver->SetRightTireStage(3);
            }
        }
    } else if (mask & ITEMFX_DEKATIBI_TIYA) {
        if (!(this->mask & ITEMFX_DEKATIBI_TIYA)) {
            this->driver->SetTiresVisible(0);
        }
    } else if (mask & ITEMFX_KAKUKAKU_TIYA) {
        if (!(this->mask & ITEMFX_KAKUKAKU_TIYA)) {
            this->driver->SetTiresVisible(1);
        }
    } else if (mask & ITEMFX_YUKI_GUMO) {
        if (!(this->mask & ITEMFX_YUKI_GUMO)) {
            this->driver->SetTiresVisible(4);
        }
    } else if (this->mask & 0x440038ULL) {
        this->driver->SetTiresVisible(0);
    }
    this->mask = mask;
}

ItemEffectBus::~ItemEffectBus() {}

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

/* The effect masks and event bits the functions below use, in pool order
 * (.sdata2 0x806D34B8..0x806D3578; Init's 0.0f in front of them shows that
 * they are defined here, after it).
 * ASSUMED: the four 32-bit values are read from memory in
 * ItemEffectBus::ApplyItemEventClear, which a visible `const unsigned int`
 * is not (the compiler folds it into `li`), and a constant defined after its
 * use lands in .sdata. A one-member struct gives the load; what the
 * original type was is not known. The 64-bit masks are objects too: as
 * literals the compiler builds them in registers (tried 12-26, also with
 * -inline deferred and the file reversed), so they cannot be written inline. */
struct ItemEventBits { unsigned int bits; };

/* ItemEffectBus::ClearByTable8's masks, one per flag bit, and the flags
 * ItemEffectBus::ApplyItemEventClear picks per item. The group names come
 * from the items of each case: handling (Teresa, tacks, oil, pie, broken
 * handle, odd tyres), weather (clouds, the off-key speaker), buffs (shield,
 * star, coins, drinks) and bombs (mouse bomb, fake coin). Flags 0x2, 0x4,
 * 0x8 and 0x40 have empty masks; car.cpp passes 0x40. */
extern const ItemEffectMask kItemClearMask_Handling = 0x6003AULL;
extern const ItemEffectMask kItemClearMask_Flag02 = 0x0ULL;
extern const ItemEffectMask kItemClearMask_Flag04 = 0x0ULL;
extern const ItemEffectMask kItemClearMask_Flag08 = 0x0ULL;
extern const ItemEffectMask kItemClearMask_Bomb = (ITEMFX_DENGEKI_STICK | ITEMFX_FIRE | ITEMFX_BOSS_GARAGA | ITEMFX_ITEM_HIT);
extern const ItemEffectMask kItemClearMask_Buff = 0x180300004C0ULL;
extern const ItemEffectMask kItemClearMask_Flag40 = 0x0ULL;
extern const ItemEffectMask kItemClearMask_Weather = (ITEMFX_AMA_GUMO | ITEMFX_RAI_UN | ITEMFX_YUKI_GUMO | ITEMFX_ONCHI_HIT);
extern const ItemEventBits kItemClearGroup_Handling = { 0x1 };
extern const ItemEventBits kItemClearGroup_Weather = { 0x80 };
extern const ItemEventBits kItemClearGroup_Buff = { 0x20 };
extern const ItemEventBits kItemClearGroup_Bomb = { 0x10 };
extern const ItemEffectMask kItemConfirmMask_KyuusyuuKinoko = 0x0ULL;
extern const ItemEffectMask kItemConfirmMask_Shield = ITEMFX_SHIELD;
extern const ItemEffectMask kItemConfirmMask_NurunuruKinoko = 0x0ULL;
extern const ItemEffectMask kItemConfirmMask_Klaxon = ITEMFX_KLAXON_USE;
extern const ItemEffectMask kItemConfirmMask_OnchiSpeaker = ITEMFX_ONCHI_USE;
extern const ItemEffectMask kItemConfirmMask_HansyaShield = ITEMFX_HANSYA_SHIELD;
extern const ItemEffectMask kItemConfirmMask_HighBeam = ITEMFX_HIGH_BEAM;
extern const ItemEffectMask kItemConfirmMask_HeavyKinoko = ITEMFX_HEAVY_KINOKO;
extern const ItemEffectMask kItemConfirmMask_BananaTrain = ITEMFX_BANANA_TRAIN;
extern const ItemEffectMask kItemConfirmMask_SuperStar = ITEMFX_SUPER_STAR;
extern const ItemEffectMask kItemConfirmMask_Magnet = ITEMFX_MAGNET;
extern const ItemEffectMask kItemConfirmMask_Unibo = ITEMFX_UNIBO;
extern const ItemEffectMask kItemConfirmMask_Pump = ITEMFX_PUMP;
extern const ItemEffectMask kItemStruckClearMask = ITEMFX_ITEM_STRUCK;


/* Native body; exception tables are compiler emitted. */
void ItemEffectBus::ClearByTable8(unsigned int flags) {
    ItemEffectMask clear = 0;

    if (flags & 0x1) {
        clear |= kItemClearMask_Handling;
    }
    if (flags & 0x2) {
        clear |= kItemClearMask_Flag02;
    }
    if (flags & 0x4) {
        clear |= kItemClearMask_Flag04;
    }
    if (flags & 0x8) {
        clear |= kItemClearMask_Flag08;
    }
    if (flags & 0x10) {
        clear |= kItemClearMask_Bomb;
    }
    if (flags & 0x20) {
        clear |= kItemClearMask_Buff;
    }
    if (flags & 0x40) {
        clear |= kItemClearMask_Flag40;
    }
    if (flags & 0x80) {
        clear |= kItemClearMask_Weather;
    }
    Commit(this->mask & ~clear);
}

/* Native body; exception tables are compiler emitted. */
void ItemEffectBus::RegisterBonkPosition(float x, float y, float z) {
    this->bonkPosition[0] = x;
    this->bonkPosition[1] = y;
    this->bonkPosition[2] = z;
    this->bonkPending = 1;
    Commit(this->mask | ITEMFX_BONK);
}

static inline void KartDriver_SetNoItems(KartDriver *driver, unsigned char on) {
    driver->noItems = on;
}

static inline void ItemEffectBus_ClearMaskI(ItemEffectBus *bus, ItemEffectMask mask) {
    bus->Commit(bus->mask & ~mask);
}

void ItemEffectBus::ApplyItemEventClear(unsigned int event) {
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
        bits = kItemClearGroup_Handling.bits;
        break;
    case ITEM_ONCHI_SPEAKER:
    case ITEM_RAI_UN:
    case ITEM_YUKI_GUMO:
    case ITEM_AMA_GUMO:
        bits = kItemClearGroup_Weather.bits;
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
        bits = kItemClearGroup_Buff.bits;
        break;
    case ITEM_KYUUSYUU_KINOKO:
    case ITEM_HANSYA_SHIELD:
        KartDriver_SetNoItems(this->driver, 0);
        /* `|=` (bits is still 0 here), not `=`: the load goes through a temporary that
         * takes r0, so the zero above is `li r4` (regalloc_patterns 125). */
        bits |= kItemClearGroup_Buff.bits;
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
        bits = kItemClearGroup_Bomb.bits;
        break;
    case ITEM_JUMP_FUUIN_MISILE:
        ItemEffectBus_ClearMaskI(this, ITEMFX_JUMP_FUUIN);
        break;
    case ITEM_AKIKAN:
        ItemEffectBus_ClearMaskI(this, 0x0ULL);
        break;
    case ITEM_ITEM_FUUIN_MISILE:
        ItemEffectBus_ClearMaskI(this, ITEMFX_ITEM_FUUIN);
        break;
    case ITEM_HANAKUSO_BAKUDAN:
        ItemEffectBus_ClearMaskI(this, ITEMFX_HANAKUSO);
        break;
    case ITEM_RAKUGAKI_PEN:
        ItemEffectBus_ClearMaskI(this, ITEMFX_RAKUGAKI);
        break;
    case ITEM_TRIPLE_RAKUGAKI_PEN:
        ItemEffectBus_ClearMaskI(this, ITEMFX_RAKUGAKI);
        break;
    case ITEM_KINOKO_NO_KONA:
        ItemEffectBus_ClearMaskI(this, ITEMFX_KINOKO_NO_KONA);
        break;
    case ITEM_GUNYA_GUMMI:
        ItemEffectBus_ClearMaskI(this, ITEMFX_GUNYA_GUMMI);
        break;
    case ITEM_USA_MIMI:
        ItemEffectBus_ClearMaskI(this, ITEMFX_USA_MIMI);
        break;
    case ITEM_HIGE_MISSILE:
        ItemEffectBus_ClearMaskI(this, ITEMFX_HIGE_MISSILE);
        break;
    case ITEM_DODEKA_ENPITU:
        ItemEffectBus_ClearMaskI(this, ITEMFX_DODEKA_ENPITU);
        break;
    case ITEM_KAMEN:
        ItemEffectBus_ClearMaskI(this, ITEMFX_KAMEN);
        break;
    case ITEM_OJAMA_FRAME:
        ItemEffectBus_ClearMaskI(this, ITEMFX_OJAMA_FRAME);
        break;
    case ITEM_BIKUURI_BALL_HIT:
    case ITEM_BIKUURI_BALL:
        ItemEffectBus_ClearMaskI(this, ITEMFX_BIKUURI_BALL);
        break;
    case ITEM_SUPER_STAR:
        ItemEffectBus_ClearMaskI(this, ITEMFX_SUPER_STAR);
        break;
    case ITEM_MAGNET:
        ItemEffectBus_ClearMaskI(this, ITEMFX_MAGNET);
        break;
    case ITEM_UNIBO:
        ItemEffectBus_ClearMaskI(this, ITEMFX_UNIBO);
        break;
    case ITEM_BANANA_TRAIN:
        ItemEffectBus_ClearMaskI(this, (ITEMFX_BANANA_TRAIN | ITEMFX_BANANA_TRAIN_DONE));
        break;
    case ITEM_PUMP:
        ItemEffectBus_ClearMaskI(this, ITEMFX_PUMP);
        break;
    case ITEM_PUMP_HIT:
        ItemEffectBus_ClearMaskI(this, ITEMFX_PUMP_HIT);
        break;
    default:
        return;
    }
    ClearByTable8(bits);
}

void ItemEffectBus::ApplyItemEventSet(unsigned int event, int mode) {
    ItemEffectMask add = 0;
    this->actionMode = mode;
    Commit(this->mask & 0x8FFFFFFFFFFFFFFFULL);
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

/* An item reached the kart: sets ITEMFX_ITEM_STRUCK (and bit 0x1) for this
 * frame and returns whether the hit lands, 0 under a shield, the hansya
 * shield, reikonka or ITEMFX_ITEM_HIT. */
int ItemEffectBus::MarkItemStruck(int id) {
    this->struckFrames = 1;
    Commit(this->mask | 0x10001ULL);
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

/* Native body; exception tables are compiler emitted. */
void ItemEffectBus::ApplyItemConfirm(int item) {
    ItemEffectMask mask = this->mask;

    switch (item) {
    case 0x142:
        mask |= kItemConfirmMask_KyuusyuuKinoko;
        break;
    case ITEM_SHIELD:
        mask |= kItemConfirmMask_Shield;
        break;
    case ITEM_NURUNURU_KINOKO:
        mask |= kItemConfirmMask_NurunuruKinoko;
        break;
    case ITEM_KLAXON:
        mask |= kItemConfirmMask_Klaxon;
        break;
    case ITEM_ONCHI_SPEAKER:
        mask |= kItemConfirmMask_OnchiSpeaker;
        break;
    case ITEM_HANSYA_SHIELD:
        mask |= kItemConfirmMask_HansyaShield;
        break;
    case ITEM_HIGH_BEAM:
        mask |= kItemConfirmMask_HighBeam;
        break;
    case ITEM_HEAVY_KINOKO:
        mask |= kItemConfirmMask_HeavyKinoko;
        break;
    case ITEM_KYUUSYUU_KINOKO:
        mask |= kItemConfirmMask_KyuusyuuKinoko;
        break;
    case ITEM_BANANA_TRAIN:
        mask |= kItemConfirmMask_BananaTrain;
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
        mask |= 0x0000010020000040ULL;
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
        mask |= kItemConfirmMask_SuperStar;
        break;
    case ITEM_MAGNET:
        mask |= kItemConfirmMask_Magnet;
        break;
    case ITEM_UNIBO:
        mask |= kItemConfirmMask_Unibo;
        break;
    case ITEM_PUMP:
        mask |= kItemConfirmMask_Pump;
        break;
    case ITEM_DASH_KINOKO:
    case ITEM_KYODAIKA_KINOKO:
    case 0x9C:
        break;
    }
    Commit(mask);
}

struct ItemEffectBus;

/* Native body; exception tables are compiler emitted. */
void ItemEffectBus::ClearMask(unsigned long long mask) {
    Commit(this->mask & ~mask);
}

/* Native body; exception tables are compiler emitted. */
void ItemEffectBus::OrMask(unsigned long long mask) {
    Commit(mask | this->mask);
}

/* Native body; exception tables are compiler emitted. */
void ItemEffectBus::TickStruckFrames() {
    ItemEffectMask clear = (ITEMFX_THUNDER_SHOCK | ITEMFX_HIT_BLOCKED);

    if (this->struckFrames > 0) {
        this->struckFrames--;
    } else {
        clear |= kItemStruckClearMask;
    }
    Commit(this->mask & ~clear);
}

/* Native body; exception tables are compiler emitted. */
void ItemEffectBus::SnapshotAndClearSpawnFlags() {
    this->snapshot = this->mask;
    Commit(this->mask & 0xFFFFFFFFFFFF3EFFULL);
}

/* Native body; exception tables are compiler emitted. */
void ItemEffectBus::SnapshotAndFullReset() {
    this->snapshot = this->mask;
    Commit(this->mask & 0xFD7FFFDC77FF14FEULL);
    this->nextTarget = 0;
    this->bonkPending = 0;
    this->positionPending = 0;
    this->position[0] = 0.0f;
    this->position[1] = 0.0f;
    this->position[2] = 0.0f;
}

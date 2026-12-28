#include "game/ItemEffectBusPrivate.h"
#include "game/GameIds.h"
#include "game/types/KartDriver.h"

/* Item-effect state and driver action dispatch. Unconverted bodies retain the original assembly. */

extern void KartDriver_SetRightTireStage();
extern void KartDriver_SetLeftTireStage();
extern void KartDriver_SetTiresVisible();

void ItemEffectBus_Commit(ItemEffectBus *bus, ItemEffectMask mask);

/* ASSUMED: compiled-out assertions (the conditions cannot be recovered).
 * With four, the callers no longer auto-inline Commit (three are not enough);
 * the unit used to get that from `#pragma auto_inline off`. */
#define ITEMEFFECTBUS_ASSERT(cond) ((void)0)

/* Native body; exception tables are compiler emitted. */
void ItemEffectBus_Commit(ItemEffectBus *bus, ItemEffectMask mask)
{
    ITEMEFFECTBUS_ASSERT(bus != 0);
    ITEMEFFECTBUS_ASSERT(bus->driver != 0);
    ITEMEFFECTBUS_ASSERT(mask != 0);
    ITEMEFFECTBUS_ASSERT(bus->actionMode >= 0);
    if (mask & 0x40000ULL) {
        if (!(bus->mask & 0x40000ULL))
            KartDriver_SetTiresVisible(bus->driver, 2);
    } else if (mask & 0x20ULL) {
        if (!(bus->mask & 0x20ULL)) {
            if (bus->actionMode == 1)
                KartDriver_SetLeftTireStage(bus->driver, 3);
            else
                KartDriver_SetRightTireStage(bus->driver, 3);
        }
    } else if (mask & 0x8ULL) {
        if (!(bus->mask & 0x8ULL))
            KartDriver_SetTiresVisible(bus->driver, 0);
    } else if (mask & 0x10ULL) {
        if (!(bus->mask & 0x10ULL))
            KartDriver_SetTiresVisible(bus->driver, 1);
    } else if (mask & 0x400000ULL) {
        if (!(bus->mask & 0x400000ULL))
            KartDriver_SetTiresVisible(bus->driver, 4);
    } else if (bus->mask & 0x440038ULL) {
        KartDriver_SetTiresVisible(bus->driver, 0);
    }
    bus->mask = mask;
}

/* Contiguous incumbent dtor at 0x80091284; folded into this TU so the
 * promoted split remains a single uninterrupted .text range. */
#include "game/MemoryManager_Alloc.h"
void *ItemEffectBus_Dtor(void *bus, short deleting);

void *ItemEffectBus_Dtor(void *bus, short deleting)
{
    if (bus != 0 && deleting > 0)
        MemoryManager_TimedFree(bus);
    return bus;
}

void __ct__9EffectBusFP10KartDriver(ItemEffectBus *bus, void *driver);

/* Native body; exception tables are compiler emitted. */
void __ct__9EffectBusFP10KartDriver(ItemEffectBus *bus, void *driver)
{
    bus->driver = driver;
    bus->bonkPending = 0;
    bus->nextTarget = 0;
    bus->mask = 0;
    bus->snapshot = 0;
    bus->positionPending = 0;
    bus->timer24 = 0.0f;
    bus->slipYawRate = 0.0f;
    bus->timer48 = 0.0f;
    bus->heldItemType = 0;
    bus->tornadoCooldown = 0;
}

/* The effect masks and event bits the functions below use, in pool order
 * (.sdata2 0x806D34B8..0x806D3578; Init's 0.0f in front of them shows that
 * they are defined here, after it).
 * ASSUMED: the four 32-bit values are read from memory in
 * ItemEffectBus_ApplyItemEventClear, which a visible `const unsigned int`
 * is not (the compiler folds it into `li`), and a constant defined after its
 * use lands in .sdata. A one-member struct gives the load; what the
 * original type was is not known. The 64-bit masks are objects too: as
 * literals the compiler builds them in registers (tried 12-26, also with
 * -inline deferred and the file reversed), so they cannot be written inline. */
typedef struct ItemEventBits { unsigned int bits; } ItemEventBits;

/* ItemEffectBus_ClearByTable8's masks, one per flag bit, and the flags
 * ItemEffectBus_ApplyItemEventClear picks per item. The group names come
 * from the items of each case: handling (Teresa, tacks, oil, pie, broken
 * handle, odd tyres), weather (clouds, the off-key speaker), buffs (shield,
 * star, coins, drinks) and bombs (mouse bomb, fake coin). Flags 0x2, 0x4,
 * 0x8 and 0x40 have empty masks; car.cpp passes 0x40. */
const ItemEffectMask kItemClearMask_Handling = 0x6003AULL;
const ItemEffectMask kItemClearMask_Flag02 = 0x0ULL;
const ItemEffectMask kItemClearMask_Flag04 = 0x0ULL;
const ItemEffectMask kItemClearMask_Flag08 = 0x0ULL;
const ItemEffectMask kItemClearMask_Bomb = 0x1000004000A0000ULL;
const ItemEffectMask kItemClearMask_Buff = 0x180300004C0ULL;
const ItemEffectMask kItemClearMask_Flag40 = 0x0ULL;
const ItemEffectMask kItemClearMask_Weather = 0x2700000ULL;
const ItemEventBits kItemClearGroup_Handling = { 0x1 };
const ItemEventBits kItemClearGroup_Weather = { 0x80 };
const ItemEventBits kItemClearGroup_Buff = { 0x20 };
const ItemEventBits kItemClearGroup_Bomb = { 0x10 };
const ItemEffectMask kItemConfirmMask_KyuusyuuKinoko = 0x0ULL;
const ItemEffectMask kItemConfirmMask_Shield = 0x40ULL;
const ItemEffectMask kItemConfirmMask_NurunuruKinoko = 0x0ULL;
const ItemEffectMask kItemConfirmMask_Klaxon = 0x1000ULL;
const ItemEffectMask kItemConfirmMask_OnchiSpeaker = 0x1000000ULL;
const ItemEffectMask kItemConfirmMask_HansyaShield = 0x400ULL;
const ItemEffectMask kItemConfirmMask_HighBeam = 0x4000000ULL;
const ItemEffectMask kItemConfirmMask_HeavyKinoko = 0x10000000ULL;
const ItemEffectMask kItemConfirmMask_BananaTrain = 0x200000000000ULL;
const ItemEffectMask kItemConfirmMask_SuperStar = 0x800000000000ULL;
const ItemEffectMask kItemConfirmMask_Magnet = 0x400000000000ULL;
const ItemEffectMask kItemConfirmMask_Unibo = 0x1000000000000ULL;
const ItemEffectMask kItemConfirmMask_Pump = 0x40000000000ULL;
const ItemEffectMask kTornadoCooldownClearMask = 0x10000ULL;

void ItemEffectBus_ClearByTable8(ItemEffectBus *bus, unsigned int flags);

/* Native body; exception tables are compiler emitted. */
void ItemEffectBus_ClearByTable8(ItemEffectBus *bus, unsigned int flags)
{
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
    ItemEffectBus_Commit(bus, bus->mask & ~clear);
}

void ItemEffectBus_RegisterBonkPosition(ItemEffectBus *bus, float x, float y, float z);

/* Native body; exception tables are compiler emitted. */
void ItemEffectBus_RegisterBonkPosition(ItemEffectBus *bus, float x, float y, float z)
{
    bus->bonkPosition[0] = x;
    bus->bonkPosition[1] = y;
    bus->bonkPosition[2] = z;
    bus->bonkPending = 1;
    ItemEffectBus_Commit(bus, bus->mask | 0x100000000ULL);
}

void ItemEffectBus_ApplyItemEventClear(ItemEffectBus *bus, unsigned int event);

static inline void KartDriver_SetNoItems(void *driver, unsigned char on)
{
    ((struct KartDriver *)driver)->noItems = on;
}

static inline void ItemEffectBus_ClearMaskI(ItemEffectBus *bus, ItemEffectMask mask)
{
    ItemEffectBus_Commit(bus, bus->mask & ~mask);
}

void ItemEffectBus_ApplyItemEventClear(ItemEffectBus *bus, unsigned int event)
{
    unsigned int bits = 0;

    bus->slipYawRate = 0.0f;
    switch (event) {
    case ITEM_TERESA:
    case ITEM_HARISENBON:
    case ITEM_GABYOU:
    case ITEM_NEBANEBA_OIL:
    case 0x4B:
    case ITEM_PIE:
    case ITEM_ONBORO_HANDLE:
    case ITEM_DEKATIBI_TIYA:
    case ITEM_KAKUKAKU_TIYA:
    case 0x8D:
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
        KartDriver_SetNoItems(bus->driver, 0);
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
    case 0x35:
    case ITEM_TARU:
    case ITEM_GOROGOR_TAMAGO:
    case ITEM_MIDORI_KOURA:
    case ITEM_BLACK_KOURA:
    case ITEM_GOLD_KOURA:
    case 0x45:
    case ITEM_WANWAN:
    case 0x4F:
    case ITEM_FIRE_BALL_M:
    case ITEM_FIRE_BALL_L:
    case ITEM_RARRY_X:
    case 0x63:
    case ITEM_PETIT_MONSTER:
    case 0x70:
    case ITEM_POOKA:
    case ITEM_SPANNER:
    case ITEM_NISE_MARIO_COIN:
    case ITEM_NEZUMI_BAKUDAN:
    case 0x11C:
    case 0x121:
        bus->slipYawRate = 0.0f;
        bits = kItemClearGroup_Bomb.bits;
        break;
    case ITEM_JUMP_FUUIN_MISILE:
        ItemEffectBus_ClearMaskI(bus, 0x800000ULL);
        break;
    case ITEM_AKIKAN:
        ItemEffectBus_ClearMaskI(bus, 0x0ULL);
        break;
    case ITEM_ITEM_FUUIN_MISILE:
        ItemEffectBus_ClearMaskI(bus, 0x40000000ULL);
        break;
    case ITEM_HANAKUSO_BAKUDAN:
        ItemEffectBus_ClearMaskI(bus, 0x1000000000ULL);
        break;
    case ITEM_RAKUGAKI_PEN:
        ItemEffectBus_ClearMaskI(bus, 0x800000000ULL);
        break;
    case ITEM_TRIPLE_RAKUGAKI_PEN:
        ItemEffectBus_ClearMaskI(bus, 0x800000000ULL);
        break;
    case ITEM_KINOKO_NO_KONA:
        ItemEffectBus_ClearMaskI(bus, 0x2000000000ULL);
        break;
    case ITEM_GUNYA_GUMMI:
        ItemEffectBus_ClearMaskI(bus, 0x100000000000ULL);
        break;
    case ITEM_USA_MIMI:
        ItemEffectBus_ClearMaskI(bus, 0x2000000000000ULL);
        break;
    case ITEM_HIGE_MISSILE:
        ItemEffectBus_ClearMaskI(bus, 0x4000000000000ULL);
        break;
    case ITEM_DODEKA_ENPITU:
        ItemEffectBus_ClearMaskI(bus, 0x8000000000000ULL);
        break;
    case ITEM_KAMEN:
        ItemEffectBus_ClearMaskI(bus, 0x10000000000000ULL);
        break;
    case ITEM_OJAMA_FRAME:
        ItemEffectBus_ClearMaskI(bus, 0x20000000000000ULL);
        break;
    case 0x68:
    case ITEM_BIKUURI_BALL:
        ItemEffectBus_ClearMaskI(bus, 0x4000000000ULL);
        break;
    case ITEM_SUPER_STAR:
        ItemEffectBus_ClearMaskI(bus, 0x800000000000ULL);
        break;
    case ITEM_MAGNET:
        ItemEffectBus_ClearMaskI(bus, 0x400000000000ULL);
        break;
    case ITEM_UNIBO:
        ItemEffectBus_ClearMaskI(bus, 0x1000000000000ULL);
        break;
    case ITEM_BANANA_TRAIN:
        ItemEffectBus_ClearMaskI(bus, 0x400200000000000ULL);
        break;
    case ITEM_PUMP:
        ItemEffectBus_ClearMaskI(bus, 0x40000000000ULL);
        break;
    case 0x9E:
        ItemEffectBus_ClearMaskI(bus, 0x80000000000ULL);
        break;
    default:
        return;
    }
    ItemEffectBus_ClearByTable8(bus, bits);
}


void ItemEffectBus_ApplyItemEventSet(ItemEffectBus *bus, unsigned int event, int mode);

void ItemEffectBus_ApplyItemEventSet(ItemEffectBus *bus, unsigned int event, int mode)
{
    ItemEffectMask add = 0;
    bus->actionMode = mode;
    ItemEffectBus_Commit(bus, bus->mask & 0x8FFFFFFFFFFFFFFFULL);
    switch (event) {
    case ITEM_KINOKO_NO_KONA:
        add = 0x0000002000000000ULL;
        break;
    case ITEM_HIGE_MISSILE:
        add = 0x0004000000000000ULL;
        break;
    case ITEM_DODEKA_ENPITU:
        add = 0x0008000000000000ULL;
        break;
    case ITEM_KAMEN:
        add = 0x0010000000000000ULL;
        break;
    case ITEM_OJAMA_FRAME:
        add = 0x0020000000000000ULL;
        break;
    case ITEM_HONOO_NO_MOTO:
    case 0x45:
    case ITEM_FIRE_BALL_M:
    case ITEM_FIRE_BALL_L:
    case 0x70:
        add = 0x0000000000080000ULL;
        break;
    case ITEM_TARAI:
    case ITEM_GOLD_TARAI:
    case ITEM_MAME_BLOCK:
        add = 0x0200000000000000ULL;
        break;
    case ITEM_HANAKUSO_BAKUDAN:
        add = 0x0000001000000000ULL;
        break;
    case ITEM_RAKUGAKI_PEN:
        add = 0x0000000800000000ULL;
        break;
    case ITEM_TRIPLE_RAKUGAKI_PEN:
        add = 0x0000000800000000ULL;
        break;
    case ITEM_TERESA:
        add = 0x0000000000000002ULL;
        break;
    case ITEM_HARISENBON:
        add = 0x0000000000000020ULL;
        break;
    case ITEM_GABYOU:
        add = 0x0000000000000020ULL;
        break;
    case 0x8D:
        add = 0x0000000000000020ULL;
        break;
    case ITEM_DEKATIBI_TIYA:
        add = 0x0000000000000008ULL;
        break;
    case ITEM_KAKUKAKU_TIYA:
        add = 0x0000000000000010ULL;
        break;
    case ITEM_PIE:
        add = 0x0000000000000200ULL;
        break;
    case 0x65:
        add = 0x0000000000000800ULL;
        break;
    case ITEM_ENRAKU:
        add = 0x0000000000000800ULL;
        break;
    case ITEM_NEBANEBA_OIL:
    case 0x4B:
        add = 0x0000000000040000ULL;
        break;
    case ITEM_RAI_UN:
        add = 0x0000000000200000ULL;
        break;
    case ITEM_YUKI_GUMO:
        add = 0x0000000000400000ULL;
        break;
    case ITEM_AMA_GUMO:
        add = 0x0000000000100000ULL;
        break;
    case 0x53:
        add = 0x0000000008000000ULL;
        break;
    case 0x68:
    case ITEM_BIKUURI_BALL:
        add = 0x0000004000000000ULL;
        break;
    case ITEM_AKIKAN:
        add = 0x0000000000000000ULL;
        break;
    case 0x67:
        add = 0x0000000200000000ULL;
        break;
    case ITEM_BOSS_GARAGA:
        add = 0x0000000400000000ULL;
        break;
    case ITEM_JUMP_FUUIN_MISILE:
        add = 0x0000000000800000ULL;
        break;
    case ITEM_GUNYA_GUMMI:
        add = 0x0000100000000000ULL;
        break;
    case ITEM_DENGEKI_STICK:
    case 0x11C:
        add = 0x0100000000020000ULL;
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
    case 0x35:
    case ITEM_TARU:
    case ITEM_GOROGOR_TAMAGO:
    case ITEM_MIDORI_KOURA:
    case ITEM_BLACK_KOURA:
    case ITEM_GOLD_KOURA:
    case ITEM_WANWAN:
    case 0x4F:
    case ITEM_RARRY_X:
    case 0x63:
    case ITEM_PETIT_MONSTER:
    case ITEM_POOKA:
    case ITEM_SPANNER:
    case ITEM_NISE_MARIO_COIN:
    case ITEM_NEZUMI_BAKUDAN:
    case 0x121:
        add = 0x0100000000000000ULL;
        break;
    case 0x9E:
        add = 0x0000080000000000ULL;
        break;
    case ITEM_ITEM_FUUIN_MISILE:
        add = 0x0000000040000000ULL;
        break;
    case ITEM_USA_MIMI:
        add = 0x0002000000000000ULL;
        break;
    case ITEM_KLAXON:
        add = 0x0000000000002000ULL;
        break;
    case ITEM_ONCHI_SPEAKER:
        add = 0x0000000002000000ULL;
        break;
    }
    add |= bus->mask;
    ItemEffectBus_Commit(bus, add);
}

int ItemEffectBus_ArmTornadoAndQuery(ItemEffectBus *bus, int id);

/* Native body; exception tables are compiler emitted. */
int ItemEffectBus_ArmTornadoAndQuery(ItemEffectBus *bus, int id)
{
    bus->tornadoCooldown = 1;
    ItemEffectBus_Commit(bus, bus->mask | 0x10001ULL);
    if (bus->mask & 0x40ULL) return 0;
    if (bus->mask & 0x400ULL) return 0;
    if (bus->mask & 0x80ULL) return 0;
    return (bus->mask & 0x100000000000000ULL) == 0;
}

void ItemEffectBus_ApplyItemConfirm(ItemEffectBus *bus, int item);

/* Native body; exception tables are compiler emitted. */
void ItemEffectBus_ApplyItemConfirm(ItemEffectBus *bus, int item)
{
    ItemEffectMask mask = bus->mask;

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
        mask = 0x0000008000000080ULL;
        break;
    case ITEM_TOUMEI_KINOKO:
        mask = 0x0000008000000000ULL;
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
        mask |= 0x140ULL;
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
    ItemEffectBus_Commit(bus, mask);
}

struct ItemEffectBus;
void ItemEffectBus_ClearMask(struct ItemEffectBus *bus, unsigned long long mask);

/* Native body; exception tables are compiler emitted. */
void ItemEffectBus_ClearMask(ItemEffectBus *bus, unsigned long long mask)
{
    ItemEffectBus_Commit(bus, bus->mask & ~mask);
}

void ItemEffectBus_OrMask(struct ItemEffectBus *bus, unsigned long long mask);

/* Native body; exception tables are compiler emitted. */
void ItemEffectBus_OrMask(struct ItemEffectBus *bus, unsigned long long mask)
{
    ItemEffectBus_Commit(bus, mask | bus->mask);
}

void ItemEffectBus_TickTornadoCooldown(ItemEffectBus *bus);

/* Native body; exception tables are compiler emitted. */
void ItemEffectBus_TickTornadoCooldown(ItemEffectBus *bus)
{
    ItemEffectMask clear = 0xC000000000000000ULL;

    if (bus->tornadoCooldown > 0) {
        bus->tornadoCooldown--;
    } else {
        clear |= kTornadoCooldownClearMask;
    }
    ItemEffectBus_Commit(bus, bus->mask & ~clear);
}

void ItemEffectBus_SnapshotAndClearSpawnFlags(ItemEffectBus *bus);

/* Native body; exception tables are compiler emitted. */
void ItemEffectBus_SnapshotAndClearSpawnFlags(ItemEffectBus *bus)
{
    bus->snapshot = bus->mask;
    ItemEffectBus_Commit(bus, bus->mask & 0xFFFFFFFFFFFF3EFFULL);
}

void ItemEffectBus_SnapshotAndFullReset(ItemEffectBus *bus);

/* Native body; exception tables are compiler emitted. */
void ItemEffectBus_SnapshotAndFullReset(ItemEffectBus *bus)
{
    bus->snapshot = bus->mask;
    ItemEffectBus_Commit(bus, bus->mask & 0xFD7FFFDC77FF14FEULL);
    bus->nextTarget = 0;
    bus->bonkPending = 0;
    bus->positionPending = 0;
    bus->position[0] = 0.0f;
    bus->position[1] = 0.0f;
    bus->position[2] = 0.0f;
}


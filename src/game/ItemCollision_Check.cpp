/* ItemCollision_Check (0x800DD1EC): resolve the item's hit-registry slot to
 * the kart it touched and classify the contact from the kart's status flags.
 * Returns 0 (no contact), 1 (hit), 2 (blocked/guarded), 3, or 5 (lost).
 * C++ for the virtual-call sequence (lwz r12; lwz r12, 0xC(r12)).
 * The team accessor mirrors the inline getter used by the hit path. */
#include "game/types/Vec.h"

#include "game/types/ItemClassEntry.h"
#include "game/types/ItemObject.h"
#include "game/types/ItemWorkCommon.h"
#include "game/ItemEffectBusPrivate.h"

struct ItemHitSink {
    virtual void f0();
    virtual void onHit(void *kart, int kind); /* vtable +0xC */
};

extern "C" {
extern ItemClassEntry g_itemDescriptorTable[];
extern void *lbl_806D10A0;

extern void *GetRaceContextPtr(void);
extern unsigned char *RaceContextSlot_GetIfAlive(void *ctx, int idx);
extern void SoundMgr_PlaySE_Positional(int se, Vec pos, int ch);
extern void ItemEffectBus_OrMask(void *bus, unsigned long long mask);
extern void ItemHit_CommonKnockdown(void *owner, int arg);
extern signed char ItemClass_GetFlagByte1(int idx);
extern void RankLog_OnOpponentDefeated(void *log, int team, int flag);
}


static inline void Timer_Tick(unsigned int *t)
{
    if (*t != 0) {
        (*t)--;
    }
}

static inline int ItemCollision_IsContactActive(ItemObject *self)
{
    ItemWorkCommon *w = (ItemWorkCommon *)self->work;
    int slot;
    float r;

    if (self == 0) {
        return 0;
    }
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
    *(float *)(RaceContextSlot_GetIfAlive(GetRaceContextPtr(), slot) + 0xA4) = r;
    if (*(int *)(RaceContextSlot_GetIfAlive(GetRaceContextPtr(), w->contactSlot) + 0x8) == 3) {
        if (w->contactState == 1) {
            return 1;
        }
        return 0;
    }
    return 0;
}

static inline KartDriver *ItemCollision_GetContactKart(ItemObject *self)
{
    ItemWorkCommon *w = (ItemWorkCommon *)self->work;
    int slot;

    if (self == 0) {
        return 0;
    }
    if (w->contactState == 0) {
        return 0;
    }
    slot = w->contactSlot;
    if (slot == -1) {
        return 0;
    }
    return *(KartDriver **)(RaceContextSlot_GetIfAlive(GetRaceContextPtr(), slot) + 0xB8);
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
        return 2;
    }
    if (st->mask & 0x0100000000000000ULL) {
        return 2;
    }
    if (st->mask & 0x40) {
        return 2;
    }
    if (st->mask & 0x400) {
        return 3;
    }
    if (st->mask & 0x80) {
        return 5;
    }
    return 1;
}

static inline void *RankLog_Get(void)
{
    if (lbl_806D10A0 == 0) {
        return 0;
    }
    return lbl_806D10A0;
}

static inline int ItemCollision_GetTeam(KartDriver *kart)
{
    return kart->slot;
}

static inline void ItemCollision_LogDefeat(ItemObject *self, int team)
{
    ItemWorkCommon *w = (ItemWorkCommon *)self->work;
    void *log = RankLog_Get();

    if (log != 0 && team >= 0 && team <= 3) {
        int t = w->driver->slot;
        RankLog_OnOpponentDefeated(log, t, ItemClass_GetFlagByte1(self->kind));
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
    ItemWorkCommon *w = (ItemWorkCommon *)self->work;
    KartDriver *kart;
    int result;
    ItemEffectBus *st;
    int team;

    if (self == 0) {
        return 0;
    }
    Timer_Tick((unsigned int *)(&w->hitCooldown));
    if (!ItemCollision_IsContactActive(self)) {
        return 0;
    }
    kart = ItemCollision_GetContactKart(self);
    if (kart == 0) {
        return 5;
    }
    result = ItemCollision_Classify(kart);
    st = kart->itemBus;
    if (self != 0 && kart != 0) {
        switch (result) {
        case 2:
            if (st->mask & 0x40) {
                SoundMgr_PlaySE_Positional(0xD4, self->position, 0);
            }
        case 3:
            if (st != 0) {
                ItemEffectBus_OrMask(st, 0x8000000000000000ULL);
            }
            break;
        case 1:
            if (w->active == 0 || w->hitCooldown != 0) {
                if (w->driver != 0) {
                    team = ItemCollision_GetTeam(w->driver);
                    if (team != kart->slot) {
                        ItemHit_CommonKnockdown(w->driver, *(int *)&kart->raceSlot);
                    }
                    (*(ItemHitSink **)&w->driver->itemBehavior)->onHit(kart, self->kind);
                    ItemCollision_LogDefeat(self, team);
                }
            }
            break;
        }
    }
    if (kart->goalReached != 0) {
        if (ItemCollision_IsRacer(kart)) {
            return 2;
        }
    }
    return result;
}

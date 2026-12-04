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
#include "game/types/ItemBehavior.h"
#include "game/types/ItemClassRow.h"
#include "game/types/ItemObject.h"
#include "game/types/RaceContextSlot.h"

extern "C" {
extern ItemClassRow g_itemClassTable[];
extern CameraView lbl_805DF3D0;
extern unsigned char g_finalLapCoinJumpEnabled;

extern RaceContextSlot *GetRaceContextPtr(void);
extern RaceContextSlot *RaceContextSlot_GetIfAlive(RaceContextSlot *ctx, int idx);
extern short ItemAlias_HitRemapLookup(int id);
extern int ItemAlias_SourceToDest(unsigned char id);
extern void *memcpy(void *dst, const void *src, size_t n);
extern void HitMessageOverlay_Show(void *owner, void *kart, int flag);
extern void KartSlot_RecordItemHit(void *kart, int kind, unsigned char cls);
extern void *KartDriver_GetKartRootMtx(void *kart);
extern void *KartDriver_GetJointByIdx(void *kart, int idx);
extern void Mtx44_GetTranslation_RowMajor(Vec *dst, void *mtx);
extern int JointByName_GetWorldPosition(Vec *out, void *slot, const char *name);
extern void Vec3_Copy(void *dst, const void *src);
extern void Vec3_Subtract_DestFirst(Vec *dst, const Vec *a, const Vec *b);
extern void Vec3_Add_DestFirst(Vec *dst, const Vec *a, const Vec *b);
extern float Vec3_Magnitude_Wrapper(const Vec *v);
extern float Vec3_HorizontalMagnitude(const Vec *v);
extern void Vec3_Scale(float s, Vec *dst, const Vec *src);
extern void Vec3_ScaleXZ(Vec *dst, const Vec *src, float s);
extern DrawEffect *DrawEffect_SpawnByType(unsigned char type);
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
    if (kart->visible_238 != 0) {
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
        hit = target->itemBehavior->onItemHit(self, -1);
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
        hit = target->itemBehavior->onItemHit(&copy, -1);
    }
    if (hit) {
        flag = 1;
        if (self->kind == 0x52 || self->kind == 0x53) {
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
        case 0:
            s = 1.0f;
            break;
        case 1:
            s = 1.0f;
            break;
        case 2:
            s = 1.1f;
            break;
        case 3:
            s = 1.0f;
            break;
        case 4:
            s = 1.2f;
            break;
        case 5:
            s = 1.0f;
            break;
        case 6:
            s = 1.2f;
            break;
        case 7:
            s = 1.0f;
            break;
        case 8:
            s = 1.0f;
            break;
        case 9:
            s = 1.0f;
            break;
        case 10:
            s = 1.0f;
            break;
        case 11:
            s = 1.0f;
            break;
        case 12:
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
        Vec3_Subtract_DestFirst(&d2, &lbl_805DF3D0.eye, &kp2);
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
typedef struct ItemStateEntity {
    unsigned char pad[0x10];
    unsigned long long flags;
} ItemStateEntity;

typedef struct KartItemIseView {
    unsigned char pad[0x304];
    ItemStateEntity *ise;
} KartItemIseView;

static inline unsigned char Ise_HasFlag(ItemStateEntity *ise, unsigned long long mask)
{
    if ((ise->flags & mask) == 0) {
        return 0;
    } else {
        return 1;
    }
}

int KartItem_QueryEffectStateFromIse(KartItemIseView *self)
{
    ItemStateEntity *ise = self->ise;
    unsigned char hit = Ise_HasFlag(ise, 0x0080000000000000ULL);

    if (hit) {
        return 2;
    }
    if (ise->flags & 0x0100000000000000ULL) {
        return 2;
    }
    if (ise->flags & 0x40ULL) {
        return 2;
    }
    if (ise->flags & 0x400ULL) {
        return 3;
    }
    if (ise->flags & 0x80ULL) {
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

struct ItemHandler {
    virtual void Slot08();
    virtual void OnHit(void *target, int kind);
};

#include "game/ItemEffectBusPrivate.h"

extern "C" {
void SoundMgr_PlaySE_Positional(int id, Vec pos, int flags);
void ItemEffectBus_OrMask(void *, unsigned long long mask);
void ItemHit_CommonKnockdown(void *owner, void *arg);
signed char ItemClass_GetFlagByte1(int kind);
void RankLog_OnOpponentDefeated(void *log, int team, int flag);
extern void *g_rankLog;
}

static inline void *RankLog_Get(void)
{
    void *log = g_rankLog;
    if (log == 0) {
        log = 0;
    }
    return log;
}

extern "C" void KartItem_ApplyEffectToTarget(unsigned char *item, unsigned char *target, int mode)
{
    ItemEffectBus *bus;

    if (item == 0 || target == 0) {
        return;
    }
    bus = *(ItemEffectBus **)(target + 0x304);
    switch (mode) {
    case 2:
        if (bus->mask & 0x40) {
            SoundMgr_PlaySE_Positional(0xD4, *(Vec *)(item + 0xA0), 0);
        }
    case 3:
        if (bus != 0) {
            ItemEffectBus_OrMask(bus, 0x8000000000000000ULL);
        }
        break;
    case 1: {
        int ownerTeam;
        unsigned char *owner;
        int team;
        void *log;

        if (*(signed char *)(item + 0x17C) && *(unsigned int *)(item + 0x178) == 0) {
            break;
        }
        owner = *(unsigned char **)(item + 0x184);
        if (owner == 0) {
            break;
        }
        team = *(int *)(owner + 0x1F4);
        if (team != *(int *)(target + 0x1F4)) {
            ItemHit_CommonKnockdown(owner, *(void **)(target + 0x248));
        }
        (*(ItemHandler **)(*(unsigned char **)(item + 0x184) + 0x308))->OnHit(target, *(int *)(item + 0x8));
        log = RankLog_Get();
        if (log != 0 && team >= 0 && team <= 3) {
            ownerTeam = *(int *)(*(unsigned char **)(item + 0x184) + 0x1F4);
            RankLog_OnOpponentDefeated(log, ownerTeam, ItemClass_GetFlagByte1(*(int *)(item + 0x8)));
        }
        break;
    }
    }
}
#ifdef __MWERKS__
#pragma cplusplus reset
#endif

#pragma cplusplus on

/* ---- ItemCollision_Check.cpp ---- */
/* ItemCollision_Check (0x800DD1EC): resolve the item's hit-registry slot to
 * the kart it touched and classify the contact from the kart's status flags.
 * Returns 0 (no contact), 1 (hit), 2 (blocked/guarded), 3, or 5 (lost).
 * C++ for the virtual-call sequence (lwz r12; lwz r12, 0xC(r12)).
 * The team accessor mirrors the inline getter used by the hit path. */
#include "game/ItemModelTables.h"
#include "game/types/ItemBehavior.h"
#include "game/types/RaceContextSlot.h"
#include "game/types/ItemObject.h"
#include "game/ItemEffectBusPrivate.h"

extern "C" {
extern void *g_rankLog;

extern RaceContextSlot *GetRaceContextPtr(void);
extern RaceContextSlot *RaceContextSlot_GetIfAlive(RaceContextSlot *slots, int idx);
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

static inline KartDriver *ItemCollision_GetContactKart(ItemObject *self)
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

static inline void *RankLog_GetReloaded(void)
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
    void *log = RankLog_GetReloaded();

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
    ItemWorkCommon *w;
    KartDriver *kart;
    int result;
    ItemEffectBus *st;
    int team;

    if (self == 0) {
        return 0;
    }
    w = &self->common;
    Timer_Tick(&w->hitCooldown);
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
                        ItemHit_CommonKnockdown(w->driver, kart->raceSlot);
                    }
                    w->driver->itemBehavior->onKartHit(kart, self->kind);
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


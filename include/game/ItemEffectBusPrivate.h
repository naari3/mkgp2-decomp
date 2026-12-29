#ifndef ITEM_EFFECT_BUS_PRIVATE_H
#define ITEM_EFFECT_BUS_PRIVATE_H

#include "game/ItemEffectFlags.h"

/* ItemEffectBus::actionMode while ITEMFX_PUNCTURE is set: the flat rear tyre. */
enum PunctureSide { PUNCTURE_BOTH, PUNCTURE_LEFT, PUNCTURE_RIGHT };

struct ItemEffectBus {
    struct KartDriver *driver;
    unsigned char bonkPending;
    unsigned char pad05[3];
    struct KartDriver *nextTarget; /* 0x08: the kart a held item (2E..31) moves on to; clEnemyThink::Collide stores the kart that pushed it */
    unsigned int pad0C;
    ItemEffectMask mask;
    ItemEffectMask snapshot;
    unsigned char positionPending;
    unsigned char pad21[3];
    float timer24;
    float slipYawRate;     /* yaw turned per frame by a slip or spin (horn, attract demo, hit posture, traps); above 4 degrees the skid effect shows */
    int actionMode;        /* PunctureSide; the other items pass one too, nothing reads it */
    float position[3];
    float bonkPosition[3];
    float leanAngle;       /* how far the kart leans, in radians (KartVisual); nothing reads it */
    int heldItemType;      /* the held item (GabyouItemHeld); passed to the rub star while ITEMFX_KIN_STUCK is set (KartVisual) */
    int struckFrames;
    ItemEffectBus(struct KartDriver *driver);
    /* Copied by value where the face effects test the hit bits
     * (*kart->itemBus). The copy the compiler would make has the same
     * assignments, but counts less towards the inlining limit: then
     * clEFacePolyEffect::Update takes in Start (tried 12-28). */
    ItemEffectBus(const ItemEffectBus &o) {
        driver = o.driver;
        bonkPending = o.bonkPending;
        nextTarget = o.nextTarget;
        mask = o.mask;
        snapshot = o.snapshot;
        positionPending = o.positionPending;
        timer24 = o.timer24;
        slipYawRate = o.slipYawRate;
        actionMode = o.actionMode;
        position[0] = o.position[0];
        position[1] = o.position[1];
        position[2] = o.position[2];
        bonkPosition[0] = o.bonkPosition[0];
        bonkPosition[1] = o.bonkPosition[1];
        bonkPosition[2] = o.bonkPosition[2];
        leanAngle = o.leanAngle;
        heldItemType = o.heldItemType;
        struckFrames = o.struckFrames;
    }
    ~ItemEffectBus();

    void Commit(ItemEffectMask mask);
    void ClearGroups(unsigned int flags);
    void RegisterBonkPosition(float x, float y, float z);
    void ApplyItemEventClear(unsigned int event);
    void ApplyItemEventSet(unsigned int event, int mode);
    int MarkItemStruck(int id);
    void ApplyItemConfirm(int item);
    void ClearMask(unsigned long long mask);
    void OrMask(unsigned long long mask);
    void TickStruckFrames();
    void SnapshotAndClearSpawnFlags();
    void SnapshotAndFullReset();
    /* 1 when any of `flags`' effects is on, else 0. */
    unsigned char HasFlag(ItemEffectMask flags) const {
        unsigned char result;
        if ((mask & flags) == 0) {
            result = 0;
        } else {
            result = 1;
        }
        return result;
    }
    /* The same for an effect that is on now or was in the last snapshot. */
    unsigned char HasOrHadFlag(ItemEffectMask flags) const {
        ItemEffectMask f = mask;
        f |= snapshot;
        if ((f & flags) == 0) {
            return 0;
        }
        return 1;
    }
    void GetPosition(float *const x, float *const y, float *const z) const;
    unsigned char ReactionChanged(int reaction);
};

#endif

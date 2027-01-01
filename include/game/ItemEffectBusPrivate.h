#ifndef ITEM_EFFECT_BUS_PRIVATE_H
#define ITEM_EFFECT_BUS_PRIVATE_H

#include "game/ItemEffectFlags.h"

/* ItemEffectBus::actionMode while ITEMFX_PUNCTURE is set: the flat rear tyre. */
enum PunctureSide { PUNCTURE_BOTH, PUNCTURE_LEFT, PUNCTURE_RIGHT };

struct ItemEffectBus {
    struct KartDriver *driver;
    unsigned char bonkPending;
    struct KartDriver *nextTarget; /* 0x08: the kart a held item (2E..31) moves on to; clEnemyThink::Collide stores the kart that pushed it */
    unsigned int pad0C;
    ItemEffectMask mask;
    ItemEffectMask snapshot;
    unsigned char positionPending;
    float unusedTimer;
    float slipYawRate;     /* yaw turned per frame by a slip or spin (horn, attract demo, hit posture, traps); above 4 degrees the skid effect shows */
    int actionMode;        /* PunctureSide; the other items pass one too, nothing reads it */
    float position[3];
    float bonkPosition[3];
    float lean;       /* how far the kart leans, in radians (KartVisual); nothing reads it */
    int stuckItemKind;      /* the germ or time bomb stuck to the kart, for the banner (clRubDisp) */
    int struckFrames;
    ItemEffectBus(struct KartDriver *driver);
    /* Copied by value where the face effects test the hit bits
     * (*kart->itemBus). The copy the compiler would make has the same
     * assignments, but counts less towards the inlining limit: then
     * clEFacePolyEffect::Update takes in Start (tried 12-28). */
    ItemEffectBus(const ItemEffectBus &other) {
        driver = other.driver;
        bonkPending = other.bonkPending;
        nextTarget = other.nextTarget;
        mask = other.mask;
        snapshot = other.snapshot;
        positionPending = other.positionPending;
        unusedTimer = other.unusedTimer;
        slipYawRate = other.slipYawRate;
        actionMode = other.actionMode;
        position[0] = other.position[0];
        position[1] = other.position[1];
        position[2] = other.position[2];
        bonkPosition[0] = other.bonkPosition[0];
        bonkPosition[1] = other.bonkPosition[1];
        bonkPosition[2] = other.bonkPosition[2];
        lean = other.lean;
        stuckItemKind = other.stuckItemKind;
        struckFrames = other.struckFrames;
    }
    ~ItemEffectBus();

    void Commit(ItemEffectMask mask);
    void ClearGroups(unsigned int flags);
    void RegisterBonkPosition(float x, float y, float z);
    void ApplyItemEventClear(unsigned int event);
    void ApplyItemEventSet(unsigned int event, int mode);
    bool MarkItemStruck(int id);
    void ApplyItemConfirm(int item);
    void ClearMask(unsigned long long mask);
    void OrMask(unsigned long long mask);
    void TickStruckFrames();
    void SnapshotAndClearSpawnFlags();
    void BeginFrame();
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

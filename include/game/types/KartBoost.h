#ifndef GAME_TYPES_KARTBOOST_H
#define GAME_TYPES_KARTBOOST_H

/* A kart's speed boost (Apply starts it, Tick runs it down and puts the
 * kart back in speed class 0). */
typedef struct KartBoost KartBoost;
struct KartMovement;
struct KartVisual;
struct clPlayCamera;
struct KartBoost {
    KartBoost(struct KartMovement *kart, struct KartVisual *body, struct clPlayCamera *camera, unsigned char isPlayer);
    ~KartBoost();
    void Reset();
    void Tick();
    void Apply(int level, float duration);
    unsigned int GetLevel();
    unsigned char IsActive();
    /* Back to the idle state. */
    void Clear() {
        duration = 0.0f;
        elapsed = 0.0f;
        level = 0;
    }
    /* 0x000 */ unsigned char isPlayer;  /* also shakes the camera */
    /* 0x001 */ unsigned char pad_001[0x3];
    /* 0x004 */ struct KartMovement *kart;
    /* 0x008 */ struct KartVisual *body;
    /* 0x00C */ struct clPlayCamera *camera;  /* the kart's play camera (boost zoom, height offset) */
    /* 0x010 */ float duration;  /* seconds */
    /* 0x014 */ float elapsed;
    /* 0x018 */ int level;       /* speed class while boosted, 0 = idle */

    /* 1 on the frame a drift has lasted long enough to shake */
    unsigned char CheckDriftShake(float driftTime);
};

/* car.cpp asks this whether a drift should shake the wheel; in the shipped
 * game it always says no. */

#endif /* GAME_TYPES_KARTBOOST_H */

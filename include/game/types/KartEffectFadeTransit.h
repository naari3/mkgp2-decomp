#ifndef GAME_TYPES_KARTEFFECTFADETRANSIT_H
#define GAME_TYPES_KARTEFFECTFADETRANSIT_H

/* A kart's speed boost (Apply starts it, Tick runs it down and puts the
 * kart back in speed class 0). */
typedef struct KartEffectFadeTransit KartEffectFadeTransit;
struct KartMovement;
struct TornadoEffect;
struct clPlayCamera;
struct KartEffectFadeTransit {
#ifdef __cplusplus
    KartEffectFadeTransit(struct KartMovement *kart, struct TornadoEffect *body, struct clPlayCamera *shadow, unsigned char isPlayer);
    ~KartEffectFadeTransit();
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
#endif
    /* 0x000 */ unsigned char isPlayer;  /* also shakes the camera */
    /* 0x001 */ unsigned char pad_001[0x3];
    /* 0x004 */ struct KartMovement *kart;
    /* 0x008 */ struct TornadoEffect *body;
    /* 0x00C */ struct clPlayCamera *shadow;  /* the kart's camera billboard */
    /* 0x010 */ float duration;  /* seconds */
    /* 0x014 */ float elapsed;
    /* 0x018 */ int level;       /* speed class while boosted, 0 = idle */
};

#endif /* GAME_TYPES_KARTEFFECTFADETRANSIT_H */

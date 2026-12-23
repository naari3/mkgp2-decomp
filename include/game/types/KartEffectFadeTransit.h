#ifndef GAME_TYPES_KARTEFFECTFADETRANSIT_H
#define GAME_TYPES_KARTEFFECTFADETRANSIT_H

/* A kart's speed boost (SpeedBoost_Apply starts it, KartEffectFadeTransit_Tick
 * runs it down and puts the kart back in speed class 0). */
typedef struct KartEffectFadeTransit KartEffectFadeTransit;
struct KartMovement;
#ifdef __cplusplus
struct TornadoEffect;
struct clPlayCamera;
#endif
struct KartEffectFadeTransit {
#ifdef __cplusplus
    KartEffectFadeTransit(struct KartMovement *, struct TornadoEffect *, struct clPlayCamera *, unsigned char);
    ~KartEffectFadeTransit();
#endif
    /* 0x000 */ unsigned char isPlayer;  /* also shakes the camera */
    /* 0x001 */ unsigned char pad_001[0x3];
    /* 0x004 */ struct KartMovement *kart;
    /* 0x008 */ void *body;
    /* 0x00C */ void *shadow;    /* ShadowBillboard */
    /* 0x010 */ float duration;  /* seconds */
    /* 0x014 */ float elapsed;
    /* 0x018 */ int level;       /* speed class while boosted, 0 = idle */
};

#endif /* GAME_TYPES_KARTEFFECTFADETRANSIT_H */

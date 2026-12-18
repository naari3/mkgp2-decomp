#ifndef GAME_TYPES_EFFECTSTATE_H
#define GAME_TYPES_EFFECTSTATE_H

struct EffectResource;
struct EffectKart;

/* A kart's timed speed effect: while `content` is set, the kart's speed is
 * `speed` and the counter runs; when the counter ends, the resource is
 * released and the kart's own speed applies again. */
typedef struct EffectState EffectState;
struct EffectState {
    /* 0x000 */ struct EffectKart *kart;
    /* 0x004 */ unsigned char pad_004[0x8];
    /* 0x00C */ int target;
    /* 0x010 */ int current;
    /* 0x014 */ int step;
    /* 0x018 */ unsigned char ramping;
    /* 0x019 */ unsigned char pad_019[0x3];
    /* 0x01C */ int content;
    /* 0x020 */ struct EffectResource *resource;
    /* 0x024 */ unsigned char pad_024[0x20];
    /* 0x044 */ float speed;
};

#endif /* GAME_TYPES_EFFECTSTATE_H */

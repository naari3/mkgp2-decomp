#ifndef GAME_TYPES_DUSTEFFECT_H
#define GAME_TYPES_DUSTEFFECT_H

/* The dust streamer effects' DrawEffect record (KartFxDust.cpp spawns
 * seven pieces, KartFxDustPiece.cpp ticks them). Only observed fields. */
struct DustVec3 { float x, y, z; };
struct DustKartState {
    unsigned char pad00[0x10];
    unsigned long long bits;
};
struct DustKart {
    unsigned char pad00[0x238];
    int visible;
    unsigned char pad23c[0xc8];
    DustKartState *state;
};
struct DustEffect {
    unsigned char pad00[0x10];
    int index;
    unsigned char slot[0x14];
    unsigned char visible;
    unsigned char pad29[3];
    float lifetime;
    unsigned char pad30[0x5c];
    DustVec3 position;
    unsigned char pad98[0xc];
    DustVec3 velocity;
    float scale;
    signed char phase, subphase;
    unsigned char padb6[0x66];
    DustKart *kart;
    unsigned char pad120[0x30];
    float growth, stretch;
    unsigned char pad158[0x28];
    unsigned int delay, triggerDelay, timer2, timer3;
};

#endif /* GAME_TYPES_DUSTEFFECT_H */

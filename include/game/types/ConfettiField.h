#ifndef GAME_TYPES_CONFETTIFIELD_H
#define GAME_TYPES_CONFETTIFIELD_H

/*
 * The confetti that falls over the attract demo, the accolade screen, the
 * challenge result and the ending: 72 spinning quads, game/ConfettiField.cpp.
 * 0x24 bytes. The scenes `new` one and drive it through the C names of its
 * methods (ConfettiField_Update, ConfettiField_Draw, ConfettiField_dtor).
 *
 * game/ConfettiField.cpp defines CONFETTIFIELD_RAND (and declares the two
 * random tables) for the inline table readers.
 */
struct Confetti;

struct ConfettiField {
    int rand64Idx;       /* position in the 64-entry random table */
    int rand48Idx;       /* position in the 48-entry random table */
    float size;          /* half the edge of a piece */
    int spawnInterval;   /* frames between two new pieces */
    float spinSpeed;
    float swaySpeed;     /* sideways drift */
    float fallSpeed;
    Confetti *pieces;    /* 72 */
    int timer;           /* frames until the next piece */

    ConfettiField();
    ~ConfettiField();
    void Draw();
    void Update();
#ifdef CONFETTIFIELD_RAND
    float Rand48() {
        if (++rand48Idx >= 48) {
            rand48Idx = 0;
        }
        return g_randTable48[rand48Idx];
    }
    float Rand64() {
        if (++rand64Idx >= 64) {
            rand64Idx = 0;
        }
        return g_randTable64[rand64Idx];
    }
#endif
};

#endif /* GAME_TYPES_CONFETTIFIELD_H */

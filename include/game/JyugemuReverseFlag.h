#ifndef GAME_JYUGEMUREVERSEFLAG_H
#define GAME_JYUGEMUREVERSEFLAG_H

/* Declarations of this unit's functions that other units call (written
 * by tools/owner_header.py from the callers' own declarations). */

struct clNormal3D;

/* Lakitu's "reverse" warning sign over the player's kart (0x14 bytes,
 * src/game/JyugemuReverseFlag.cpp; the members keep their Jyugemu_ReverseFlag_*
 * names through tools/extab_user_renames.json). */
struct KartDriver;
struct JyugemuReverseFlag {
    clNormal3D *model;
    KartDriver *driver;
    unsigned char state;
    int timer;
    float phase;

    static void SetEnable(unsigned char enable);
    JyugemuReverseFlag(struct KartDriver *driver);
    ~JyugemuReverseFlag();
    int Tick();
    int Render();
    void SetReversing(unsigned char reversing); /* 1 while the kart drives the wrong way: the flag shows after 180 frames */
};

#endif /* GAME_JYUGEMUREVERSEFLAG_H */

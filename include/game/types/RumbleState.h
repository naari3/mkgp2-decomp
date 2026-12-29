#ifndef GAME_TYPES_RUMBLESTATE_H
#define GAME_TYPES_RUMBLESTATE_H

/* The rumble (lamp) controller state, 0x20 bytes, allocated by
 * InitRumbleController (game/Rumble.cpp). */
struct RumbleState {
    /* 0x000 */ unsigned char useJvs;
    /* 0x001 */ bool base[2];
    /* 0x003 */ bool out[2];
    /* 0x005 */ char pad_005[0x3];
    /* 0x008 */ unsigned int mode[2];
    /* 0x010 */ int duration[2];
    /* 0x018 */ int timer[2];
    inline RumbleState(int useJvs);
    ~RumbleState();
    static void operator delete(void *p);
    void Apply();
    void Tick();
};

#endif /* GAME_TYPES_RUMBLESTATE_H */

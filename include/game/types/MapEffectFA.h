#ifndef GAME_TYPES_MAPEFFECTFA_H
#define GAME_TYPES_MAPEFFECTFA_H

#include "game/types/Vec.h"
#include "game/types/HSD_JObj.h"

/* Kamek casting a spell (KPC_kameck.dat with magic_stick / magic_pink /
 * magic_white, 0xBC bytes): src/game/mapeffect/MapEffectFA.cpp. clKPTrap gives one to each trap that
 * grows. Update / Draw are its frame. */
struct MapEffectPart {
    HSD_JObj *joint;
    int frame;
    float time, opacity, scale, spin; /* the current key values (EffectKey) */
};
struct MapEffectFA {
    /* Idle until active, the appear fade, the cast (it releases at phase
     * 210, the sound plays once), the fade out; LOOP is never entered. */
    enum State {
        STATE_IDLE = 0,
        STATE_APPEAR = 1,
        STATE_LOOP = 2,
        STATE_CAST = 3,
        STATE_FADE_OUT = 4
    };
    Vec position;
    float radius;
    unsigned char active, released;
    char pad12[2];
    int state;  /* enum State */
    float timer, phase, alpha, yaw;
    unsigned char soundPlayed;
    char pad29[3];
    MapEffectPart parts[6];
    MapEffectFA();
    ~MapEffectFA();
    void Update();
    void Draw();
};

#endif /* GAME_TYPES_MAPEFFECTFA_H */

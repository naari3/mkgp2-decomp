#ifndef GAME_TYPES_MAPEFFECTFA_H
#define GAME_TYPES_MAPEFFECTFA_H

#include "game/types/Vec3f.h"
#include "game/types/HSD_JObj.h"

/* The fairy map effect (magic_stick / magic_pink / magic_white, 0xBC bytes):
 * src/game/mapeffect/MapEffectFA.cpp. clKPTrap gives one to each trap that
 * grows. Update / Draw are its frame. */
struct MapEffectPart {
    HSD_JObj *joint;
    int frame;
    float time, x, scale, y;
};
struct MapEffectFA {
    Vec3f position;
    float radius;
    unsigned char active, released;
    char pad12[2];
    int state;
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

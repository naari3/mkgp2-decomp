#ifndef GAME_TYPES_ZONEVISIBILITY_H
#define GAME_TYPES_ZONEVISIBILITY_H

#include "game/types/Vec.h"

struct HSD_JObj;
struct Zone;
struct clNormal3D;

struct ZoneVolume;
struct ZoneDesc;

/* One zone of a ZoneVisibility: a trigger volume and the part mask shown
 * while the camera is in it; zones form a list (the inline members are
 * defined in ZoneVisibility.cpp). */
struct Zone {
    Zone *next;
    ZoneVolume *vol;
    unsigned int mask;
    int id;

    Zone(const ZoneDesc *desc, int id);
    ~Zone();
    unsigned char Contains(Vec *pos);
    void Append(Zone *zone);
    unsigned int GetMask() const { return mask; }
};

/* Which named parts of the course model are shown, by the zone the camera
 * is in (ZoneVisibility.cpp builds the zones from the course tables;
 * Update runs once a frame). `cur` is the camera's zone id,
 * which ModelDef.mask and clModelMgr test. */
typedef struct ZoneVisibility ZoneVisibility;
/* Shows or hides course joints by the floor zone the camera is in
 * (ZoneVisibility.cpp). */
struct ZoneVisibility {
    /* 0x000 */ struct Zone *zones;
    /* 0x004 */ struct HSD_JObj **joints;
    /* 0x008 */ int count;
    /* 0x00C */ int cur;
    ZoneVisibility(clNormal3D *model);
    ~ZoneVisibility();
    void Update();
};

#endif /* GAME_TYPES_ZONEVISIBILITY_H */

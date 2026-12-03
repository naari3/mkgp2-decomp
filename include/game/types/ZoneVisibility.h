#ifndef GAME_TYPES_ZONEVISIBILITY_H
#define GAME_TYPES_ZONEVISIBILITY_H

struct HSD_JObj;
struct Zone;
struct clNormal3D;

/* Which named parts of the course model are shown, by the zone the camera
 * is in (ZoneVisibility.cpp builds the zones from the course tables;
 * ZoneVisibility_Update runs once a frame). `cur` is the camera's zone id,
 * which ModelDef.mask and clModelMgr test. */
typedef struct ZoneVisibility ZoneVisibility;
struct ZoneVisibility {
    /* 0x000 */ struct Zone *zones;
    /* 0x004 */ struct HSD_JObj **joints;
    /* 0x008 */ int count;
    /* 0x00C */ int cur;
#ifdef __cplusplus
    ZoneVisibility(clNormal3D *model);
    ~ZoneVisibility();
#endif
};

#endif /* GAME_TYPES_ZONEVISIBILITY_H */

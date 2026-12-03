#ifndef GAME_TYPES_ZONEVOLUME_H
#define GAME_TYPES_ZONEVOLUME_H

#include "game/types/Vec3.h"

/* One trigger zone as stored in the course tables: four corners, the zone
 * flags (4 = exact quad, else a box) and its vertical extent. */
struct ZoneSrc {
    Vec3 p[4];
    unsigned int flags;
    float top;
    float bottom;
};

struct clAreaData;

/* A trigger volume: a chain of clAreaData zones built from `count`
 * ZoneSrc records (ZoneList.c). Contains/Draw are defined there under
 * their mangled names. */
struct ZoneVolume {
    clAreaData *head;
    ZoneVolume(const ZoneSrc *src, int count);
    ~ZoneVolume();
    unsigned char Contains(Vec3 *pos);
    void Draw();
};

#endif /* GAME_TYPES_ZONEVOLUME_H */

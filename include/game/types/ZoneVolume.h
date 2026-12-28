#ifndef GAME_TYPES_ZONEVOLUME_H
#define GAME_TYPES_ZONEVOLUME_H

#include "game/types/Vec.h"

/* One trigger zone as stored in the course tables: four corners, the zone
 * flags (4 = exact quad, else a box) and its vertical extent. */
struct ZoneSrc {
    Vec p[4];
    unsigned int flags;
    float top;
    float bottom;
};

struct clAreaData;

/* A trigger volume: a chain of clAreaData zones built from `count`
 * ZoneSrc records (clAreaData.cpp). */
struct ZoneVolume {
    clAreaData *head;
    ZoneVolume(const ZoneSrc *src, int count);
    ~ZoneVolume();
    unsigned char Contains(Vec *pos);
    void Draw();

    void Build(const ZoneSrc *src, int count);
};

#endif /* GAME_TYPES_ZONEVOLUME_H */

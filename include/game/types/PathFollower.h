#ifndef GAME_TYPES_PATHFOLLOWER_H
#define GAME_TYPES_PATHFOLLOWER_H

/* A computer kart's position on the course paths (PathFollower.cpp):
 * which path it follows, the cursor on it and the waypoint it is heading
 * for. clEnemyRunInterface owns one. C++ only. */
extern "C++" { /* includers may wrap this header in extern "C" */
#include <memory>
}
#include "game/types/PathCursor.h"

struct KartDriver;

struct FollowerCursor : PathCursor {
    FollowerCursor(void *);
    ~FollowerCursor();
};
struct PathFollower {
    /* mode: the kind of the course path rule (PathRule_GetKind) the kart
     * follows now; it drops back to RULE_NONE when the condition ends.
     * Laps count from 1; "behind" and "ahead" compare with the player. */
    enum Rule {
        RULE_NONE = -1,
        RULE_BEHIND_PLAYER = 0,
        RULE_AHEAD_OF_PLAYER = 1,
        RULE_FINAL_LAP = 2,
        RULE_FIRST_LAP = 3,
        RULE_SECOND_TO_LAST_LAP = 4
    };
    KartDriver *driver;
    int index;
    int path;
    std::auto_ptr<FollowerCursor> cursor;
    int cooldown;
    int rank;                   /* the race position the path was last chosen for; -1 makes Update choose again */
    int mode;
    int requested;
    PathFollower(KartDriver *, int);
    ~PathFollower();
    void RequestPath(int value);
    int FindNearestWaypoint(float x, float y, float z, float maxDist);
    Waypoint *GetWaypointAhead(int offset);
    FollowerCursor *GetCursor();
    int GetWaypointIndex() const;
    int GetPath();
    void SetWaypointIndex(int index);
    void AdvanceWaypoint();
    void Update();
    void ResetFollower();
};

#endif /* GAME_TYPES_PATHFOLLOWER_H */

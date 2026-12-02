#include "game/types/reg_args.h"
/*
 * RivalRun_PathFollowerInit @ 0x80137588 (size 0x50): resets a rival's
 * path follower (RRPathFollower) to request a waypoint search on lane 0,
 * then lets RivalRun_UpdatePathFollower fill in the target, direction and
 * end distance on the same frame. Returns the follower for chained init.
 * Callers pass the position in r4; it is forwarded untouched.
 */
#include "game/types/RRPathFollower.h"

extern void RivalRun_UpdatePathFollower(RRPathFollower *self MORE_REG_ARGS1(const void *pos));

#pragma exceptions on
RRPathFollower *RivalRun_PathFollowerInit(RRPathFollower *self MORE_REG_ARGS1(const void *pos)) { /* callers pass the position in r4; it is forwarded untouched */
    self->needsSearch = 1;
    self->lane = 0;
    self->route = 0;
    self->seg = 0;
    self->endDist = 0.0f;
    RivalRun_UpdatePathFollower(self MORE_REG_ARGS1(pos));
    return self;
}
#pragma exceptions reset

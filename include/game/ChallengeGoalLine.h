#ifndef GAME_CHALLENGEGOALLINE_H
#define GAME_CHALLENGEGOALLINE_H

#include "dolphin/mtx.h"

/* The direction from `from` to `to`, and its normal in the ground plane. */
static inline void GoalLine_FindNormal(const Vec *from, const Vec *to, Vec &dir, Vec &normal) {
    PSVECSubtract(to, from, &dir);
    PSVECNormalize(&dir, &dir);
    normal.x = -dir.z;
    normal.y = dir.y;
    normal.z = dir.x;
}

/* The goal line of a challenge: two end points, the direction from the first
 * to the second and its normal in the ground plane, which points past the
 * goal. ASSUMED: the name; clCGamePC and clCGameWC share it. */
struct ChallengeGoalLine {
    Vec a;
    Vec b;
    Vec dir;
    Vec normal;
    ChallengeGoalLine(float ax, float ay, float az, float bx, float by, float bz) {
        a.x = ax;
        a.y = ay;
        a.z = az;
        b.x = bx;
        b.y = by;
        b.z = bz;
        GoalLine_FindNormal(&a, &b, dir, normal);
    }
    bool IsPassed(Vec *pos) {
        Vec rel;
        PSVECSubtract(pos, &a, &rel);
        return PSVECDotProduct(&rel, &normal) > 0.0f;
    }
};

#endif /* GAME_CHALLENGEGOALLINE_H */

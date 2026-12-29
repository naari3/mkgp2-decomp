/*
 * The AI path follower @ 0x801DB994..0x801DC510: the small accessors, the
 * update and init, and the static initializer of the two cooldown
 * constants that closes the unit.
 */
#include "game/types/KartDriver.h"
#include "game/GameIds.h"
#include "game/ThinkBoxCreate.h"
#include "game/types/AIPairRecord.h"
#include "game/clEnemyParam.h"
#include "game/EnemyParamAux.h"
#include "game/PathCursor.h"
#include "game/clGame.h"
#include "game/RaceClock.h"
#include "game/types/PathCursor.h"
#include "game/MathLib.h"
#include "game/types/PathFollower.h"
#include "game/PathData.h"
#include "game/KartItem.h"

#include <game/PathCursor.h>

static inline void FollowerLocate(PathCursor *cursor, Vec *position)
{
    cursor->SetIndex(cursor->FindNearest(0, position->x, position->y, position->z, 400.0f));
}

extern "C" {
extern const int g_pathFollowerCooldown;
}

/* Puts the cursor on the follower's path (making it the first time), at the
 * point nearest the kart, and steps it on once. */
inline void PathFollower::ResetFollower() {
    Waypoint *pathData = PathData::Get()->GetByContext(path);
    if (cursor.get()) {
        cursor->ResetToPath(pathData);
    } else {
        cursor.reset(new PathCursor(pathData));
    }
    Vec position;
    Mtx44_GetTranslation_RowMajor(&position, driver->GetKartRootMtx());
    FollowerLocate(cursor.get(), &position);
    cursor->Advance();
}

/* Built with -inline deferred, which generates the functions from the last to
 * the first: they stand in the reverse of their order in the image. */
PathFollower::PathFollower(KartDriver *owner, int id) {
    driver = owner;
    index = id;
    rank = driver->rank;
    path = PathVariant_Select(rank);
    ResetFollower();
    mode = RULE_NONE;
    cooldown = 0;
    requested = -1;
}

PathFollower::~PathFollower() {}

/* GP only: picks the racing line a CPU kart follows. A course rule can
 * force a path while its condition holds (behind or ahead of the player,
 * first, second-to-last or final lap); otherwise the path is the one for the
 * kart's current rank. After a switch it waits g_pathFollowerCooldown frames.
 * A rule that stops holding only clears the mode; the rank path comes back
 * on the next frame. */
void PathFollower::Update() {
    if (g_gameMode != GAMEMODE_GP) {
        return;
    }
    if (cooldown > 0) {
        cooldown--;
        return;
    }
    if (requested != -1) {
        path = requested;
        ResetFollower();
        requested = -1;
        cooldown = g_pathFollowerCooldown;
    }
    AIPairRecord *input = &g_aiPairRecords[index];
    switch (mode) {
    case RULE_BEHIND_PLAYER:
        if (input->rankDifference < 0) {
            mode = RULE_NONE;
            rank = -1;
        }
        return;
    case RULE_AHEAD_OF_PLAYER:
        if (input->rankDifference > 0) {
            mode = RULE_NONE;
            rank = -1;
        }
        return;
    case RULE_FINAL_LAP:
        if (g_totalLaps - driver->lap != 0) {
            mode = RULE_NONE;
            rank = -1;
        }
        return;
    case RULE_FIRST_LAP:
        if (g_totalLaps - 1 != g_totalLaps - driver->lap) {
            mode = RULE_NONE;
            rank = -1;
        }
        return;
    case RULE_SECOND_TO_LAST_LAP:
        if (g_totalLaps - driver->lap != 1) {
            mode = RULE_NONE;
            rank = -1;
        }
        return;
    }
    int candidate = PathRule_FindNext(rank, -1);
    while (candidate != -1) {
        switch (PathRule_GetKind(candidate)) {
        case RULE_BEHIND_PLAYER:
            if (input->rankDifference > 0) {
                mode = RULE_BEHIND_PLAYER;
                path = PathRule_GetPath(candidate);
                ResetFollower();
                cooldown = g_pathFollowerCooldown;
                return;
            }
            break;
        case RULE_AHEAD_OF_PLAYER:
            if (input->rankDifference < 0) {
                mode = RULE_AHEAD_OF_PLAYER;
                path = PathRule_GetPath(candidate);
                ResetFollower();
                cooldown = g_pathFollowerCooldown;
                return;
            }
            break;
        case RULE_FINAL_LAP:
            if (g_totalLaps - driver->lap == 0) {
                mode = RULE_FINAL_LAP;
                path = PathRule_GetPath(candidate);
                ResetFollower();
                cooldown = g_pathFollowerCooldown;
                return;
            }
            break;
        case RULE_FIRST_LAP:
            if (g_totalLaps - 1 == g_totalLaps - driver->lap) {
                mode = RULE_FIRST_LAP;
                path = PathRule_GetPath(candidate);
                ResetFollower();
                cooldown = g_pathFollowerCooldown;
                return;
            }
            break;
        case RULE_SECOND_TO_LAST_LAP:
            if (g_totalLaps - driver->lap == 1) {
                mode = RULE_SECOND_TO_LAST_LAP;
                path = PathRule_GetPath(candidate);
                ResetFollower();
                cooldown = g_pathFollowerCooldown;
                return;
            }
            break;
        }
        candidate = PathRule_FindNext(rank, candidate);
    }
    if (rank != driver->rank) {
        rank = driver->rank;
        path = PathVariant_Select(rank);
        ResetFollower();
    }
}

void PathFollower::AdvanceWaypoint() { cursor->Advance(); }

void PathFollower::SetWaypointIndex(int index) { cursor->SetIndex(index); }

int PathFollower::GetPath() { return path; }

int PathFollower::GetWaypointIndex() const { return cursor->GetCurrentIndex(); }

PathCursor *PathFollower::GetCursor() { return cursor.get(); }

Waypoint *PathFollower::GetWaypointAhead(int offset) {
    PathCursor *path = cursor.get();
    int total = path->GetTotalCount();
    return path->GetWaypointPtr((offset + path->GetTotalCount()) % total);
}

int PathFollower::FindNearestWaypoint(float x, float y, float z, float maxDist) {
    return cursor->FindNearest(0, x, y, z, maxDist);
}

void PathFollower::RequestPath(int value) { requested = value; }

/*
 * The two cooldown lengths of the path follower in frames (static
 * initializer at 0x801DC4DC, after the PathFollower constructor and destructor).
 * PathFollower::Update reads the first one across stores, which only a
 * const object allows: constants initialised from calls the compiler could
 * not fold. Nothing reads the second.
 */

extern const int g_pathFollowerCooldown = PathFollower_GetCooldownSeconds() * 60;
extern const int g_pathFollowerCooldown2 = PathFollower_GetCooldown2Seconds() * 60;

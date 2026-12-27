/*
 * The AI path follower @ 0x801DB994..0x801DC510: the small accessors, the
 * update and init, and the static initializer of the two cooldown
 * constants that closes the unit.
 */
#include "game/PathFollowerPrivate.h"
#include "game/types/KartDriver.h"
#include "game/GameIds.h"
#include "game/ThinkBoxCreate.h"
#include "game/types/AIPairRecord.h"

extern "C" {
#include "game/PathCursor.h"
}

void PathFollower::RequestPath(int value) { requested = value; }

int PathFollower::FindNearestWaypoint(float x, float y, float z, float maxDist) {
    return Waypoint_FindNearest(cursor.get(), 0, x, y, z, maxDist);
}

Waypoint *PathFollower::GetWaypointAhead(int offset) {
    FollowerCursor *path = cursor.get();
    int total = Path_GetTotalCount(path);
    return Path_GetWaypointPtr(path, (offset + Path_GetTotalCount(path)) % total);
}

FollowerCursor *PathFollower::GetCursor() { return cursor.get(); }

int PathFollower::GetWaypointIndex() const { return Path_GetCurrentIndex(cursor.get()); }

int PathFollower::GetPath() { return path; }

void PathFollower::SetWaypointIndex(int index) { PathCursor_SetIndex(cursor.get(), index); }

void PathFollower::AdvanceWaypoint() { Waypoint_Advance(cursor.get()); }
#include "game/clEnemyParam.h"
extern "C" {
#include "game/clGame.h"
extern int g_totalLaps; /* no unit defines the race timers yet (docs/open_work.md) */
extern const int g_pathFollowerCooldown;
}

static inline void ResetFollower(PathFollower *self) {
    void *pathData = PathData_GetByContext(PathFollower_EnsureGlobalAlloc(), self->path);
    if (self->cursor.get()) {
        PathCursor_ResetToPath(self->cursor.get(), pathData);
    } else {
        self->cursor.reset(new FollowerCursor(pathData));
    }
    Vec position;
    Mtx44_GetTranslation_RowMajor(&position, self->driver->GetKartRootMtx());
    FollowerLocate(self->cursor.get(), &position);
    Waypoint_Advance(self->cursor.get());
}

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
        ResetFollower(this);
        requested = -1;
        cooldown = g_pathFollowerCooldown;
    }
    AIPairRecord *input = &g_aiPairRecords[index];
    switch (mode) {
    case RULE_BEHIND_PLAYER:
        if (input->rankDifference < 0) {
            mode = RULE_NONE;
            selection = -1;
        }
        return;
    case RULE_AHEAD_OF_PLAYER:
        if (input->rankDifference > 0) {
            mode = RULE_NONE;
            selection = -1;
        }
        return;
    case RULE_FINAL_LAP:
        if (g_totalLaps - driver->lap != 0) {
            mode = RULE_NONE;
            selection = -1;
        }
        return;
    case RULE_FIRST_LAP:
        if (g_totalLaps - 1 != g_totalLaps - driver->lap) {
            mode = RULE_NONE;
            selection = -1;
        }
        return;
    case RULE_SECOND_TO_LAST_LAP:
        if (g_totalLaps - driver->lap != 1) {
            mode = RULE_NONE;
            selection = -1;
        }
        return;
    }
    int candidate = PathRule_FindNext(selection, -1);
    while (candidate != -1) {
        switch (PathRule_GetKind(candidate)) {
        case RULE_BEHIND_PLAYER:
            if (input->rankDifference > 0) {
                mode = RULE_BEHIND_PLAYER;
                path = PathRule_GetPath(candidate);
                ResetFollower(this);
                cooldown = g_pathFollowerCooldown;
                return;
            }
            break;
        case RULE_AHEAD_OF_PLAYER:
            if (input->rankDifference < 0) {
                mode = RULE_AHEAD_OF_PLAYER;
                path = PathRule_GetPath(candidate);
                ResetFollower(this);
                cooldown = g_pathFollowerCooldown;
                return;
            }
            break;
        case RULE_FINAL_LAP:
            if (g_totalLaps - driver->lap == 0) {
                mode = RULE_FINAL_LAP;
                path = PathRule_GetPath(candidate);
                ResetFollower(this);
                cooldown = g_pathFollowerCooldown;
                return;
            }
            break;
        case RULE_FIRST_LAP:
            if (g_totalLaps - 1 == g_totalLaps - driver->lap) {
                mode = RULE_FIRST_LAP;
                path = PathRule_GetPath(candidate);
                ResetFollower(this);
                cooldown = g_pathFollowerCooldown;
                return;
            }
            break;
        case RULE_SECOND_TO_LAST_LAP:
            if (g_totalLaps - driver->lap == 1) {
                mode = RULE_SECOND_TO_LAST_LAP;
                path = PathRule_GetPath(candidate);
                ResetFollower(this);
                cooldown = g_pathFollowerCooldown;
                return;
            }
            break;
        }
        candidate = PathRule_FindNext(selection, candidate);
    }
    if (selection != driver->rank) {
        selection = driver->rank;
        path = PathVariant_Select(selection);
        ResetFollower(this);
    }
}

PathFollower::~PathFollower() {}

PathFollower::PathFollower(KartDriver *owner, int id) {
    driver = owner;
    index = id;
    selection = driver->rank;
    path = PathVariant_Select(selection);
    void *pathData = PathData_GetByContext(PathFollower_EnsureGlobalAlloc(), path);
    if (cursor.get()) {
        PathCursor_ResetToPath(cursor.get(), pathData);
    } else {
        cursor.reset(new FollowerCursor(pathData));
    }
    Vec position;
    Mtx44_GetTranslation_RowMajor(&position, driver->GetKartRootMtx());
    FollowerLocate(cursor.get(), &position);
    Waypoint_Advance(cursor.get());
    mode = RULE_NONE;
    cooldown = 0;
    requested = -1;
}

/*
 * The two cooldown lengths of the path follower in frames (static
 * initializer at 0x801DC4DC, after the PathFollower constructor and destructor).
 * PathFollower::Update reads the first one across stores, which only a
 * const object allows: constants initialised from calls the compiler could
 * not fold. Nothing reads the second.
 */
#include "game/EnemyParamAux.h"

extern const int g_pathFollowerCooldown = PathFollower_GetCooldownSeconds() * 60;
extern const int g_pathFollowerCooldown2 = PathFollower_GetCooldown2Seconds() * 60;

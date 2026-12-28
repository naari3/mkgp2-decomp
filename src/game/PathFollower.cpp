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
#include "game/clEnemyParam.h"
#include "game/EnemyParamAux.h"

extern "C" {
#include "game/PathCursor.h"
}

extern "C" {
#include "game/clGame.h"
#include "game/RaceClock.h"
extern const int g_pathFollowerCooldown;
}

static inline void ResetFollower(PathFollower *self) {
    void *pathData = PathData::Get()->GetByContext(self->path);
    if (self->cursor.get()) {
        self->cursor.get()->ResetToPath((Waypoint *)pathData);
    } else {
        self->cursor.reset(new FollowerCursor(pathData));
    }
    Vec position;
    Mtx44_GetTranslation_RowMajor(&position, self->driver->GetKartRootMtx());
    FollowerLocate(self->cursor.get(), &position);
    self->cursor->Advance();
}

/* Built with -inline deferred, which generates the functions from the last to
 * the first: they stand in the reverse of their order in the image. */
PathFollower::PathFollower(KartDriver *owner, int id) {
    driver = owner;
    index = id;
    rank = driver->rank;
    path = PathVariant_Select(rank);
    void *pathData = PathData::Get()->GetByContext(path);
    if (cursor.get()) {
        cursor.get()->ResetToPath((Waypoint *)pathData);
    } else {
        cursor.reset(new FollowerCursor(pathData));
    }
    Vec position;
    Mtx44_GetTranslation_RowMajor(&position, driver->GetKartRootMtx());
    FollowerLocate(cursor.get(), &position);
    cursor->Advance();
    mode = RULE_NONE;
    cooldown = 0;
    requested = -1;
}

PathFollower::~PathFollower() {}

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
        candidate = PathRule_FindNext(rank, candidate);
    }
    if (rank != driver->rank) {
        rank = driver->rank;
        path = PathVariant_Select(rank);
        ResetFollower(this);
    }
}

void PathFollower::AdvanceWaypoint() { cursor->Advance(); }

void PathFollower::SetWaypointIndex(int index) { cursor->SetIndex(index); }

int PathFollower::GetPath() { return path; }

int PathFollower::GetWaypointIndex() const { return cursor->GetCurrentIndex(); }

FollowerCursor *PathFollower::GetCursor() { return cursor.get(); }

Waypoint *PathFollower::GetWaypointAhead(int offset) {
    FollowerCursor *path = cursor.get();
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

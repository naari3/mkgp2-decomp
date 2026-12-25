/*
 * The AI path follower @ 0x801DB994..0x801DC510: the small accessors, the
 * update and init, and the static initializer of the two cooldown
 * constants that closes the unit.
 */
#include "game/PathFollowerPrivate.h"
#include "game/GameIds.h"
#include "game/ThinkBoxCreate.h"
#include "game/types/AIPairRecord.h"

extern "C" {
int Path_GetTotalCount(PathCursor *path);
Waypoint *Path_GetWaypointPtr(PathCursor *path, int idx);
int Path_GetCurrentIndex(PathCursor *path);
}

void PathFollower::RequestPath(int value) {
    this->requested = value;
}

int PathFollower::FindNearestWaypoint(float x, float y, float z, float maxDist) {
    return Waypoint_FindNearest(this->cursor.get(), 0, x, y, z, maxDist);
}

Waypoint * PathFollower::GetWaypointAhead(int offset) {
    FollowerCursor *path = this->cursor.get();
    int total = Path_GetTotalCount(path);
    return Path_GetWaypointPtr(path, (offset + Path_GetTotalCount(path)) % total);
}

FollowerCursor * PathFollower::GetCursor() {
    return this->cursor.get();
}

int PathFollower::GetWaypointIndex() const {
    return Path_GetCurrentIndex(this->cursor.get());
}

int PathFollower::GetPath() {
    return this->path;
}

void PathFollower::SetWaypointIndex(int index) {
    PathCursor_SetIndex(this->cursor.get(), index);
}

void PathFollower::AdvanceWaypoint() {
    Waypoint_Advance(this->cursor.get());
}
extern "C" {
#include "game/clGame.h"
extern int g_totalLaps;
extern const int g_pathFollowerCooldown;
int PathRule_FindNext(int, int);
int PathRule_GetKind(int);
int PathRule_GetPath(int);
}

static inline void ResetFollower(PathFollower *self)
{
    void *data = PathData_GetByContext(PathFollower_EnsureGlobalAlloc(), self->path);
    if (self->cursor.get()) {
        PathCursor_ResetToPath(self->cursor.get(), data);
    } else {
        self->cursor.reset(new FollowerCursor(data));
    }
    Vec3 position;
    Mtx44_GetTranslation_RowMajor(&position, KartDriver_GetKartRootMtx(self->driver));
    FollowerLocate(self->cursor.get(), &position);
    Waypoint_Advance(self->cursor.get());
}

void PathFollower::Update() {
    if (g_gameMode != GAMEMODE_GP) return;
    if (this->cooldown > 0) {
        this->cooldown--;
        return;
    }
    if (this->requested != -1) {
        this->path = this->requested;
        ResetFollower(this);
        this->requested = -1;
        this->cooldown = g_pathFollowerCooldown;
    }
    AIPairRecord *input = &g_aiPairRecords[this->index];
    switch (this->mode) {
    case RULE_BEHIND_PLAYER:
        if (input->rankDifference < 0) {
            this->mode = RULE_NONE;
            this->selection = -1;
        }
        return;
    case RULE_AHEAD_OF_PLAYER:
        if (input->rankDifference > 0) {
            this->mode = RULE_NONE;
            this->selection = -1;
        }
        return;
    case RULE_FINAL_LAP:
        if (g_totalLaps - this->driver->lap != 0) {
            this->mode = RULE_NONE;
            this->selection = -1;
        }
        return;
    case RULE_FIRST_LAP:
        if (g_totalLaps - 1 != g_totalLaps - this->driver->lap) {
            this->mode = RULE_NONE;
            this->selection = -1;
        }
        return;
    case RULE_SECOND_TO_LAST_LAP:
        if (g_totalLaps - this->driver->lap != 1) {
            this->mode = RULE_NONE;
            this->selection = -1;
        }
        return;
    }
    int candidate = PathRule_FindNext(this->selection, -1);
    while (candidate != -1) {
        switch (PathRule_GetKind(candidate)) {
        case RULE_BEHIND_PLAYER:
            if (input->rankDifference > 0) {
                this->mode = RULE_BEHIND_PLAYER;
                this->path = PathRule_GetPath(candidate);
                ResetFollower(this);
                this->cooldown = g_pathFollowerCooldown;
                return;
            }
            break;
        case RULE_AHEAD_OF_PLAYER:
            if (input->rankDifference < 0) {
                this->mode = RULE_AHEAD_OF_PLAYER;
                this->path = PathRule_GetPath(candidate);
                ResetFollower(this);
                this->cooldown = g_pathFollowerCooldown;
                return;
            }
            break;
        case RULE_FINAL_LAP:
            if (g_totalLaps - this->driver->lap == 0) {
                this->mode = RULE_FINAL_LAP;
                this->path = PathRule_GetPath(candidate);
                ResetFollower(this);
                this->cooldown = g_pathFollowerCooldown;
                return;
            }
            break;
        case RULE_FIRST_LAP:
            if (g_totalLaps - 1 == g_totalLaps - this->driver->lap) {
                this->mode = RULE_FIRST_LAP;
                this->path = PathRule_GetPath(candidate);
                ResetFollower(this);
                this->cooldown = g_pathFollowerCooldown;
                return;
            }
            break;
        case RULE_SECOND_TO_LAST_LAP:
            if (g_totalLaps - this->driver->lap == 1) {
                this->mode = RULE_SECOND_TO_LAST_LAP;
                this->path = PathRule_GetPath(candidate);
                ResetFollower(this);
                this->cooldown = g_pathFollowerCooldown;
                return;
            }
            break;
        }
        candidate = PathRule_FindNext(this->selection, candidate);
    }
    if (this->selection != this->driver->rank) {
        this->selection = this->driver->rank;
        this->path = PathVariant_Select(this->selection);
        ResetFollower(this);
    }
}

PathFollower::~PathFollower() {
}

PathFollower::PathFollower(KartDriver *owner, int id)
{
    driver = owner;
    index = id;
    selection = driver->rank;
    path = PathVariant_Select(selection);
    void *data = PathData_GetByContext(PathFollower_EnsureGlobalAlloc(), path);
    if (cursor.get()) {
        PathCursor_ResetToPath(cursor.get(), data);
    } else {
        cursor.reset(new FollowerCursor(data));
    }
    Vec3 position;
    Mtx44_GetTranslation_RowMajor(&position, KartDriver_GetKartRootMtx(driver));
    FollowerLocate(cursor.get(), &position);
    Waypoint_Advance(cursor.get());
    mode = RULE_NONE;
    cooldown = 0;
    requested = -1;
}

/*
 * The two cooldown lengths of the path follower in frames (static
 * initializer at 0x801DC4DC, after PathFollower_Init and its destructor).
 * PathFollower::Update reads the first one across stores, which only a
 * const object allows: constants initialised from calls the compiler could
 * not fold. Nothing reads the second.
 */
extern "C" {
int PathFollower_GetCooldownSeconds(void);
int PathFollower_GetCooldown2Seconds(void);
}

extern const int g_pathFollowerCooldown = PathFollower_GetCooldownSeconds() * 60;
extern const int g_pathFollowerCooldown2 = PathFollower_GetCooldown2Seconds() * 60;

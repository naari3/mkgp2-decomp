#include <game/PathFollowerPrivate.h>

struct FollowerInput {
    char pad[8];
    int steering;
    char tail[0x2C];
};
extern "C" {
extern int g_gameMode, g_totalLaps;
extern const int g_pathFollowerCooldown;
extern FollowerInput g_aiPairRecords[];
int PathRule_FindNext(int, int);
int PathRule_GetKind(int);
int PathRule_GetPath(int);
}

static inline void ResetFollower(PathFollower *self)
{
    void *data = PathData_GetByContext(PathFollower_EnsureGlobalAlloc(), self->path);
    if (self->cursor.p) {
        PathCursor_ResetToPath(self->cursor.p, data);
    } else {
        self->cursor.Assign(new FollowerCursor(data));
    }
    Vec3 position;
    Mtx44_GetTranslation_RowMajor(&position, KartDriver_GetKartRootMtx(self->driver));
    FollowerLocate(self->cursor.p, &position);
    Waypoint_Advance(self->cursor.p);
}

extern "C" void PathFollower_Update(PathFollower *self)
{
    if (g_gameMode != 0) return;
    if (self->cooldown > 0) {
        self->cooldown--;
        return;
    }
    if (self->requested != -1) {
        self->path = self->requested;
        ResetFollower(self);
        self->requested = -1;
        self->cooldown = g_pathFollowerCooldown;
    }
    FollowerInput *input = &g_aiPairRecords[self->index];
    switch (self->mode) {
    case 0:
        if (input->steering < 0) {
            self->mode = -1;
            self->selection = -1;
        }
        return;
    case 1:
        if (input->steering > 0) {
            self->mode = -1;
            self->selection = -1;
        }
        return;
    case 2:
        if (g_totalLaps - self->driver->lap != 0) {
            self->mode = -1;
            self->selection = -1;
        }
        return;
    case 3:
        if (g_totalLaps - 1 != g_totalLaps - self->driver->lap) {
            self->mode = -1;
            self->selection = -1;
        }
        return;
    case 4:
        if (g_totalLaps - self->driver->lap != 1) {
            self->mode = -1;
            self->selection = -1;
        }
        return;
    }
    int candidate = PathRule_FindNext(self->selection, -1);
    while (candidate != -1) {
        switch (PathRule_GetKind(candidate)) {
        case 0:
            if (input->steering > 0) {
                self->mode = 0;
                self->path = PathRule_GetPath(candidate);
                ResetFollower(self);
                self->cooldown = g_pathFollowerCooldown;
                return;
            }
            break;
        case 1:
            if (input->steering < 0) {
                self->mode = 1;
                self->path = PathRule_GetPath(candidate);
                ResetFollower(self);
                self->cooldown = g_pathFollowerCooldown;
                return;
            }
            break;
        case 2:
            if (g_totalLaps - self->driver->lap == 0) {
                self->mode = 2;
                self->path = PathRule_GetPath(candidate);
                ResetFollower(self);
                self->cooldown = g_pathFollowerCooldown;
                return;
            }
            break;
        case 3:
            if (g_totalLaps - 1 == g_totalLaps - self->driver->lap) {
                self->mode = 3;
                self->path = PathRule_GetPath(candidate);
                ResetFollower(self);
                self->cooldown = g_pathFollowerCooldown;
                return;
            }
            break;
        case 4:
            if (g_totalLaps - self->driver->lap == 1) {
                self->mode = 4;
                self->path = PathRule_GetPath(candidate);
                ResetFollower(self);
                self->cooldown = g_pathFollowerCooldown;
                return;
            }
            break;
        }
        candidate = PathRule_FindNext(self->selection, candidate);
    }
    if (self->selection != self->driver->path) {
        self->selection = self->driver->path;
        self->path = PathVariant_Select(self->selection);
        ResetFollower(self);
    }
}

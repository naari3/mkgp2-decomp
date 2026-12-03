#pragma cplusplus on
#include <game/PathFollowerPrivate.h>

#include "game/types/AIPairRecord.h"
extern "C" {
extern int g_gameMode, g_totalLaps;
extern const int g_pathFollowerCooldown;
extern AIPairRecord g_aiPairRecords[];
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
    AIPairRecord *input = &g_aiPairRecords[self->index];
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
#pragma cplusplus reset
#ifdef __MWERKS__
#pragma cplusplus reset
#endif

#pragma cplusplus on
/* Destructor of an object owning one path cursor. */
class Owned801DC29C {
public:
    ~Owned801DC29C();
};

struct Holder801DC29C {
    Owned801DC29C *p;
    ~Holder801DC29C() throw() {
        delete p;
    }
};

struct PathUser801DC29C {
    char pad0[0xC];
    Holder801DC29C cursor;

    ~PathUser801DC29C();
};

PathUser801DC29C::~PathUser801DC29C() {
}
#pragma cplusplus reset
#ifdef __MWERKS__
#pragma cplusplus reset
#endif

#pragma cplusplus on

PathFollower::PathFollower(FollowerDriver *owner, int id)
{
    driver = owner;
    index = id;
    selection = driver->path;
    path = PathVariant_Select(selection);
    void *data = PathData_GetByContext(PathFollower_EnsureGlobalAlloc(), path);
    if (cursor.p) {
        PathCursor_ResetToPath(cursor.p, data);
    } else {
        cursor.Assign(new FollowerCursor(data));
    }
    Vec3 position;
    Mtx44_GetTranslation_RowMajor(&position, KartDriver_GetKartRootMtx(driver));
    FollowerLocate(cursor.p, &position);
    Waypoint_Advance(cursor.p);
    mode = -1;
    cooldown = 0;
    requested = -1;
}
#pragma cplusplus reset
#ifdef __MWERKS__
#pragma cplusplus reset
#endif


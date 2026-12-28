/* Auto drive, 0x80064D28..0x80064F58: the steering and accelerator that
 * drive a kart along the course path (the attract demo, a finished kart in
 * VS, the TA ghost), and the load and release of the course's
 * *_Auto.bin path file. (The file name is the old one; the mkgp2-pc port
 * patches it under that name.) */
#include "game/CalcSoundDirection.h"
#include "game/types/PathEntry.h"

#include "game/types/PathCursor.h"

int g_autoDriveLookahead = 6;
int g_autoDriveLastSegment = -1;
int g_autoDrivePathEmptyEntries;  /* .sbss: leading empty entries */
Waypoint *g_autoDriveTarget;    /* .sbss 0x806D10E4 */
int *g_autoDrivePath;              /* .sbss 0x806D10E8 */
int *g_autoDrivePathCopy;          /* .sbss 0x806D10EC: the same pointer again */
#include "game/PathManager.h"
#include "game/KartItem.h"
#include "game/types/mtx_fns.h"
#include "game/types/math_fns.h"
#include "game/MemoryManager_Alloc.h"
#include "game/clGame.h"
#include "game/clRom.h"

/* ASSUMED to be this file's first function: a global render hook without
 * arguments, empty in this build, that the race scenes call each frame
 * between the collision and item passes; it stands right before
 * AutoDrive_CalcInput (a debug drawing of the target point would fit). The
 * file before it ends with its header functions. No exception table entry. */
void AutoDrive_DebugDraw(void) {
}

/* The auto drive's input for the kart: steers towards a path point a few
 * nodes ahead. Returns the steering (-1..1, full lock beyond 13 degrees)
 * and writes the accelerator (0.9 less 0.6 per unit of steering) to
 * *outAccel. */
float AutoDrive_CalcInput(struct KartDriver *kart, struct PathManager *path, float *outAccel, int index) {
    Vec out;
    Vec vec;
    float mtx[3][4];
    PathEntry *entry;
    Waypoint *point;
    int segment;
    float steer;

    if (kart == 0) {
        return 0.0f;
    }
    entry = PathManager_GetEntrySubStruct(path, index);
    segment = entry->maxNode;
    if (g_autoDriveLastSegment != -1 && segment != g_autoDriveLastSegment && g_autoDriveLookahead > 3) {
        g_autoDriveLookahead--;
    }
    g_autoDriveLastSegment = segment;
    point = Path_LookupMaxProgressOffset(path, index, g_autoDriveLookahead);
    g_autoDriveTarget = point;
    vec.x = point->x;
    vec.y = 0.0f;
    vec.z = point->z;
    PSMTXCopy((float (*)[4])KartDriver_GetKartRootMtx(kart), mtx);
    vec.x = -(vec.x - mtx[0][3]);
    vec.z = vec.z - mtx[2][3];
    mtx[0][3] = 0.0f;
    mtx[1][3] = 0.0f;
    mtx[2][3] = 0.0f;
    PSMTXMultVec(mtx, &vec, &out);
    steer = 57.29577951308232 * (float)atan2(out.x, out.z);
    if (steer > 13.0f) {
        steer = 1.0f;
    } else if (steer < -13.0f) {
        steer = -1.0f;
    } else {
        steer = steer / 13.0f;
    }
    *outAccel = 0.9f - 0.6f * (float)__fabs(steer);
    return steer;
}

void AutoDrivePath_Free(void) {
    MemoryManager_Free(g_autoDrivePath);
    g_autoDrivePath = 0;
    g_autoDrivePathCopy = 0;
}

/* Load the course auto drive path and count its leading empty 16-byte entries;
 * without a file the pointers are cleared. Resets the lookahead state. */
void AutoDrivePath_Load(void) {
    char *path;
    int *p;

    path = (char *)GetCourseAutoDrivePath();
    if (path != 0) {
        g_autoDrivePath = (int *)DVDFile_LoadSync(path);
        g_autoDrivePathCopy = g_autoDrivePath;
        g_autoDrivePathEmptyEntries = 0;
        for (p = g_autoDrivePath; *p == 0; p += 4) {
            g_autoDrivePathEmptyEntries = g_autoDrivePathEmptyEntries + 1;
        }
    } else {
        g_autoDrivePath = 0;
        g_autoDrivePathCopy = 0;
        g_autoDrivePathEmptyEntries = 0;
    }
    g_autoDriveLookahead = 6;
    g_autoDriveLastSegment = -1;
    g_autoDriveTarget = 0;
}

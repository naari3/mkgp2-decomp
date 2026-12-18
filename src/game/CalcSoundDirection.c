/* Course BGM direction, 0x80064D28..0x80064F58: the pan and volume of the
 * course's positional BGM from the kart's place on the path, and the load
 * and release of the course BGM blob. */
#include "game/types/PathEntry.h"

typedef struct PathPoint {
    unsigned char pad[4];
    float x;
    unsigned char pad_08[4];
    float z;
} PathPoint;

extern int g_soundDirLookahead;       /* .sdata 0x806CEEF8 */
extern int g_soundDirLastSegment;     /* .sdata 0x806CEEFC */
extern int CourseBgm_Load_bss_806D10E0;  /* .sbss: leading empty entries */
extern PathPoint *g_soundDirPoint;    /* .sbss 0x806D10E4 */
extern int *g_courseBgm;              /* .sbss 0x806D10E8 */
extern int *g_courseBgmSize;          /* .sbss 0x806D10EC: the same pointer again */
extern PathEntry *PathManager_GetEntrySubStruct(void *path, int index);
extern PathPoint *Path_LookupMaxProgressOffset(void *path, int index, int depth);
extern float (*KartDriver_GetKartRootMtx(void *kart))[4];
extern void PSMTXCopy(float (*src)[4], float (*dst)[4]);
extern void PSMTXMultVec(float (*mtx)[4], float *src, float *dst);
extern double atan2(double, double);
extern void MemoryManager_Free(void *p);
extern char *GetCourseBgmFilePath(void);
extern int *DVDFile_LoadSync(char *path);

/* ASSUMED to be this file's first function: a global render hook without
 * arguments, empty in this build, that the race scenes call each frame
 * between the collision and item passes; it stands right before
 * CalcSoundDirection (a debug drawing of the BGM direction would fit). The
 * file before it ends with its header functions. No exception table entry. */
#pragma push
#pragma exceptions off
void NoopRenderHook_Pending_80064d28(void) {
}
#pragma pop

float CalcSoundDirection(void *kart, void *path, float *outVolume, int index) {
    float out[3];
    float vec[3];
    float mtx[3][4];
    PathEntry *entry;
    PathPoint *point;
    int segment;
    float pan;

    if (kart == 0) {
        return 0.0f;
    }
    entry = PathManager_GetEntrySubStruct(path, index);
    segment = entry->maxNode;
    if (g_soundDirLastSegment != -1 && segment != g_soundDirLastSegment && g_soundDirLookahead > 3) {
        g_soundDirLookahead--;
    }
    g_soundDirLastSegment = segment;
    point = Path_LookupMaxProgressOffset(path, index, g_soundDirLookahead);
    g_soundDirPoint = point;
    vec[0] = point->x;
    vec[1] = 0.0f;
    vec[2] = point->z;
    PSMTXCopy(KartDriver_GetKartRootMtx(kart), mtx);
    vec[0] = -(vec[0] - mtx[0][3]);
    vec[2] = vec[2] - mtx[2][3];
    mtx[0][3] = 0.0f;
    mtx[1][3] = 0.0f;
    mtx[2][3] = 0.0f;
    PSMTXMultVec(mtx, vec, out);
    pan = 57.29577951308232 * (float)atan2(out[0], out[2]);
    if (pan > 13.0f) {
        pan = 1.0f;
    } else if (pan < -13.0f) {
        pan = -1.0f;
    } else {
        pan = pan / 13.0f;
    }
    *outVolume = 0.9f - 0.6f * (float)__fabs(pan);
    return pan;
}

void CourseBgm_Free(void) {
    MemoryManager_Free(g_courseBgm);
    g_courseBgm = 0;
    g_courseBgmSize = 0;
}

/* Load the course BGM blob and count its leading empty 16-byte entries;
 * without a file the pointers are cleared. Resets the direction state. */
void CourseBgm_Load(void) {
    char *path;
    int *p;

    path = GetCourseBgmFilePath();
    if (path != 0) {
        g_courseBgm = DVDFile_LoadSync(path);
        g_courseBgmSize = g_courseBgm;
        CourseBgm_Load_bss_806D10E0 = 0;
        for (p = g_courseBgm; *p == 0; p += 4) {
            CourseBgm_Load_bss_806D10E0 = CourseBgm_Load_bss_806D10E0 + 1;
        }
    } else {
        g_courseBgm = 0;
        g_courseBgmSize = 0;
        CourseBgm_Load_bss_806D10E0 = 0;
    }
    g_soundDirLookahead = 6;
    g_soundDirLastSegment = -1;
    g_soundDirPoint = 0;
}

/* clMnSetting and clMnCardInfo: original deferred card-settings unit. */
#include "game/types/size_t.h"
#include "game/singleton.h"
void *operator new(size_t);
void operator delete(void *) throw();
typedef unsigned char u8;
extern "C" {
void DebugPrintf(const char *, ...);
unsigned char ServiceValue_Get(void);
unsigned char ServiceEnable_Get(void);
void CupRoundTable_GetInstance(void);
void JobRunner_GetInstance(void);
void CupRoundTable_Destroy(void);
void JobRunner_Destroy(void);
void wcsncpy(void *, const void *, int);
extern char *g_pInputState;
}
#include "game/types/clMnSetting.h"

extern "C" { clMnSetting *g_mnSetting; }
extern "C" int MenuInput_GetDir(void) {
    char *p;
    p = SINGLETON_INSTANCE(g_pInputState);
    return *(int *)(p + 0x14);
}
void clMnCardInfo::Init() {
    int i, j;
    checkCount = 0;
    x8 = 0;
    xc = 0;
    for (i = 0; i < 6; i++) {
        a1[i] = 0; b1[i] = 0;
        a2[i] = 0; b2[i] = 0;
        a3[i] = 0; b3[i] = 0;
        a4[i] = 0; b4[i] = 0;
        for (j = 0; j < 4; j++) {
            c1[i][j] = 0; d1[i][j] = 0;
            c2[i][j] = 0; d2[i][j] = 0;
            c3[i][j] = 0; d3[i][j] = 0;
            c4[i][j] = 0; d4[i][j] = 0;
        }
        for (j = 0; j < 4; j++) {
            f1[i][j] = 0; f4[i][j] = 0;
        }
    }
    for (int k = 0; k < 6; k++) {
        i = k;
        a1[i] = 1; a2[i] = 1; a3[i] = 1; a4[i] = 1;
        if (ServiceEnable_Get() && !ServiceValue_Get()) {
            c1[i][0] = 1; c2[i][0] = 1; c3[i][0] = 1; c4[i][0] = 1;
        } else {
            c1[i][0] = 1; c1[i][1] = 1;
            c2[i][0] = 1; c2[i][1] = 1;
            c3[i][0] = 1; c3[i][1] = 1;
            c4[i][0] = 1; c4[i][1] = 1;
        }
    }
    for (i = 0; i < 6; i++) {
        e1[i] = 1;
        for (j = 0; j < 4; j++) f1[i][j] = 1;
    }
    if (ServiceEnable_Get() && !ServiceValue_Get()) {
        a1[5] = 0; a2[5] = 0; a3[5] = 0; a4[5] = 0;
    }
    for (i = 0; i < 6; i++) x134[i] = 0;
    for (i = 0; i < 6; i++) name[i] = 0;
    chara = 0;
}
void clMnCardInfo::IncCardCheckCount() {
    int prev = checkCount;
    checkCount = prev + 1;
    DebugPrintf("clMnCardInfo::incCardCheckCount() %d->%d\n", prev, checkCount);
}
void clMnCardInfo::Reset() {}
void clMnCardInfo::CopyName(void *dst) { wcsncpy(dst, name, 5); }
clMnSetting::~clMnSetting() { JobRunner_Destroy(); CupRoundTable_Destroy(); DebugPrintf("clMnSetting _dt\n"); }
extern "C" clMnSetting *clMnSetting_GetInstance(void) {
    if (g_mnSetting == 0) {
        g_mnSetting = new clMnSetting;
    }
    return g_mnSetting;
}

extern "C" void clMnSetting_Destroy(void) {
    if (g_mnSetting) {
        delete g_mnSetting;
        g_mnSetting = 0;
    }
}

/* ---- Backup_ClearBookkeeping.c ---- */
/* Clear the play stats and restart the operation clock. Only allowed on a
 * cold start; returns 1 when cleared. */
#include "game/types/BackupData.h"

typedef struct OperationClockState OperationClockState;

extern unsigned char g_backupAvailable;
extern int g_backupBusy;
extern BackupData g_backupData;
extern OperationClockState g_operationClock;
extern void *memset(void *dst, int c, unsigned long n);
extern void PlayStats_Clear(void);
extern void OperationClockState_CommitDelta(OperationClockState *state);
extern void OperationClockState_Reset(OperationClockState *state);
extern void OperationClockState_StartTick(OperationClockState *state);

int Backup_ClearBookkeeping(void)
{
    if (g_backupAvailable == 0) {
        return 0;
    }
    if (g_backupBusy != 0) {
        return 0;
    }
    memset(g_backupData.stats, 0, sizeof(g_backupData.stats));
    PlayStats_Clear();
    OperationClockState_CommitDelta(&g_operationClock);
    OperationClockState_Reset(&g_operationClock);
    OperationClockState_StartTick(&g_operationClock);
    return 1;
}

/* ---- Backup_ClearHiScores.c ---- */
#pragma push
/* Backup_ClearHiScores @ 0x8007502C (size 0x1C4).
 * Resets every best-time slot of the backup working copy to 599.999 s and
 * refills the top-10 name records with each course's default name/kart.
 * Returns 0 when the backup is unavailable or busy. */
#pragma use_lmw_stmw on

typedef unsigned short wchar;

#include "game/types/HiScoreName.h"


extern unsigned char g_backupAvailable; /* backup available */
extern int g_backupBusy;           /* backup busy */
#include "game/types/BackupData.h"
extern BackupData g_backupData;
extern const float lbl_806D2EB4;   /* 599.999f */
extern const wchar *g_defaultHiScoreNames[9];
extern const int Backup_ClearHiScores_rodata_8031128C[9];
extern unsigned int wcslen(const wchar *s);

int Backup_ClearHiScores(void)
{
    int i;
    int course;
    int j;
    int k;
    int rank;
    int c;

    if (g_backupAvailable == 0) {
        return 0;
    }
    if (g_backupBusy != 0) {
        return 0;
    }
    for (i = 0; i < 2; i++) {
        for (course = 0; course < 9; course++) {
            for (j = 0; j < 2; j++) {
                for (k = 0; k < 2; k++) {
                    HiScoreName *names = g_backupData.names[i][course][j][k];
                    float *times = g_backupData.times[i][course][j][k];
                    for (rank = 0; rank < 50; rank++) {
                        times[rank] = lbl_806D2EB4;
                        if (rank < 10) {
                            HiScoreName *rec = &names[rank];
                            rec->name[0] = 0;
                            rec->name[1] = 0;
                            rec->name[2] = 0;
                            rec->name[3] = 0;
                            rec->name[4] = 0;
                            rec->name[5] = 0;
                            for (c = 0; c < wcslen(g_defaultHiScoreNames[course]) && c < 5; c++) {
                                rec->name[c] = g_defaultHiScoreNames[course][c];
                            }
                            rec->kart = Backup_ClearHiScores_rodata_8031128C[course];
                            rec->extra[0] = 0;
                            rec->extra[1] = 0;
                            rec->extra[2] = 0;
                        }
                    }
                }
            }
        }
    }
    return 1;
}
#pragma pop

/* ---- Backup_ClearAll.c ---- */
/* Reset the backup to defaults; on a cold start also clear the play stats
 * and restart the operation clock. */
#include "game/types/BackupData.h"

typedef struct OperationClockState OperationClockState;

extern unsigned char g_backupAvailable;
extern int g_backupBusy;
extern BackupData g_backupData;
extern OperationClockState g_operationClock;
extern void *memset(void *dst, int c, unsigned long n);
extern void Backup_LoadFromMemoryOrInit(void);
extern void PlayStats_Clear(void);
extern void OperationClockState_CommitDelta(OperationClockState *state);
extern void OperationClockState_Reset(OperationClockState *state);
extern void OperationClockState_StartTick(OperationClockState *state);

void Backup_ClearAll(void)
{
    Backup_LoadFromMemoryOrInit();
    Backup_ClearHiScores();
    if (g_backupAvailable != 0 && g_backupBusy == 0) {
        memset(g_backupData.stats, 0, sizeof(g_backupData.stats));
        PlayStats_Clear();
        OperationClockState_CommitDelta(&g_operationClock);
        OperationClockState_Reset(&g_operationClock);
        OperationClockState_StartTick(&g_operationClock);
    }
}

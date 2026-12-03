#include "game/GameBootPrivate.h"

static inline void ClearBootStats() {
    memset(&g_backupData.stats, 0, 0x26c);
    PlayStats_Clear();
    OperationClockState_CommitDelta(&g_operationClock);
    OperationClockState_Reset(&g_operationClock);
    OperationClockState_StartTick(&g_operationClock);
}
static inline void SnapshotBootBackup() {
    g_backupShadowCopy.head = g_backupData.head;
    g_backupShadowCopy.stats = g_backupData.stats;
    g_backupShadowCopy.large = g_backupData.large;
    g_backupShadowCopy.tail = g_backupData.tail;
}
static inline void ConfigureBootIP(BootBackup *backup, const char *messages) {
    int cabinet = ((signed char *)backup)[0x21];
    BootIP *ip = g_pcbIpTable;
    ip += cabinet;
    DebugPrintf(messages + 0x4d0, (--ip)->address);
    int result = acModifyMyIPaddr(ip->address, 0xffffff00);
    DebugPrintf(messages + 0x500, cabinet, result, ip->address);
    if (result == 0) DebugPrintf(messages + 0x540);
    if (result == -1) DebugPrintf(messages + 0x560);
    if (result == -2) DebugPrintf(messages + 0x58c);
    if (result == -3) DebugPrintf(messages + 0x5e4);
    if (result == -4) DebugPrintf(messages + 0x620);
    if (result == -6) DebugPrintf(messages + 0x64c);
    DebugPrintf(messages + 0x688, result);
}
static inline void FinishBootBackup(char *backup) {
    backup[0x2a] = 0;
    if (g_backupAvailable && g_backupBusy == 0) {
        BackupWriteSlot1(0, (BootBackup *)backup);
        SnapshotBootBackup();
    }
}
extern "C" void GameBoot_Init() {
    const char *messages = lbl_80310DE0;
    OperationClockState_Reset(&g_operationClock);
    OperationClockState_StartTick(&g_operationClock);
    g_scheduleGateReload = 1; g_scheduleGateValue = 0;
    g_backupWriteDelay = 0; g_backupAvailable = 1;
    lbl_806D1114 = 0x708; g_frameCounter = 0;
    Backup_LoadFromMemoryOrInit();
    if (g_backupAvailable && g_backupBusy == 0) ClearBootStats();
    SnapshotBootBackup();
    memcpy(&GameBoot_Init_bss_805A5EB0, messages + 0x6bc, 8);
    GameBoot_Init_bss_805A5EB0.size = 0x6a20; GameBoot_Init_bss_805A5EB0.type = 0x11;
    if (BackupReadConfigured(0, &g_backupData, &GameBoot_Init_bss_805A5EB0) != 0 || g_backupData.head.tag != 15 || g_backupData.head.a08 != 0) {
        Backup_LoadFromMemoryOrInit();
        Backup_ClearHiScores();
        if (g_backupAvailable && g_backupBusy == 0) ClearBootStats();
        if (g_backupAvailable && g_backupBusy == 0) {
            BackupWriteSlot1(0, &g_backupData);
            SnapshotBootBackup();
        }
        CreditMgr_ResetState(1);
        g_backupWriteDelay = 4;
    } else CreditMgr_ResetState(0);
    SnapshotBootBackup();
    if (g_backupAvailable) ConfigureBootIP(&g_backupData, messages);
    FinishBootBackup((char *)&g_backupData);
    lbl_806D1118 = messages + 0x6c8;
    lbl_806D111C = messages + 0x6d4;
}

/* ---- Backup_IsCardRwAvailable.c ---- */
#include "game/types/BackupData.h"
extern BackupData g_backupData;

unsigned char Backup_IsCardRwAvailable(void) {
    return g_backupData.cardRwAvailable;
}

/* ---- Backup_GetRegion.c ---- */
#include "game/types/BackupData.h"
 extern BackupData g_backupData;

int Backup_GetRegion(void) {
    return g_backupData.region;
}

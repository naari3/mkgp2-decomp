#include "game/types/BackupData.h"
 extern BackupData g_backupData;

int Backup_GetRegion(void) {
    return g_backupData.region;
}

#include "game/types/BackupData.h"
extern BackupData g_backupData;

unsigned char Backup_IsCardRwAvailable(void) {
    return g_backupData.cardRwAvailable;
}

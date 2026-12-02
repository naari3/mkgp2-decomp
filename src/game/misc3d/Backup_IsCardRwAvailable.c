#include "game/types/BackupData.h"
extern BackupData lbl_80598A60;

unsigned char Backup_IsCardRwAvailable(void) {
    return lbl_80598A60.cardRwAvailable;
}

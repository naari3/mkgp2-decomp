/* Small card/backup queries, 0x80169DF0..0x80169E34: whether a card sits in
 * the reader, and two fields of the backup data (card reader/writer present,
 * region). */
extern "C" {
#include "game/types/BackupData.h"
#include "game/misc3d/Backup_Region.h"

extern unsigned char Sci2Card_IsCardInReader(void);
extern BackupData g_backupData;

unsigned char Card_IsCardInReader(void) {
    return Sci2Card_IsCardInReader();
}

unsigned char Backup_IsCardRwAvailable(void) {
    return g_backupData.cardRwAvailable;
}

int Backup_GetRegion(void) {
    return g_backupData.region;
}
} /* extern "C" */

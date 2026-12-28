/* Small card/backup queries, 0x80169DF0..0x80169E34: whether a card sits in
 * the reader, and two fields of the backup data (card reader/writer present,
 * region). */
extern "C" {
#include "game/types/BackupData.h"
#include "game/misc3d/Backup_Region.h"

#include "game/Sci2CardRW.h"
} /* extern "C" */

int Backup_GetRegion(void) {
    return g_backupData.options.region;
}

unsigned char Backup_IsCardRwAvailable(void) {
    return g_backupData.options.cardRwAvailable;
}

unsigned char Card_IsCardInReader(void) {
    return Sci2Card_IsCardInReader();
}

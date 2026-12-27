#ifndef GAME_MISC3D_BACKUP_REGION_H
#define GAME_MISC3D_BACKUP_REGION_H

/* game/misc3d/Backup_Region.cpp: small card and backup queries. */

#ifdef __cplusplus
extern "C" {
#endif

unsigned char Card_IsCardInReader(void);
unsigned char Backup_IsCardRwAvailable(void);
int Backup_GetRegion(void);

#ifdef __cplusplus
}
#endif

#endif /* GAME_MISC3D_BACKUP_REGION_H */

#ifndef GAME_INCLUDE_SYSDOLPHIN_BASELIB_ARCHIVE_H
#define GAME_INCLUDE_SYSDOLPHIN_BASELIB_ARCHIVE_H

/* Declarations of this unit's functions that other units call (written
 * by tools/owner_header.py from the callers' own declarations). */

struct Archive;

#ifdef __cplusplus
extern "C" {
#endif

void HSD_ArchiveFree(struct Archive *archive);
unsigned char *HSD_ArchiveTakeData(struct Archive *archive);
void *HSD_ArchiveGetPublicAddress(void *archive, const char *name);
char *HSD_ArchiveGetPublicName(void *archive, int index);

#ifdef __cplusplus
}
#endif

#endif /* GAME_INCLUDE_SYSDOLPHIN_BASELIB_ARCHIVE_H */

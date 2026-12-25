#ifndef GAME_CLROM_H
#define GAME_CLROM_H

/* Declarations of this unit's functions that other units call (written
 * by tools/owner_header.py from the callers' own declarations). */


#ifdef __cplusplus
extern "C" {
#endif

struct clRom;
void* Archive_GetCurrent(struct clRom *);
#ifndef CLROM_OWNER /* the callers' view; clRom.cpp defines it as `void *DVDFile_LoadSync(char *path)` */
void *DVDFile_LoadSync(char *path);
#endif
struct clRom *FileLoader_Open(const char *path);
#ifndef CLROM_OWNER /* the callers' view; clRom.cpp defines it as `void SetResourceLoadingFlag(unsigned char flag)` */
void SetResourceLoadingFlag(unsigned char flag);
#endif
#ifndef CLROM_OWNER /* the callers' view; clRom.cpp defines it as `int clRom_PurgeAll(void)` */
void clRom_PurgeAll(void);
#endif
void clRom_Release(struct clRom *);

#ifdef __cplusplus
}
#endif

#endif /* GAME_CLROM_H */

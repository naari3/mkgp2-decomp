#ifndef GAME_CLROM_H
#define GAME_CLROM_H

/* Declarations of this unit's functions that other units call (written
 * by tools/owner_header.py from the callers' own declarations). */


#ifdef __cplusplus
extern "C" {
#endif

void* Archive_GetCurrent(void*);
int *DVDFile_LoadSync(char *path);
struct clRom *FileLoader_Open(const char *path);
void SetResourceLoadingFlag(int);
void clRom_PurgeAll(void);
void clRom_Release(void*);

#ifdef __cplusplus
}
#endif

#endif /* GAME_CLROM_H */

#ifndef GAME_CLROM_H
#define GAME_CLROM_H

/* A .dat archive loaded from disc, kept in the global clRom list
 * (g_romListHead / g_romListTail) and shared by path (0x18 bytes; the
 * debug overlay prints "clRom %04d"). FileLoader_Open finds or loads one;
 * clRom::Release drops a reference; GetCurrent (clRom::GetCurrent) returns
 * the archive. */
struct clRom {
    int references;             /* 0x00 */
    const char *path;           /* 0x04 */
    struct clRom *previous;     /* 0x08 */
    struct clRom *next;         /* 0x0C */
    void *archive;              /* 0x10 */
    unsigned char rawBlock;     /* 0x14: archive data taken out: HSD_Free it */
    clRom(const char *path);
    ~clRom();
    void *GetCurrent();

    void Release();
    void TakeArchiveData();
};

/* Declarations of this unit's functions that other units call (written
 * by tools/owner_header.py from the callers' own declarations). */

extern "C" {

struct clRom;
void *DVDFile_LoadSync(const char *path);
struct clRom *FileLoader_Open(const char *name);
void SetResourceLoadingFlag(unsigned char flag);
int clRom_PurgeAll();
int Collision_RegisterSpecialFaces();
unsigned int clRom_GetPeakCount();

}

#endif /* GAME_CLROM_H */

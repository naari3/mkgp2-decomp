/* clRom: a .dat archive loaded from disc, kept in a global list and shared
 * by path, 0x80034A3C..0x80035220. One file: the constructor's retry message
 * ("%s retry %d") is one string for the out-of-line constructor and for the
 * copy expanded into FileLoader_Open, and the destructor is expanded into the
 * three deletes. */
#define CLROM_OWNER
#include "game/clRom.h"
#include "game/types/size_t.h"
#include "game/types/operator_new.h"
#include "game/types/clRom.h"
#include "game/types/TerrainGrid.h"

#include "game/types/HSD_JObj.h"
#include "game/types/HSD_DObj.h"

#include "game/types/SpecialFaceSource.h"

class clPlaneHitManager;

extern "C" {
clRom *g_romListHead;
clRom *g_romListTail;
int g_romActiveCount;     /* live count */
int g_romActiveCountPeak; /* peak count */
unsigned char g_resourceLoadingFlag;
#include "game/clPlaneHitManager.h"
extern CollisionGlobals g_collisionData; /* defined in Terrain.c (the fable thread's unit); game/Terrain.h does not declare it yet */
/* libc/string.h needs MSL's <stddef.h>, which is not on the game units' include path */
int strcmp(const char *a, const char *b);
#include "game/DVDLoad.h"
#include "game/MemoryManager_Alloc.h"
#include "game/Debug.h"
#include "game/Profiler.h"
/* sysdolphin/baselib/archive.h takes a struct Archive *; this unit passes void * */
void HSD_ArchiveFree(void *archive);
#include "sysdolphin/baselib/memory.h"
void *HSD_ArchiveTakeData(void *archive); /* sysdolphin/baselib/archive.h does not declare it, and this unit does not build with that header (see HSD_ArchiveFree) */

HSD_JObj *JObj_GetNext(HSD_JObj *self)
{
    if (self == 0) {
        return 0;
    }
    return self->next;
}

HSD_JObj *JObj_GetChild(HSD_JObj *self)
{
    if (self == 0) {
        return 0;
    }
    return self->child;
}

HSD_DObj *DObj_GetNext(HSD_DObj *self)
{
    if (self != 0) {
        return self->next;
    }
    return 0;
}

unsigned int clRom_GetPeakCount(void)
{
    return g_romActiveCountPeak;
}

}

void *clRom::GetCurrent() {
    return archive;
}

clRom::~clRom() {
    --g_romActiveCount;
    if (archive != 0) {
        if (rawBlock == 0) HSD_ArchiveFree(archive);
        else HSD_Free(archive);
    }
    if (previous == 0) g_romListHead = next;
    else previous->next = next;
    if (next == 0) g_romListTail = previous;
    else next->previous = previous;
}

clRom::clRom(const char *name)
{
    int attempt;

    g_romActiveCount++;
    if (g_romActiveCountPeak < g_romActiveCount) {
        g_romActiveCountPeak = g_romActiveCount;
    }
    rawBlock = 0;
    references = 1;
    path = name;
    previous = 0;
    next = 0;
    archive = 0;
    attempt = 1;
    while ((archive = DVDLoad_OpenAllocReadRelocSync(name)) == 0) {
        attempt++;
        DebugPrintf("%s retry %d\n", attempt);
    }
    if (g_romListHead == 0) {
        g_romListHead = this;
        g_romListTail = this;
    } else {
        previous = g_romListTail;
        g_romListTail->next = this;
        g_romListTail = this;
    }
}

extern "C" void *DVDFile_LoadSync(char *path) {
    int size = (DVDLoad_GetFileLength(path) + 0x1F) & ~0x1F;
    void *buf = AllocArray(size);

    DVDLoad_ReadFileTimed(path, buf, size, 0, 0);
    return buf;
}

extern "C" void clRom_DumpListOverlay(void)
{
    int index = 0;
    clRom *node = g_romListHead;

    while (node != 0) {
        OverlayText(3, 1, index + 1, "No%02d : %02d : %s",
                    index, node->references, node->path);
        node = node->next;
        ++index;
    }
}

extern "C" void SetResourceLoadingFlag(unsigned char flag) {
    g_resourceLoadingFlag = flag;
}

extern "C" int clRom_PurgeAll(void)
{
    int count = 0;
    clRom* cursor = g_romListHead;
    while (cursor != 0) {
        clRom* next = cursor->next;
        delete cursor;
        cursor = next;
        ++count;
    }
    return count;
}

extern "C" void clRom_Release(clRom* self)
{
    if (self != 0) {
        --self->references;
        if (self->references <= 0) {
            delete self;
        }
    }
}

static inline clRom *FileLoader_Find(const char *name)
{
    clRom *p;

    for (p = g_romListHead; p != 0; p = p->next) {
        if (strcmp(p->path, name) == 0) {
            return p;
        }
    }
    return 0;
}

extern "C" clRom *FileLoader_Open(const char *name)
{
    clRom *p = FileLoader_Find(name);

    if (p != 0) {
        p->references++;
        return p;
    }
    p = new clRom(name);
    if (p->archive == 0) {
        delete p;
        return 0;
    }
    if (g_resourceLoadingFlag == 1) {
        p->references++;
    }
    return p;
}

/* Keeps only the archive's data block (HSD_ArchiveTakeData) and frees the
 * archive around it; rawBlock marks the rom as holding the bare block. */
extern "C" void clRom_TakeArchiveData(clRom *p)
{
    if (p->archive == 0 || p->rawBlock == 1) {
        return;
    }
    p->rawBlock = 1;
    void *data = HSD_ArchiveTakeData(p->archive);
    HSD_ArchiveFree(p->archive);
    p->archive = data;
}

static inline clPlaneHitManager *clPlaneHitManager_Get(void)
{
    clPlaneHitManager *m = g_specialFaceMesh;
    if (m == 0) {
        return 0;
    }
    return m;
}

extern "C" int Collision_RegisterSpecialFaces(void)
{
    clPlaneHitManager *mesh;
    TerrainGrid *cd;
    int count;
    int i;

    if (clPlaneHitManager_Get() == 0) {
        return -1;
    }
    mesh = clPlaneHitManager_Get();
    cd = g_collisionData.grid;
    count = 0;
    for (i = 0; cd->cells[i].tris != 0; i++) {
        TerrainTri *f = cd->cells[i].tris;
        int n = cd->cells[i].triCount;
        while (n-- > 0) {
            if (f->attr & 0x80000000) {
                SpecialFaceSource face;
                face.vertices[0].x = f->verts[0].x;
                face.vertices[0].y = f->verts[0].y;
                face.vertices[0].z = f->verts[0].z;
                face.vertices[1].x = f->verts[1].x;
                face.vertices[1].y = f->verts[1].y;
                face.vertices[1].z = f->verts[1].z;
                face.vertices[2].x = f->verts[2].x;
                face.vertices[2].y = f->verts[2].y;
                face.vertices[2].z = f->verts[2].z;
                face.count = 3;
                clPlaneHitManager_AddFace(mesh, &face);
                count++;
            }
            f++;
        }
    }
    return count;
}

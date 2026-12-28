/* clRom: a .dat archive loaded from disc, kept in a global list and shared
 * by path, 0x80034A84..0x80035220. One file: the constructor's retry message
 * ("%s retry %d") is one string for the out-of-line constructor and for the
 * copy expanded into FileLoader_Open, and the destructor is expanded into the
 * three deletes. */
#include "game/types/clPlaneHitManager.h"
#include "game/clRom.h"
#include "game/types/size_t.h"
#include "game/types/operator_new.h"
#include "game/types/clRom.h"
#include "game/Terrain.h"

#include "game/types/HSD_JObj.h"
#include "game/types/HSD_DObj.h"

#include "game/types/SpecialFaceSource.h"
#include "game/clPlaneHitManager.h"
#include "game/DVDLoad.h"
#include "game/Debug.h"
#include "game/Profiler.h"
#include "sysdolphin/baselib/memory.h"

class clPlaneHitManager;

extern "C" {
clRom *g_romListHead;
clRom *g_romListTail;
int g_romActiveCount;     /* live count */
int g_romActiveCountPeak; /* peak count */
unsigned char g_resourceLoadingFlag;
/* libc/string.h needs MSL's <stddef.h>, which is not on the game units' include path */
int strcmp(const char *a, const char *b);
/* sysdolphin/baselib/archive.h takes a struct Archive *; this unit passes void * */
void HSD_ArchiveFree(void *archive);
void *HSD_ArchiveTakeData(void *archive); /* sysdolphin/baselib/archive.h does not declare it, and this unit does not build with that header (see HSD_ArchiveFree) */
}

/* Hands every course collision triangle with attribute bit 31 to the
 * plane hit manager as a face; returns how many (-1 without the manager). */
extern "C" int Collision_RegisterSpecialFaces()
{
    clPlaneHitManager *mesh;
    TerrainGrid *cd;
    int count;
    int i;

    if (teSingleton<clPlaneHitManager>::GetInstance() == 0) {
        return -1;
    }
    mesh = teSingleton<clPlaneHitManager>::GetInstance();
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
                mesh->AddFace(&face);
                count++;
            }
            f++;
        }
    }
    return count;
}

/* Keeps only the archive's data block (HSD_ArchiveTakeData) and frees the
 * archive around it; rawBlock marks the rom as holding the bare block. */
void clRom::TakeArchiveData() {
    if (this->archive == 0 || this->rawBlock == 1) {
        return;
    }
    this->rawBlock = 1;
    void *data = HSD_ArchiveTakeData(this->archive);
    HSD_ArchiveFree(this->archive);
    this->archive = data;
}

static inline clRom *FileLoader_Find(const char *name) {
    clRom *p;

    for (p = g_romListHead; p != 0; p = p->next) {
        if (strcmp(p->path, name) == 0) {
            return p;
        }
    }
    return 0;
}

/* The archive at `name`: the loaded one with one more reference, or a new
 * load (0 if it fails). While the resource loading flag is set a new load
 * takes an extra reference, so those archives stay until clRom_PurgeAll. */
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

void clRom::Release() {
    if (this != 0) {
        --this->references;
        if (this->references <= 0) {
            delete this;
        }
    }
}

/* Deletes every loaded archive, whatever its references; returns how many. */
extern "C" int clRom_PurgeAll()
{
    int count = 0;
    clRom* cursor = g_romListHead;
    while (cursor != 0) {
        clRom *next = cursor->next;
        delete cursor;
        cursor = next;
        ++count;
    }
    return count;
}

extern "C" void SetResourceLoadingFlag(unsigned char flag) {
    g_resourceLoadingFlag = flag;
}

/* Debug overlay: one line per loaded archive (references and path). */
extern "C" void clRom_DumpListOverlay()
{
    int index = 0;
    clRom *node = g_romListHead;

    while (node != 0) {
        OverlayText(3, 1, index + 1, "No%02d : %02d : %s", index, node->references, node->path);
        node = node->next;
        ++index;
    }
}

/* Reads a whole disc file into a new buffer (size rounded up to 32). */
extern "C" void *DVDFile_LoadSync(const char *path) {
    int size = (DVDLoad_GetFileLength(path) + 0x1F) & ~0x1F;
    void *buf = new char[size];

    DVDLoad_ReadFileTimed(path, buf, size, 0, 0);
    return buf;
}

/* Loads the archive, retrying until the read succeeds, and appends the rom to
 * the list. (The retry message passes the count where its %s wants the
 * path.) */
clRom::clRom(const char *name) {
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

/* Frees the archive (HSD_Free for a raw block) and unlinks the rom from
 * the list. */
clRom::~clRom() {
    --g_romActiveCount;
    if (archive != 0) {
        if (rawBlock == 0) {
            HSD_ArchiveFree(archive);
        } else {
            HSD_Free(archive);
        }
    }
    if (previous == 0) {
        g_romListHead = next;
    } else {
        previous->next = next;
    }
    if (next == 0) {
        g_romListTail = previous;
    } else {
        next->previous = previous;
    }
}

void *clRom::GetCurrent() {
    return archive;
}

unsigned int clRom_GetPeakCount() {
    return g_romActiveCountPeak;
}

/* Shared file-loader cache open/release and collision special-face
 * registration, 0x80034EC0..0x80035220.
 *
 * Object_ReleaseAnimResource_Impl: the target `bne; b exit` after the
 * archive test is the last term of `if (a == 0 || b == 1) return;`. */
#include "game/types/size_t.h"
void *operator new(size_t size);
void operator delete(void *ptr);
#include "game/types/clRom.h"

extern "C" {
extern clRom *g_romListHead; /* head */
extern clRom *g_romListTail; /* tail */
extern int g_romActiveCount; /* live count */
extern int g_romActiveCountPeak; /* peak count */
extern unsigned char g_resourceLoadingFlag;
extern char lbl_802E9800[];
int strcmp(const char *a, const char *b);
void *DVDLoad_OpenAllocReadRelocSync(const char *path);
void DebugPrintf(const char *fmt, ...);
void HSD_ArchiveFree(void *archive);
void HSD_Free(void *block);
void *HSD_ArchiveTakeData(void *archive);
}

/* The constructor and destructor are inlined here; FileLoader_LoadBin.c
 * and clRomDtor.c hold their out-of-line copies. */
inline clRom::clRom(const char *name)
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
        DebugPrintf(lbl_802E9800, attempt);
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

inline clRom::~clRom()
{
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

extern "C" void Object_ReleaseAnimResource_Impl(clRom *p)
{
    if (p->archive == 0 || p->rawBlock == 1) {
        return;
    }
    p->rawBlock = 1;
    void *data = HSD_ArchiveTakeData(p->archive);
    HSD_ArchiveFree(p->archive);
    p->archive = data;
}

struct SpecialFace {
    float v[9];
    unsigned char pad24[0xC];
    int type; /* 0x30 */
};

#include "game/types/TerrainGrid.h"


struct SpecialFaceMesh;

extern "C" {
extern SpecialFaceMesh *g_specialFaceMesh;
extern TerrainGrid *g_collisionData;
void SpecialFaceMesh_AddFace(SpecialFaceMesh *mesh, SpecialFace *face);
}

static inline SpecialFaceMesh *SpecialFaceMesh_Get(void)
{
    SpecialFaceMesh *m = g_specialFaceMesh;
    if (m == 0) {
        return 0;
    }
    return m;
}

extern "C" int Collision_RegisterSpecialFaces(void)
{
    SpecialFaceMesh *mesh;
    TerrainGrid *cd;
    int count;
    int i;

    if (SpecialFaceMesh_Get() == 0) {
        return -1;
    }
    mesh = SpecialFaceMesh_Get();
    cd = g_collisionData;
    count = 0;
    for (i = 0; cd->cells[i].tris != 0; i++) {
        TerrainTri *f = cd->cells[i].tris;
        int n = cd->cells[i].triCount;
        while (n-- > 0) {
            if (f->attr & 0x80000000) {
                SpecialFace face;
                face.v[0] = f->verts[0].x;
                face.v[1] = f->verts[0].y;
                face.v[2] = f->verts[0].z;
                face.v[3] = f->verts[1].x;
                face.v[4] = f->verts[1].y;
                face.v[5] = f->verts[1].z;
                face.v[6] = f->verts[2].x;
                face.v[7] = f->verts[2].y;
                face.v[8] = f->verts[2].z;
                face.type = 3;
                SpecialFaceMesh_AddFace(mesh, &face);
                count++;
            }
            f++;
        }
    }
    return count;
}

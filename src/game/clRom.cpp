/* clRom: a .dat archive loaded from disc, kept in a global list and shared
 * by path, 0x80034A3C..0x80035220. One file: the constructor's retry message
 * (lbl_802E9800) is one string for the out-of-line constructor and for the
 * copy expanded into FileLoader_Open, and the destructor is expanded into the
 * three deletes. */
#include "game/types/size_t.h"
void *operator new(size_t size);
void operator delete(void *ptr);
#include "game/types/clRom.h"
#include "game/types/TerrainGrid.h"

/* Observed link fields only; these are not complete SDK object layouts. */
typedef struct JObjLinkView {
    unsigned char pad00[8];
    struct JObjLinkView* next;
    unsigned char pad0C[4];
    struct JObjLinkView* child;
} JObjLinkView;

typedef struct DObjLinkView {
    unsigned char pad00[4];
    struct DObjLinkView* next;
} DObjLinkView;

struct SpecialFace {
    float v[9];
    unsigned char pad24[0xC];
    int type; /* 0x30 */
};

struct SpecialFaceMesh;

extern "C" {
extern clRom *g_romListHead;
extern clRom *g_romListTail;
extern int g_romActiveCount;     /* live count */
extern int g_romActiveCountPeak; /* peak count */
extern unsigned char g_resourceLoadingFlag;
extern char lbl_802E9800[];
extern const char lbl_802E9810[];
extern SpecialFaceMesh *g_specialFaceMesh;
extern TerrainGrid *g_collisionData;
int strcmp(const char *a, const char *b);
void *DVDLoad_OpenAllocReadRelocSync(const char *path);
int DVDLoad_GetFileLength(char *path);
void DVDLoad_ReadFileTimed(char *path, void *buf, int size, int offset, int flags);
void *AllocArray(int size);
void DebugPrintf(const char *fmt, ...);
void OverlayText(int layer, int x, int y, const char *format, ...);
void HSD_ArchiveFree(void *archive);
void HSD_Free(void *block);
void *HSD_ArchiveTakeData(void *archive);
void SpecialFaceMesh_AddFace(SpecialFaceMesh *mesh, SpecialFace *face);

JObjLinkView* JObj_GetNext(JObjLinkView* self)
{
    if (self == 0) {
        return 0;
    }
    return self->next;
}

JObjLinkView* JObj_GetChild(JObjLinkView* self)
{
    if (self == 0) {
        return 0;
    }
    return self->child;
}

DObjLinkView* DObj_GetNext(DObjLinkView* self)
{
    if (self != 0) {
        return self->next;
    }
    return 0;
}

unsigned int clRom_GetActiveCount(void)
{
    return g_romActiveCountPeak;
}

void *Archive_GetCurrent(clRom *self) {
    return self->archive;
}
}

#pragma exceptions on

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
        OverlayText(3, 1, index + 1, lbl_802E9810,
                    index, node->references, node->path);
        node = node->next;
        ++index;
    }
}

#pragma exceptions off
extern "C" void SetResourceLoadingFlag(unsigned char flag) {
    g_resourceLoadingFlag = flag;
}
#pragma exceptions on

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

#pragma push
#pragma use_lmw_stmw on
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
#pragma pop

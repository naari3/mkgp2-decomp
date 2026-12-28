#include "game/types/size_t.h"
#include "game/CollisionFile_FixupPointers.h"

/* On disk, TerrainGrid::cells and TerrainCell::tris/walls occupy one word
 * each. The counts following the two cell addresses stay unchanged. */
typedef struct CollisionFileCell {
    unsigned int triangleAddress;
    int triangleCount;
    unsigned int wallAddress;
    int wallCount;
} CollisionFileCell;

typedef struct CollisionFileHeader {
    unsigned char gridParameters[0x28];
    unsigned int cellsAddress;
} CollisionFileHeader;

static inline CollisionFileCell *GetFileCells(CollisionFileHeader *file) {
    if (sizeof(void *) == sizeof(unsigned int)) {
        return (CollisionFileCell *)(size_t)file->cellsAddress;
    }
    /* Recover the table offset before adding the full host pointer. */
    return (CollisionFileCell *)((unsigned char *)file +
                                (file->cellsAddress - (unsigned int)(size_t)file));
}

void *CollisionFile_FixupPointers(void *data) {
    CollisionFileHeader *file = (CollisionFileHeader *)data;
    unsigned int base = (unsigned int)(size_t)data;
    unsigned int i;
    unsigned int triangles, walls;

    file->cellsAddress += base;
    for (i = 0; (triangles = GetFileCells(file)[i].triangleAddress) != 0; ++i) {
        GetFileCells(file)[i].triangleAddress = triangles + base;
        walls = GetFileCells(file)[i].wallAddress;
        GetFileCells(file)[i].wallAddress = walls + base;
    }
    return data;
}

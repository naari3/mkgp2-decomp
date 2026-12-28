#include "libc/stddef.h"
#include "game/OSAlloc_Game.h"

/*
 * Game-side copy of the Dolphin OS heap allocator, 0x8008E9A0..0x8008F07C.
 * Same layout as the SDK OSAlloc.c, but OSAllocFromHeap is best-fit and
 * OSCheckHeap reports through DebugPrintf.
 */

typedef struct Cell {
    struct Cell *prev;
    struct Cell *next;
    long size;
} Cell;

typedef struct HeapDesc {
    long size;
    Cell *free;
    Cell *allocated;
} HeapDesc;

#define ALIGNMENT 32
#define ROUND_DOWN(n) ((n) & ~(size_t)(ALIGNMENT - 1))
#define ROUND_UP(n) ROUND_DOWN((n) + ALIGNMENT - 1)
#define HEADERSIZE ROUND_UP(sizeof(Cell))
#define MINOBJSIZE (HEADERSIZE + ALIGNMENT)

extern unsigned int g_texPaletteTotalLoadedSize; /* TEXPalette total loaded size */
extern HeapDesc *HeapArray;
extern int NumHeaps;
extern void *ArenaStart;
extern void *ArenaEnd;
volatile int __OSCurrHeap = -1;

#include "game/Debug.h"


#define InRange(cell, arenaStart, arenaEnd) \
    ((size_t)arenaStart <= (size_t)cell) && ((size_t)cell < (size_t)arenaEnd)
#define OFFSET(n, a) (((size_t)(n)) & ((a)-1))

#define ASSERTREPORT(line, cond) \
    if (!(cond)) { DebugPrintf("OSCheckHeap: Failed " #cond " in %d", line); return -1; }

static inline Cell *DLAddFront(Cell *list, Cell *cell)
{
    cell->next = list;
    cell->prev = 0;
    if (list) {
        list->prev = cell;
    }
    return cell;
}

static inline Cell *DLExtract(Cell *list, Cell *cell)
{
    if (cell->next) {
        cell->next->prev = cell->prev;
    }
    if (cell->prev == 0) {
        return cell->next;
    }
    cell->prev->next = cell->next;
    return list;
}

static inline Cell *DLInsert(Cell *list, Cell *cell)
{
    Cell *prev;
    Cell *next;

    for (next = list, prev = 0; next != 0; prev = next, next = next->next) {
        if (cell <= next) {
            break;
        }
    }

    cell->next = next;
    cell->prev = prev;
    if (next) {
        next->prev = cell;
        if ((unsigned char *)cell + cell->size == (unsigned char *)next) {
            cell->size += next->size;
            next = next->next;
            cell->next = next;
            if (next) {
                next->prev = cell;
            }
        }
    }
    if (prev) {
        prev->next = cell;
        if ((unsigned char *)prev + prev->size == (unsigned char *)cell) {
            prev->size += cell->size;
            prev->next = next;
            if (next) {
                next->prev = prev;
            }
        }
        return list;
    }
    return cell;
}

void *OSAllocFromHeap(int heap, unsigned long size)
{
    HeapDesc *hd;
    Cell *cell;
    Cell *best;
    Cell *newCell;
    long leftoverSize;

    hd = &HeapArray[heap];
    size += HEADERSIZE;
    size = ROUND_UP(size);

    best = 0;
    for (cell = hd->free; cell != 0; cell = cell->next) {
        if ((signed)size <= (signed)cell->size) {
            if (best == 0 || best->size > cell->size) {
                best = cell;
            }
        }
    }
    cell = best;

    if (cell == 0) {
        return 0;
    }

    leftoverSize = cell->size - size;
    if (leftoverSize < MINOBJSIZE) {
        hd->free = DLExtract(hd->free, cell);
    } else {
        cell->size = size;
        newCell = (Cell *)((unsigned char *)cell + size);
        newCell->size = leftoverSize;
        newCell->prev = cell->prev;
        newCell->next = cell->next;
        if (newCell->next != 0) {
            newCell->next->prev = newCell;
        }
        if (newCell->prev != 0) {
            newCell->prev->next = newCell;
        } else {
            hd->free = newCell;
        }
    }

    hd->allocated = DLAddFront(hd->allocated, cell);
    return (unsigned char *)cell + HEADERSIZE;
}

void OSFreeToHeap(int heap, void *ptr)
{
    HeapDesc *hd;
    Cell *cell;

    cell = (Cell *)((char *)ptr - HEADERSIZE);
    hd = &HeapArray[heap];
    hd->allocated = DLExtract(hd->allocated, cell);
    hd->free = DLInsert(hd->free, cell);
}

extern "C" int OSSetCurrentHeap(int heap)
{
    int prev;

    prev = __OSCurrHeap;
    __OSCurrHeap = heap;
    return prev;
}

void *OSInitAlloc(void *arenaStart, void *arenaEnd, int maxHeaps)
{
    size_t arraySize;
    int i;
    HeapDesc *hd;

    arraySize = maxHeaps * sizeof(HeapDesc);
    HeapArray = (HeapDesc *)arenaStart;
    NumHeaps = maxHeaps;

    for (i = 0; i < NumHeaps; i++) {
        hd = &HeapArray[i];
        hd->size = -1;
        hd->free = hd->allocated = 0;
    }
    __OSCurrHeap = -1;
    arenaStart = (char *)HeapArray + arraySize;
    arenaStart = (void *)ROUND_UP((size_t)arenaStart);
    ArenaStart = arenaStart;
    ArenaEnd = (void *)ROUND_DOWN((size_t)arenaEnd);
    return arenaStart;
}

extern "C" int OSCreateHeap(void *start, void *end)
{
    int heap;
    HeapDesc *hd;
    Cell *cell;

    start = (void *)ROUND_UP((size_t)start);
    end = (void *)ROUND_DOWN((size_t)end);

    for (heap = 0; heap < NumHeaps; heap++) {
        hd = &HeapArray[heap];
        if (hd->size < 0) {
            hd->size = (char *)end - (char *)start;
            cell = (Cell *)start;
            cell->prev = 0;
            cell->next = 0;
            cell->size = hd->size;
            hd->free = cell;
            hd->allocated = 0;
            return heap;
        }
    }
    return -1;
}

extern "C" void OSDestroyHeap(int heap)
{
    HeapDesc *hd = &HeapArray[heap];

    hd->size = -1;
    hd->free = hd->allocated = 0;
}

extern "C" long OSCheckHeap(int heap)
{
    HeapDesc *hd;
    Cell *cell;
    long total = 0;
    long free = 0;

    ASSERTREPORT(959, HeapArray);
    ASSERTREPORT(960, 0 <= heap && heap < NumHeaps);
    hd = &HeapArray[heap];
    ASSERTREPORT(963, 0 <= hd->size);

    ASSERTREPORT(965, hd->allocated == NULL || hd->allocated->prev == NULL);
    for (cell = hd->allocated; cell; cell = cell->next) {
        ASSERTREPORT(968, InRange(cell, ArenaStart, ArenaEnd));
        ASSERTREPORT(969, OFFSET(cell, ALIGNMENT) == 0);
        ASSERTREPORT(970, cell->next == NULL || cell->next->prev == cell);
        ASSERTREPORT(971, MINOBJSIZE <= cell->size);
        ASSERTREPORT(972, OFFSET(cell->size, ALIGNMENT) == 0);
        total += cell->size;
        ASSERTREPORT(975, 0 < total && total <= hd->size);
    }

    ASSERTREPORT(983, hd->free == NULL || hd->free->prev == NULL);
    for (cell = hd->free; cell; cell = cell->next) {
        ASSERTREPORT(986, InRange(cell, ArenaStart, ArenaEnd));
        ASSERTREPORT(987, OFFSET(cell, ALIGNMENT) == 0);
        ASSERTREPORT(988, cell->next == NULL || cell->next->prev == cell);
        ASSERTREPORT(989, MINOBJSIZE <= cell->size);
        ASSERTREPORT(990, OFFSET(cell->size, ALIGNMENT) == 0);
        ASSERTREPORT(991, cell->next == NULL || (char*) cell + cell->size < (char*) cell->next);
        total += cell->size;
        free = cell->size + free;
        free -= HEADERSIZE;
        ASSERTREPORT(995, 0 < total && total <= hd->size);
    }

    ASSERTREPORT(1002, total == hd->size);
    return free;
}

/* Nothing calls this and the linker drops it; its messages stand ahead of
 * OSCheckHeap's in .rodata. Written after the SDK's OSDumpHeap. */
void OSDumpHeap(int heap)
{
    HeapDesc *hd;
    Cell *cell;

    DebugPrintf("\nOSDumpHeap(%d):\n", heap);
    hd = &HeapArray[heap];
    if (hd->size < 0) {
        DebugPrintf("--------Inactive\n");
        return;
    }
    DebugPrintf("addr\tsize\t\tend\tprev\tnext\n");
    DebugPrintf("--------Allocated\n");
    for (cell = hd->allocated; cell; cell = cell->next) {
        DebugPrintf("%x\t%d\t%x\t%x\t%x\n", cell, cell->size, (char *)cell + cell->size, cell->prev, cell->next);
    }
    DebugPrintf("--------Free\n");
    for (cell = hd->free; cell; cell = cell->next) {
        DebugPrintf("%x\t%d\t%x\t%x\t%x\n", cell, cell->size, (char *)cell + cell->size, cell->prev, cell->next);
    }
}

void MemoryHeap_GetStats(int heap, long *total, long *largest, long *count)
{
    const Cell *cell;
    long sum = 0;
    long max = 0;
    long n = 0;

    for (cell = ((const HeapDesc *)HeapArray)[heap].free; cell != 0; cell = cell->next) {
        n++;
        sum += cell->size;
        if (max <= cell->size) {
            max = cell->size;
        }
    }
    *total = sum;
    *largest = max;
    *count = n;
}

unsigned int TEXPalette_GetTotalLoadedSize(void)
{
    return g_texPaletteTotalLoadedSize;
}

/* The heap state, .sbss 0x806D1200..0x806D1210. A C unit lays its zero data
 * out last definition first, so the definitions stand here in reverse. */
HeapDesc *HeapArray;
int NumHeaps;
void *ArenaStart;
void *ArenaEnd;

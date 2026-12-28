/* The cup round table, 0x801F9820..0x801F98E8: its course/variant/reverse
 * getters over CupRoundParamTable, then the singleton release/get pair that
 * ends the unit. It has no state of its own: it lives in a static byte,
 * which the destructor clears. */
#include "game/CupRoundTable.h"
#include "game/types/CupRoundParams.h"
typedef struct CupRoundTable {
    unsigned char unused;
} CupRoundTable;

#include "game/types/mem_fns.h"
/* C lays tentative definitions out in reverse: the pointer comes first, the
 * 32-byte aligned storage 0x1C bytes after it. */
CupRoundTable *g_cupRoundTable;
CupRoundTable g_cupRoundTableStorage __attribute__((aligned(32)));

/* [cup][round]: the unit's .rodata. */
const CupRoundParams CupRoundParamTable[8][8] = {
    { { 0, 0, 0, 0 }, { 1, 0, 0, 0 }, { 0, 1, 0, 0 }, { 1, 2, 0, 1 }, { 0, 0, 1, 1 }, { 1, 1, 1, 1 }, { 0, 2, 0, 1 }, { 1, 2, 0, 1 } },
    { { 0, 0, 0, 0 }, { 1, 0, 0, 0 }, { 0, 1, 0, 0 }, { 1, 1, 0, 1 }, { 0, 1, 1, 1 }, { 1, 1, 1, 1 }, { 0, 2, 0, 1 }, { 1, 2, 0, 1 } },
    { { 0, 0, 0, 0 }, { 1, 0, 0, 0 }, { 0, 1, 0, 0 }, { 1, 1, 0, 1 }, { 0, 1, 1, 1 }, { 1, 1, 1, 1 }, { 0, 2, 0, 1 }, { 1, 2, 0, 1 } },
    { { 0, 0, 0, 0 }, { 1, 0, 0, 0 }, { 0, 1, 0, 0 }, { 1, 1, 0, 1 }, { 0, 2, 1, 1 }, { 1, 2, 1, 1 }, { 0, 3, 0, 1 }, { 1, 3, 0, 1 } },
    { { 0, 0, 0, 1 }, { 1, 0, 0, 1 }, { 0, 1, 0, 1 }, { 1, 1, 0, 1 }, { 0, 1, 1, 1 }, { 1, 1, 1, 1 }, { 0, 2, 0, 1 }, { 1, 2, 0, 1 } },
    { { 0, 0, 0, 0 }, { 1, 0, 0, 0 }, { 0, 2, 0, 0 }, { 1, 2, 0, 1 }, { 0, 1, 1, 1 }, { 1, 1, 1, 1 }, { 0, 3, 0, 1 }, { 1, 3, 0, 1 } },
    { { 0, 0, 0, 0 }, { 1, 0, 0, 0 }, { 0, 2, 0, 0 }, { 1, 2, 0, 1 }, { 0, 1, 1, 1 }, { 1, 1, 1, 1 }, { 0, 3, 0, 1 }, { 1, 3, 0, 1 } },
    { { 0, 0, 0, 0 }, { 1, 0, 0, 0 }, { 0, 2, 0, 0 }, { 1, 2, 0, 1 }, { 0, 1, 1, 1 }, { 1, 1, 1, 1 }, { 0, 3, 0, 1 }, { 1, 3, 0, 1 } },
};

int CupRoundTable_GetReverse(CupRoundTable *self, int cup, int roundIndex) {
    cup -= 1;
    return CupRoundParamTable[cup][roundIndex].reverse;
}

int CupRoundTable_GetVariant(CupRoundTable *self, int cup, int roundIndex) {
    cup -= 1;
    return CupRoundParamTable[cup][roundIndex].variant;
}

int CupRoundTable_GetCourse(CupRoundTable *self, int cup, int roundIndex) {
    cup -= 1;
    return CupRoundParamTable[cup][roundIndex].course;
}

static inline void DestroyInstance(CupRoundTable *inst) {
    if (inst != 0) {
        memset(&g_cupRoundTableStorage, 0, sizeof(CupRoundTable));
    }
}

void CupRoundTable_Destroy(void) {
    if (g_cupRoundTable != 0) {
        DestroyInstance(g_cupRoundTable);
        g_cupRoundTable = 0;
    }
}

CupRoundTable *CupRoundTable_GetInstance(void) {
    if (g_cupRoundTable == 0) {
        g_cupRoundTable = &g_cupRoundTableStorage;
    }
    return g_cupRoundTable;
}

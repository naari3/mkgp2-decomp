/* The cup round table, 0x801F9820..0x801F98E8: its course/variant/reverse
 * getters over CupRoundParamTable, then the singleton release/get pair that
 * ends the unit. It has no state of its own: it lives in a static byte,
 * which the destructor clears. */
#include "game/CupRoundTable.h"
#include "game/types/CupRoundParams.h"

#include "game/types/mem_fns.h"
/* C lays tentative definitions out in reverse: the pointer comes first, the
 * 32-byte aligned storage 0x1C bytes after it. */
CupRoundTable *g_cupRoundTable;
CupRoundTable g_cupRoundTableStorage __attribute__((aligned(32)));

/* [cup][round]: the unit's .rodata. */
const CupRoundParams CupRoundParamTable[8][8] = {
    { { 0, 0, 0, 0 }, { 1, 0, 0, 0 }, { 0, 1, 0, 0 }, { 1, 2, 0, 1 }, { 0, 0, 1, 1 }, { 1, 1, 1, 1 }, { 0, 2, 0, 1 }, { 1, 2, 0, 1 } }, /* CUP_MR */
    { { 0, 0, 0, 0 }, { 1, 0, 0, 0 }, { 0, 1, 0, 0 }, { 1, 1, 0, 1 }, { 0, 1, 1, 1 }, { 1, 1, 1, 1 }, { 0, 2, 0, 1 }, { 1, 2, 0, 1 } }, /* CUP_DK */
    { { 0, 0, 0, 0 }, { 1, 0, 0, 0 }, { 0, 1, 0, 0 }, { 1, 1, 0, 1 }, { 0, 1, 1, 1 }, { 1, 1, 1, 1 }, { 0, 2, 0, 1 }, { 1, 2, 0, 1 } }, /* CUP_WC */
    { { 0, 0, 0, 0 }, { 1, 0, 0, 0 }, { 0, 1, 0, 0 }, { 1, 1, 0, 1 }, { 0, 2, 1, 1 }, { 1, 2, 1, 1 }, { 0, 3, 0, 1 }, { 1, 3, 0, 1 } }, /* CUP_PC */
    { { 0, 0, 0, 1 }, { 1, 0, 0, 1 }, { 0, 1, 0, 1 }, { 1, 1, 0, 1 }, { 0, 1, 1, 1 }, { 1, 1, 1, 1 }, { 0, 2, 0, 1 }, { 1, 2, 0, 1 } }, /* CUP_KP */
    { { 0, 0, 0, 0 }, { 1, 0, 0, 0 }, { 0, 2, 0, 0 }, { 1, 2, 0, 1 }, { 0, 1, 1, 1 }, { 1, 1, 1, 1 }, { 0, 3, 0, 1 }, { 1, 3, 0, 1 } }, /* CUP_RB */
    { { 0, 0, 0, 0 }, { 1, 0, 0, 0 }, { 0, 2, 0, 0 }, { 1, 2, 0, 1 }, { 0, 1, 1, 1 }, { 1, 1, 1, 1 }, { 0, 3, 0, 1 }, { 1, 3, 0, 1 } }, /* CUP_YI */
    { { 0, 0, 0, 0 }, { 1, 0, 0, 0 }, { 0, 2, 0, 0 }, { 1, 2, 0, 1 }, { 0, 1, 1, 1 }, { 1, 1, 1, 1 }, { 0, 3, 0, 1 }, { 1, 3, 0, 1 } } /* CUP_DN */
};

CupRoundTable *CupRoundTable::GetInstance(void) {
    if (g_cupRoundTable == 0) {
        g_cupRoundTable = &g_cupRoundTableStorage;
    }
    return g_cupRoundTable;
}

static void DestroyInstance(CupRoundTable *inst) {
    if (inst != 0) {
        memset(&g_cupRoundTableStorage, 0, sizeof(CupRoundTable));
    }
}

void CupRoundTable::Destroy(void) {
    if (g_cupRoundTable != 0) {
        DestroyInstance(g_cupRoundTable);
        g_cupRoundTable = 0;
    }
}

int CupRoundTable::GetCourse(int cup, int roundIndex) {
    cup--;
    return CupRoundParamTable[cup][roundIndex].course;
}

int CupRoundTable::GetVariant(int cup, int roundIndex) {
    cup--;
    return CupRoundParamTable[cup][roundIndex].variant;
}

int CupRoundTable::GetReverse(int cup, int roundIndex) {
    cup--;
    return CupRoundParamTable[cup][roundIndex].reverse;
}

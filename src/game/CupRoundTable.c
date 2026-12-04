/* The cup round table singleton, 0x801F9888..0x801F98E8 (joined 12-04 from
 * CupRoundTable_Destroy.c and CupRoundTable_GetInstance.c). It has no state
 * of its own: it lives in a static byte, which the destructor clears. */
typedef struct CupRoundTable {
    unsigned char unused;
} CupRoundTable;

extern void *memset(void *dst, int c, unsigned long n);
extern CupRoundTable *g_cupRoundTable;
extern CupRoundTable g_cupRoundTableStorage;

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

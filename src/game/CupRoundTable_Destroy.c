extern void *memset(void *dst, int c, unsigned long n);
extern void *g_cupRoundTable;
extern char lbl_806D19A0[8];

static inline void DestroyInstance(void *inst) {
    if (inst != 0) {
        memset(lbl_806D19A0, 0, 1);
    }
}

void CupRoundTable_Destroy(void) {
    if (g_cupRoundTable != 0) {
        DestroyInstance(g_cupRoundTable);
        g_cupRoundTable = 0;
    }
}

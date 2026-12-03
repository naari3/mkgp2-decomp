/* The table singleton has no state of its own: it lives in a static byte. */
typedef struct CupRoundTable {
    unsigned char unused;
} CupRoundTable;

extern CupRoundTable *g_cupRoundTable;
extern CupRoundTable g_cupRoundTableStorage;

CupRoundTable *CupRoundTable_GetInstance(void) {
    if (g_cupRoundTable == 0) {
        g_cupRoundTable = &g_cupRoundTableStorage;
    }
    return g_cupRoundTable;
}

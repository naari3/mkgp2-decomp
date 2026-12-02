typedef int s32;
typedef s32 M2C_UNK;
#define NULL 0

extern M2C_UNK *g_cupRoundTable;
extern M2C_UNK lbl_806D19A0;

M2C_UNK *CupRoundTable_GetInstance(void) {
    if ((M2C_UNK *) g_cupRoundTable == NULL) {
        g_cupRoundTable = &lbl_806D19A0;
    }
    return g_cupRoundTable;
}

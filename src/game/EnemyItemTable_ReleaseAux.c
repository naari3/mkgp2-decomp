/* ---- EnemyItemTable_ReleaseAux.c ---- */
extern void MemoryManager_TimedFree(void *p);
extern void *lbl_806D1890;

void EnemyItemTable_ReleaseAux(void) {
    if (lbl_806D1890 != 0) {
        MemoryManager_TimedFree(lbl_806D1890);
    }
    lbl_806D1890 = 0;
}

/* ---- EnemyItemTable_GetAux.c ---- */
extern void *Alloc(int size);
extern void *lbl_806D1890;

void *EnemyItemTable_GetAux(void) {
    if (lbl_806D1890 == 0) {
        lbl_806D1890 = Alloc(1);
    }
    return lbl_806D1890;
}

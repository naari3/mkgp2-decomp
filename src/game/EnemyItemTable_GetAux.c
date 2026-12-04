extern void *Alloc(int size);
extern void *lbl_806D1890;

void *EnemyItemTable_GetAux(void) {
    if (lbl_806D1890 == 0) {
        lbl_806D1890 = Alloc(1);
    }
    return lbl_806D1890;
}

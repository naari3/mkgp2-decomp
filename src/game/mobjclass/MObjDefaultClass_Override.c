extern void *lbl_806D167C;
extern unsigned char g_adjustColorMObjClass[];
extern void *HSD_MObjGetDefaultClass(void);
extern void HSD_MObjSetDefaultClass(void *info);

int MObjDefaultClass_Override(void) {
    if (lbl_806D167C != 0) {
        return 0;
    }
    lbl_806D167C = HSD_MObjGetDefaultClass();
    HSD_MObjSetDefaultClass(g_adjustColorMObjClass);
    return 1;
}

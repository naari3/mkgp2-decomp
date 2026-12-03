typedef struct MObjView MObjView;

#include "game/types/MObjClassView.h"

extern MObjClassView hsdMObj;
extern MObjClassView g_adjustColorMObjClass;
extern const char lbl_80376FC4[];
extern const char lbl_80376FD8[];
extern void hsdInitClassInfo(MObjClassView *, MObjClassView *, const char *, const char *, unsigned int, unsigned int);
extern int AdjustColorMObj_Load(MObjView *, void *);
extern void *AdjustColorMObj_SetupTev(MObjView *, void *, void **);

void AdjustColorMObj_InitClass(void) {
    hsdInitClassInfo(&g_adjustColorMObjClass, &hsdMObj, lbl_80376FC4, lbl_80376FD8, 0x54, 0x24);
    g_adjustColorMObjClass.load = AdjustColorMObj_Load;
    g_adjustColorMObjClass.setupTev = AdjustColorMObj_SetupTev;
}

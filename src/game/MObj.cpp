// Narrow target-derived views: HSD callback at +0x40, material field at +0x20.
struct MObjView { unsigned char base[0x20]; unsigned int field20; };
#include "game/types/MObjClassView.h"
extern "C" {
extern MObjClassView g_modelMObjClassInfo, hsdMObj;
extern const char lbl_802E9CC8[], lbl_802E9CEC[];
extern char *g_mobjLoadOwner;
void hsdInitClassInfo(MObjClassView*, MObjClassView*, const char*, const char*, unsigned int, unsigned int);
int MObj_InitMember(MObjView*, void*);
void MObj_ClassInit(void) {
    hsdInitClassInfo(&g_modelMObjClassInfo, &hsdMObj, lbl_802E9CC8, lbl_802E9CEC, 0x54, 0x24);
    g_modelMObjClassInfo.load = MObj_InitMember;
}
int MObj_InitMember(MObjView* self, void* arg) {
    int result = hsdMObj.load(self, arg);
    if (result != 0) return result;
    self->field20 = (unsigned int)g_mobjLoadOwner;
    return 0;
}
}

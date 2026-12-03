#include "game/mapobject/mapobject.h"

#include "game/types/SwitchList.h"
extern "C" {
void *GetCourseScene3D();
void CObj_LoadProjMatrix(void *, Vec3f *);
unsigned char Cull_SphereInFrustum(Vec3f *, float);
float PSVECSquareMag(const Vec3f *);
void HSD_JObjClearFlags(HSD_JObj *, unsigned int);
void HSD_JObjSetFlags(HSD_JObj *, unsigned int);
extern const float lbl_806D8E98;

void DistanceSwitchList_Update(SwitchList *self) {
    for (SwitchNode *entry = self->head; entry; entry = entry->next) {
        if (lbl_806D8E98 != entry->radius) {
            if (Cull_SphereInFrustum(&entry->center, entry->radius)) {
                Vec3f pos;
                CObj_LoadProjMatrix(GetCourseScene3D(), &pos);
                Vec3_Subtract(&entry->center, &pos, &pos);
                if (PSVECSquareMag(&pos) > entry->distanceSquared) {
                    HSD_JObjClearFlags(entry->lowDetail, 0x10);
                    HSD_JObjSetFlags(entry->highDetail, 0x10);
                } else {
                    HSD_JObjSetFlags(entry->lowDetail, 0x10);
                    HSD_JObjClearFlags(entry->highDetail, 0x10);
                }
            } else {
                HSD_JObjSetFlags(entry->lowDetail, 0x10);
                HSD_JObjSetFlags(entry->highDetail, 0x10);
            }
        }
    }
}
}

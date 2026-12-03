#include "game/mapobject/mapobject.h"

#include "game/types/ZoneVolume.h"
#include "game/types/ZoneVisibility.h"
extern "C" {
void *GetCourseScene3D();
void CObj_GetEyePosition(void *, Vec3f *);
void HSD_JObjClearFlagsAll(HSD_JObj *, unsigned int);
void HSD_JObjSetFlagsAll(HSD_JObj *, unsigned int);

void ZoneVisibility_Update(ZoneVisibility *self) {
    Vec3f pos;
    unsigned int mask;
    Zone *zone;
    if (!self->zones) return;
    void *scene = GetCourseScene3D();
    if (!scene) return;
    CObj_GetEyePosition(scene, &pos);
    self->cur = -1;
    for (zone = self->zones; zone; zone = zone->next) {
        unsigned char contains;
        if (zone->vol) contains = zone->vol->Contains(&pos);
        else contains = 0;
        if (contains) {
            mask = zone->GetMask();
            for (int i = 0; i < self->count; i++) {
                HSD_JObj *joint = self->joints[i];
                if (joint) {
                    if (mask & (1 << i)) HSD_JObjClearFlagsAll(joint, 0x10);
                    else HSD_JObjSetFlagsAll(joint, 0x10);
                }
            }
            self->cur = zone->id;
            break;
        }
    }
}
}

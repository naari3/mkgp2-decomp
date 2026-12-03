extern "C" {
void *AllocArray(int size);
void Object_SetJObjScaleXYZ(void *, float, float, float);
void Object_SetJObjRotationY(void *, float);
void clNormal3D_SetScale(void *, float, int, float, float, float);
int Object_SetField8_AndDirty(void *, float);
void clNormal3D_Exec(void *);
unsigned char IsSpawnTableTerminator(void *);
unsigned char Terrain_GetGroundHeight(float *pos, float *height, int, int);
extern char lbl_8037DA7C[];
}

#include "game/types/clNormal3D.h"
#include "game/types/Banana.h"
#include "game/types/BananaField.h"

struct SpawnEntry {
    float pos[3];
    int extra;
};


extern SpawnEntry *BananaPositionData_Init_data_806CFCD0[2];

BananaField::BananaField(int course) {
    SpawnEntry *spawn;
    int i;
    float height;

    model = 0;
    items = 0;
    count = 0;
    hit = 0;
    model = new clNormal3D(lbl_8037DA7C, 1);
    Object_SetJObjScaleXYZ(model, 2.5f, 2.5f, 2.5f);
    Object_SetJObjRotationY(model, 3.141592f);
    clNormal3D_SetScale(model, 0.0f, 0, 1.0f, 0.0f, 0.0f);
    Object_SetField8_AndDirty(model, 153.0f);
    clNormal3D_Exec(model);
    spawn = BananaPositionData_Init_data_806CFCD0[course];
    count = 0;
    while (1) {
        if (IsSpawnTableTerminator(&spawn[count])) {
            break;
        }
        count++;
    }
    if (count <= 0) {
        count = 0;
        return;
    }
    items = (Banana *)AllocArray(count * sizeof(Banana));
    for (i = 0; i < count; i++) {
        items[i].state = 0;
        items[i].x = spawn[i].pos[0];
        items[i].y = spawn[i].pos[1];
        items[i].z = spawn[i].pos[2];
        if (Terrain_GetGroundHeight(&items[i].x, &height, 0, 0)) {
            items[i].y = height;
        }
    }
}

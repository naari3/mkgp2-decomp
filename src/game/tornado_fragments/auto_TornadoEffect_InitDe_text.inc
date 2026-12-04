#include "game/types/c_region.h"
C_REGION_BEGIN
/* === extracted from auto_TornadoEffect_InitDe_text === */
/* Copy into the TU between forward decls and function bodies; */
/* keep emit order = target section layout (do not sort). */

/* TornadoEffect_InitDetails @ 0x80056CB0 (size 0x210). The spawn position
 * comes in f1..f3, passed straight through from TornadoEffect_Ctor. */

extern void *DrawEffect_SetU32CC(void *eff, int v); /* +0xCC: the owning driver */
extern void Object_SetColorAlphaOnly(void *obj, float a, int idx);
extern void Object_SetJObjScaleXYZ(void *obj, float x, float y, float z);
extern const float lbl_806D28D4;
extern const float lbl_806D28D8;
extern const float lbl_806D28DC;
extern unsigned int TornadoEffect_InitDetails_rodata_802EDC54[];
extern const unsigned int lbl_802EDC60[]; /* tornado.dat */

C_REGION_END
#pragma cplusplus on
#include "game/types/clNormal3D.h"

#pragma exceptions on
extern "C" void TornadoEffect_InitDetails(TornadoEffect *self, KartDriver *arg, float x, float y, float z)
{
    Vec pos = *(const Vec *)TornadoEffect_InitDetails_rodata_802EDC54;
    pos.x = x;
    pos.y = y;
    pos.z = z;
    self->effect = DrawEffect_SpawnWithDescriptor(1, pos);
    DrawEffect_SetU32CC(self->effect, (int)arg);
    self->matrixRow.x = lbl_806D28C8;
    self->matrixRow.y = lbl_806D28C8;
    self->matrixRow.z = lbl_806D28C8;
    self->localMatrix[0] = lbl_806D28C8;
    self->localMatrix[1] = lbl_806D28C8;
    self->localMatrix[2] = lbl_806D28C8;
    self->localMatrix[3] = lbl_806D28C8;
    self->localMatrix[4] = lbl_806D28C8;
    self->localMatrix[5] = lbl_806D28C8;
    self->localMatrix[6] = lbl_806D28C8;
    self->localMatrix[7] = lbl_806D28C8;
    self->localMatrix[8] = lbl_806D28C8;
    self->localMatrix[9] = lbl_806D28C8;
    self->localMatrix[10] = lbl_806D28C8;
    self->localMatrix[11] = lbl_806D28C8;
    self->localMatrix[12] = lbl_806D28C8;
    self->localMatrix[13] = lbl_806D28C8;
    self->localMatrix[14] = lbl_806D28C8;
    self->localMatrix[15] = lbl_806D28C8;
    self->localMatrix[15] = lbl_806D28CC;
    self->localMatrix[10] = lbl_806D28CC;
    self->localMatrix[5] = lbl_806D28CC;
    self->localMatrix[0] = lbl_806D28CC;
    self->steer = lbl_806D28C8;
    self->initialTireStrength = lbl_806D28C8;
    self->fullTireStrength = 0;
    self->tireStrength = lbl_806D28C8;
    self->tireRate = lbl_806D28C8;
    self->suppressTireEffect = 0;
    self->pendingTireStrength = lbl_806D28C8;
    self->leftTerrainType = 0;
    self->rightTerrainType = 0;
    self->flagD0 = 0;
    self->flagD1 = 0;
    self->warpTransit = 0;
    self->warpFrames = 0;
    self->scaleMode = 0;
    self->scale.x = lbl_806D28CC;
    self->scale.y = lbl_806D28CC;
    self->scale.z = lbl_806D28CC;
    self->targetScale.x = lbl_806D28CC;
    self->targetScale.y = lbl_806D28CC;
    self->targetScale.z = lbl_806D28CC;
    self->flagF8 = 0;
    self->valueFC = lbl_806D28C8;
    self->wheelScaleMode = 0;
    self->wheelScale = lbl_806D28CC;
    self->wheelScaleStep = lbl_806D28D0;
    self->previousSpinAngle = lbl_806D28C8;
    self->spinAngle = lbl_806D28C8;
    self->renderFrames = -1;
    self->targetLean = lbl_806D28C8;
    self->lean = lbl_806D28C8;
    self->visualState = 0;
    self->secondaryVisualState = 0;
    self->drawSpecialEffect = 0;
    self->visualStateFrames = 0;
    self->secondaryVisualStateFrames = 0;
    self->itemCooldown = 0;
    self->shadowAreaFrames = 0;
    self->scaleChange = 0;
    self->wheelScaleChange = 0;
    self->primaryItem = -1;
    self->secondaryItem = -1;
    self->model = new clNormal3D((const char *)lbl_802EDC60, 1);
    if (self->tireEffectsEnabled == 1) {
        Object_SetColorAlphaOnly(self->model, lbl_806D28D4, 0);
    } else {
        Object_SetColorAlphaOnly(self->model, lbl_806D28D8, 0);
    }
    Object_SetJObjScaleXYZ(self->model, lbl_806D28CC, lbl_806D28DC, lbl_806D28CC);
}
#pragma exceptions reset
#pragma cplusplus reset

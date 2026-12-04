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
    self->matrixRow.x = 0.0f;
    self->matrixRow.y = 0.0f;
    self->matrixRow.z = 0.0f;
    self->localMatrix[0] = 0.0f;
    self->localMatrix[1] = 0.0f;
    self->localMatrix[2] = 0.0f;
    self->localMatrix[3] = 0.0f;
    self->localMatrix[4] = 0.0f;
    self->localMatrix[5] = 0.0f;
    self->localMatrix[6] = 0.0f;
    self->localMatrix[7] = 0.0f;
    self->localMatrix[8] = 0.0f;
    self->localMatrix[9] = 0.0f;
    self->localMatrix[10] = 0.0f;
    self->localMatrix[11] = 0.0f;
    self->localMatrix[12] = 0.0f;
    self->localMatrix[13] = 0.0f;
    self->localMatrix[14] = 0.0f;
    self->localMatrix[15] = 0.0f;
    self->localMatrix[15] = 1.0f;
    self->localMatrix[10] = 1.0f;
    self->localMatrix[5] = 1.0f;
    self->localMatrix[0] = 1.0f;
    self->steer = 0.0f;
    self->initialTireStrength = 0.0f;
    self->fullTireStrength = 0;
    self->tireStrength = 0.0f;
    self->tireRate = 0.0f;
    self->suppressTireEffect = 0;
    self->pendingTireStrength = 0.0f;
    self->leftTerrainType = 0;
    self->rightTerrainType = 0;
    self->flagD0 = 0;
    self->flagD1 = 0;
    self->warpTransit = 0;
    self->warpFrames = 0;
    self->scaleMode = 0;
    self->scale.x = 1.0f;
    self->scale.y = 1.0f;
    self->scale.z = 1.0f;
    self->targetScale.x = 1.0f;
    self->targetScale.y = 1.0f;
    self->targetScale.z = 1.0f;
    self->flagF8 = 0;
    self->valueFC = 0.0f;
    self->wheelScaleMode = 0;
    self->wheelScale = 1.0f;
    self->wheelScaleStep = 0.1f;
    self->previousSpinAngle = 0.0f;
    self->spinAngle = 0.0f;
    self->renderFrames = -1;
    self->targetLean = 0.0f;
    self->lean = 0.0f;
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
        Object_SetColorAlphaOnly(self->model, 0.3f, 0);
    } else {
        Object_SetColorAlphaOnly(self->model, 0.7f, 0);
    }
    Object_SetJObjScaleXYZ(self->model, 1.0f, 3.0f, 1.0f);
}
#pragma exceptions reset
#pragma cplusplus reset

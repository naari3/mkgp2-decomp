#include "game/types/HSD_JObj.h"

void Object_CopyFieldsRotPosScale(void *object, HSD_JObj *src, HSD_JObj *dst) {
    dst->translate.x = src->translate.x;
    dst->translate.y = src->translate.y;
    dst->translate.z = src->translate.z;
    dst->rotate.x = src->rotate.x;
    dst->rotate.y = src->rotate.y;
    dst->rotate.z = src->rotate.z;
    dst->rotate.w = src->rotate.w;
    dst->scale.x = src->scale.x;
    dst->scale.y = src->scale.y;
    dst->scale.z = src->scale.z;
}

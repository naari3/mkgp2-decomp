#include "game/types/TextManager.h"

void TexMgr_SetAngle(TextManager *text, float angle) {
    text->angle = angle;
}

void TexMgr_SetScale(TextManager *text, float sx, float sy) {
    text->scaleX = sx;
    text->scaleY = sy;
}

void TexMgr_SetPosZ(TextManager *text, float x, float y, float z) {
    text->x = x;
    text->y = y;
    text->z = z;
}

void TexMgr_SetPos(TextManager *text, float x, float y) {
    text->x = x;
    text->y = y;
}

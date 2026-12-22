#ifndef TEXT_DRAW_801F_H
#define TEXT_DRAW_801F_H
#include "game/FlowScene.h"
#include "game/types/TextManager.h"
#include "game/types/CharEntry.h"
extern "C" {
extern CharEntry g_glyphTable[];
void SpriteHandle_DrawOnce(ResCtrl *, int);
double sin(double);
double cos(double);
}
#endif

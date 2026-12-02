#include "game/types/SprCtx.h"
extern int lbl_80678A0C[];
extern int lbl_806D16E8;
extern SprCtx lbl_8067897C;
extern const float lbl_806D97E0;
extern void SpriteHandle_SetRGB(int h, int r, int g, int b);
extern void SpriteHandle_SetCornerAlpha(int h, int a);

void SprSlot_SetColor(float r, float g, float b, float a) {
    if (lbl_80678A0C[lbl_806D16E8] != -1) {
        lbl_8067897C.r = r;
        lbl_8067897C.g = g;
        lbl_8067897C.b2 = b;
        lbl_8067897C.alpha = a;
        SpriteHandle_SetRGB(lbl_80678A0C[lbl_806D16E8], (int)(lbl_806D97E0 * r), (int)(lbl_806D97E0 * g), (int)(lbl_806D97E0 * b));
        SpriteHandle_SetCornerAlpha(lbl_80678A0C[lbl_806D16E8], (int)(lbl_806D97E0 * a));
    }
}

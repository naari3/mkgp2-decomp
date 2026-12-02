typedef struct SprCtx {
    float a;
    float b;
    float c;
    float d;
    float e;
    float f;
} SprCtx;
extern int lbl_80678A0C[];
extern int lbl_806D16E8;
extern SprCtx lbl_8067897C;
extern void SpriteHandle_SetScale(int h, float x, float y);

void SprSlot_SetScale(float x, float y) {
    if (lbl_80678A0C[lbl_806D16E8] != -1) {
        lbl_8067897C.e = x;
        lbl_8067897C.f = y;
        SpriteHandle_SetScale(lbl_80678A0C[lbl_806D16E8], x, y);
    }
}

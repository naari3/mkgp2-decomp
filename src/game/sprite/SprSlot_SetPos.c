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
extern void SpriteHandle_SetPos(int h, float x, float y);

void SprSlot_SetPos(float x, float y) {
    if (lbl_80678A0C[lbl_806D16E8] != -1) {
        lbl_8067897C.c = x;
        lbl_8067897C.d = y;
        SpriteHandle_SetPos(lbl_80678A0C[lbl_806D16E8], x, y);
    }
}

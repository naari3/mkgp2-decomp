extern int lbl_80678A0C[];
extern int lbl_806D16E8;
extern void SpriteHandle_SetUV(int h, void *arg);

void SprSlot_SetUV(void *arg) {
    if (lbl_80678A0C[lbl_806D16E8] != -1) {
        SpriteHandle_SetUV(lbl_80678A0C[lbl_806D16E8], arg);
    }
}

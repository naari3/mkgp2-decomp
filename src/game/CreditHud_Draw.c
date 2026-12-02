typedef struct Obj {
    unsigned char pad_0[0x4];
    int f_4;
} Obj;

extern void SpriteAnim_Draw(int);

void CreditHud_Draw(void *p0) {
    SpriteAnim_Draw(((Obj *)p0)->f_4);
}

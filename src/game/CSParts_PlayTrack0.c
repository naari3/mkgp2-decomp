typedef struct Obj {
    unsigned char pad_0[0x18];
    int f_18;
} Obj;

extern void CSAnim_PlayTrack(int, int);

void CSParts_PlayTrack0(void *p0) {
    CSAnim_PlayTrack(((Obj *)p0)->f_18, 0);
}

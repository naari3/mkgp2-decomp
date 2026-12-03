/* The yes/no window's arrow (clCSPartsYNWindow): its animation at 0x18. */
typedef struct CSPartsArrow {
    unsigned char pad_0[0x18];
    int anim; /* 0x18 */
} CSPartsArrow;

extern void CSAnim_PlayTrack(int, int);

void CSParts_PlayTrack0(CSPartsArrow *self) {
    CSAnim_PlayTrack(self->anim, 0);
}

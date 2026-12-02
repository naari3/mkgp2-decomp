/*
 * InitRumbleController @ 0x80169D60 (size 0x90).
 *
 * Lazy-init for the global rumble controller state buffer (`lbl_806D15B0`,
 * .sbss). On first call, allocates a 0x20 byte buffer via Alloc(), stores
 * the device id in useJvs and clears both channels (the unrolled channel
 * loop gives the target's mixed byte/word store order). Returns 1 if the
 * buffer is (now) non-NULL, otherwise 0.
 *
 * Singleton dtk reversed-extab group `auto_InitRumbleController_text` --
 * the function has an extab/extabindex entry (Large-Frame flag, saved
 * GPR range r31). #pragma exceptions on/reset wraps the function so CW
 * auto-emits the extab/extabindex entry (same pattern as AI_GetYaw.c,
 * GetCourseSectionType.c).
 */

typedef struct RumbleState {
    unsigned char useJvs;
    unsigned char base[2];
    unsigned char out[2];
    char pad05[3];
    unsigned int mode[2];
    int duration[2];
    int timer[2];
} RumbleState;

extern RumbleState *lbl_806D15B0;
extern void *Alloc(int size);

#pragma exceptions on
int InitRumbleController(int deviceId) {
    RumbleState *p;
    int i;
    if (lbl_806D15B0 == 0) {
        p = (RumbleState *)Alloc(sizeof(RumbleState));
        if (p != 0) {
            p->useJvs = deviceId;
            for (i = 0; i < 2; i++) {
                p->base[i] = 0;
                p->out[i] = 0;
                p->mode[i] = 0;
                p->duration[i] = 0;
                p->timer[i] = 0;
            }
        }
        lbl_806D15B0 = p;
    }
    if (lbl_806D15B0 != 0) return 1;
    return 0;
}
#pragma exceptions reset

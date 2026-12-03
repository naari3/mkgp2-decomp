/* VfxBannerSequence_Tick (0x800B08FC): plays the 68-frame banner flipbook
 * (VfxBannerSequence_Tick_rodata_803297E0) from frame 82 on, preloading two frames ahead and
 * releasing the previous one, then fades in a full-screen overlay after
 * frame 110 and tears both sprites down after frame 190. */
extern "C" {
#include "game/DrawEffectAccess.h"
#include "game/types/DrawEffect.h"
}

#include "game/types/ResCtrl.h"

extern "C" {
extern const float lbl_806D5020; /* 320.0 */
extern const float lbl_806D5024; /* 240.0 */
extern const float lbl_806D5028; /* 1.0 */
extern const float lbl_806D502C; /* 640.0 */
extern const float lbl_806D5030; /* 480.0 */
extern const float lbl_806D5034; /* 0.0 */
extern const float lbl_806D503C; /* 255.0 */
extern const float lbl_806D5040; /* 2.0 */
extern const float lbl_806D5044; /* 0.1 */
extern void *VfxBannerSequence_Tick_rodata_803297E0[68];
void ResCtrl_Clear(ResCtrl *rc);
void *SpriteHandle_CreateDefault(ResCtrl *rc, int layer);
void SpriteHandle_SetActiveFlag(void *h, int on);
void SpriteLayer_SetResource(void *h, void *res);
void SpriteHandle_RecomputeCull(void *h);
void SpriteHandle_SetCornerAlpha(void *h, unsigned char alpha);
void SpriteHandle_Destroy(void *h);
void PreloadResource(void *res);
void ReleaseResource(void *res);
}

extern "C" void VfxBannerSequence_Tick(DrawEffect *self)
{
    switch (self->state) {
    case 0: {
        {
        ResCtrl banner;

        ResCtrl_Clear(&banner);
        banner.resId = (int)VfxBannerSequence_Tick_rodata_803297E0[0];
        banner.flag = 1;
        banner.x = lbl_806D5020;
        banner.y = lbl_806D5024;
        banner.z = lbl_806D5028;
        banner.scaleX = 2.0f;
        banner.scaleY = 2.0f;
        banner.blendMode = 1;
        banner.blendSrc = 4;
        banner.blendDst = 1;
        self->handle[0].ptr = SpriteHandle_CreateDefault(&banner, 6);
        SpriteHandle_SetActiveFlag(self->handle[0].ptr, 0);
        }
        {
        ResCtrl overlay;
        ResCtrl_Clear(&overlay);
        overlay.mode = 2;
        overlay.flag = 1;
        overlay.x = lbl_806D5020;
        overlay.y = lbl_806D5024;
        overlay.z = lbl_806D5028;
        overlay.width = lbl_806D502C;
        overlay.height = lbl_806D5030;
        overlay.colors[0] = 0;
        overlay.colors[1] = 0;
        overlay.colors[2] = 0;
        overlay.colors[3] = 0;
        self->handle[1].ptr = SpriteHandle_CreateDefault(&overlay, 0);
        SpriteHandle_SetActiveFlag(self->handle[1].ptr, 0);
        }

        self->param[0] = lbl_806D5034;
        self->timers[0] = 0;
        self->state++;
    }
    case 1: {
        int frame;
        int ahead;
        int behind;

        self->timers[0]++;
        frame = self->timers[0] - 82;
        ahead = frame + 2;
        behind = frame - 1;
        if (frame >= 0 && frame < 68) {
            SpriteLayer_SetResource(self->handle[0].ptr, VfxBannerSequence_Tick_rodata_803297E0[frame]);
            SpriteHandle_SetActiveFlag(self->handle[0].ptr, 1);
            SpriteHandle_RecomputeCull(self->handle[0].ptr);
        } else {
            SpriteHandle_SetActiveFlag(self->handle[0].ptr, 0);
        }
        if (ahead >= 0 && ahead < 68) {
            PreloadResource(VfxBannerSequence_Tick_rodata_803297E0[ahead]);
        }
        if (behind >= 0 && behind < 68) {
            ReleaseResource(VfxBannerSequence_Tick_rodata_803297E0[behind]);
        }
        if (self->timers[0] > 110) {
            self->param[0] += lbl_806D5044;
            if (1.0f < self->param[0]) {
                self->param[0] = 1.0f;
            }
            SpriteHandle_SetCornerAlpha(self->handle[1].ptr, (unsigned char)(int)(lbl_806D503C * self->param[0]));
            SpriteHandle_SetActiveFlag(self->handle[1].ptr, 1);
            SpriteHandle_RecomputeCull(self->handle[1].ptr);
        }
        if (self->timers[0] > 190) {
            SpriteHandle_Destroy(self->handle[0].ptr);
            SpriteHandle_Destroy(self->handle[1].ptr);
            DrawEffect_Free(self);
        }
        break;
    }
    }
}

/* KartShellRibbon_Update (0x800B3AA8): on its first tick it picks the
 * ribbon texture pair for the owner's player slot, from the cab/camera
 * state in arcade mode or from the PCB slot flags in mode 2. It falls back
 * to slot 6, preloads both textures and installs the draw callback. On
 * finish it releases them. */
#include "game/DrawEffectAccess.h"
#include "game/types/PlayerData.h"
#include "game/types/DrawEffect.h"
#include "game/types/KartDriver.h"

typedef struct RibbonTexIds { int id[4]; } RibbonTexIds;

extern RibbonTexIds Kart_rodata_803292E0;
extern int g_gameMode;
extern PlayerData g_playerData;
extern unsigned char g_namCamFlag;
extern unsigned char GetVBlankFlag(void);
extern unsigned char VBlankValue_Get(void);
extern unsigned char *PcbSlot_GetByIndex(int pcbIdx);
extern int FaceEffect_GetNameRes(int slot, int character, int alt);
extern void PreloadResource(int id);
extern void ReleaseResource(int id);
extern void KartShellRibbon_DrawCb(unsigned char *self);

void KartShellRibbon_Update(DrawEffect *self)
{
    if (!self->state) {
        KartDriver *driver = self->driver;
        RibbonTexIds tex;
        int slot;

        self->handle[0].id = -1;
        self->handle[1].id = -1;
        tex = Kart_rodata_803292E0;
        slot = driver->slot;
        if (g_gameMode == 0) {
            if (GetVBlankFlag() && VBlankValue_Get() != 1 && g_playerData.camera != 0 &&
                g_namCamFlag != 0 && slot != 6) {
                self->handle[0].id = FaceEffect_GetNameRes(slot, driver->chara, 0);
                self->handle[1].id = tex.id[slot];
            }
        } else if (g_gameMode == 2) {
            if (slot != 6 && ((PcbSlot_GetByIndex(slot)[3] >> 5) & 1)) {
                self->handle[0].id = FaceEffect_GetNameRes(slot, driver->chara, 1);
                self->handle[1].id = tex.id[slot];
            }
        }
        if (self->handle[0].id == -1 && self->handle[1].id == -1) {
            self->handle[0].id = FaceEffect_GetNameRes(6, driver->chara, 0);
            self->handle[1].id = -1;
        }
        if (self->handle[0].id != -1) {
            PreloadResource(self->handle[0].id);
        }
        if (self->handle[1].id != -1) {
            PreloadResource(self->handle[1].id);
        }
        self->slot.draw = (void (*)(VfxSlot *))KartShellRibbon_DrawCb;
        self->slot.drawArg = self;
        self->state++;
    }

    if (self->finished) {
        if (self->handle[0].id != -1) {
            ReleaseResource(self->handle[0].id);
        }
        if (self->handle[1].id != -1) {
            ReleaseResource(self->handle[1].id);
        }
        DrawEffect_Free(self);
    }
}

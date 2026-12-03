/* Overlay slots are created lazily, then attached to the active display. */
typedef struct OverlayRegistry {
    char pad[0xc];
    void *display;
    void *overlays[13];
} OverlayRegistry;

extern void *HudManager_CreatePart(OverlayRegistry *, int, int);
extern void *__dynamic_cast(void *, int, void *, void *, int);
extern void clCrsDisp_SetPath(void *, void *);
extern void clMrrDisp2_SetPath(void *, void *);
extern unsigned int HUD_RegisterOverlay_data_806D0A60[2];
extern unsigned int HUD_RegisterOverlay_data_806D0A68[2];
extern unsigned int s_clCDispInterface[2];

void HUD_RegisterOverlay(OverlayRegistry *self, int kind, int flag)
{
    void *display;
    if (!self->overlays[kind]) {
        self->overlays[kind] = HudManager_CreatePart(self, kind, flag);
    }
    if (!self->overlays[kind]) {
        return;
    }
    display = self->display;
    if (!display) {
        return;
    }
    switch (kind) {
    case 10:
        clCrsDisp_SetPath(__dynamic_cast(self->overlays[kind], 0, HUD_RegisterOverlay_data_806D0A68,
                              s_clCDispInterface, 0), display);
        break;
    case 11:
        break;
    case 12:
        clMrrDisp2_SetPath(__dynamic_cast(self->overlays[kind], 0, HUD_RegisterOverlay_data_806D0A60,
                              s_clCDispInterface, 0), display);
        break;
    }
}

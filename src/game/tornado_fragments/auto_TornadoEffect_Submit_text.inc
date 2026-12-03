/* TornadoEffect_SubmitRender @ 0x80056F40: queue TornadoEffect_RenderCallback
 * at the effect's joint position unless the kart is in the final-lap coin jump. */
extern unsigned char FinalLapCoinJump_CheckActiveForObject(void *kart);
extern void Object_GetJObjPositionVec(void *obj, Vec *out);
extern void clDrawMan_AddSorted(void *mgr, void (*fn)(), void *obj,
                                float x, float y, float z, float bias);
extern void TornadoEffect_RenderCallback(void *e);

extern void *g_drawManager;
extern const float lbl_806D28E4;

#pragma exceptions on

void TornadoEffect_SubmitRender(TornadoEffect *self) {
    Vec pos;

    if (FinalLapCoinJump_CheckActiveForObject(TE_PTR(self, 0xC)) == 0 &&
        self->renderFrames > 0) {
        Object_GetJObjPositionVec(TE_PTR(self, 0xA8), &pos);
        clDrawMan_AddSorted(g_drawManager == 0 ? 0 : g_drawManager,
                            (void (*)())TornadoEffect_RenderCallback, TE_PTR(self, 0xA8),
                            pos.x, pos.y, pos.z, lbl_806D28E4);
    }
}

#pragma exceptions reset

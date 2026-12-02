extern void TexMgr_SetTexture(void *tex, ...);

void FlowPanel_SetText(char *self, int tex, int idx) {
    TexMgr_SetTexture(((void **)(self + 0x5C))[idx], tex);
}

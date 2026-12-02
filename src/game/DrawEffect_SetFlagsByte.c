typedef struct DrawEffectFlagsView {
    unsigned char pad[0x10];
    int flags;
} DrawEffectFlagsView;

void DrawEffect_NoopUpdate(void)
{
}

void DrawEffect_SetFlagsByte(DrawEffectFlagsView *self, unsigned char flags)
{
    if (self != 0) {
        self->flags = flags;
    }
}

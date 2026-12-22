/* Minimal views of the fields actually accessed by this leaf bundle. */
typedef struct ObjectByte10View {
    unsigned char pad0[0xA];
    unsigned char byte10;
} ObjectByte10View;

typedef struct CObjLineBufferView {
    unsigned char pad0[0x3034];
    unsigned char lineBuffer[1];
} CObjLineBufferView;

/* One more display mode that counts as enabled, besides 1, 2 and 4. Nothing
 * in the linked program sets it. */
int g_enabledDisplayMode;

unsigned char IsDisplayModeEnabled(int mode)
{
    if (mode == 1) {
        return 1;
    }
    if (mode == 2) {
        return 1;
    }
    if (mode == 4) {
        return 1;
    }
    return mode == g_enabledDisplayMode;
}

int Object_SetByte10_Return1(ObjectByte10View *self, unsigned char value)
{
    self->byte10 = value;
    return 1;
}

void *CObj_GetLineBufferPtr(CObjLineBufferView *self)
{
    return self->lineBuffer;
}

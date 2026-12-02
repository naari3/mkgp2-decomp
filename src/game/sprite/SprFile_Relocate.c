typedef struct SprFile {
    unsigned char pad[0x18];
    unsigned int frames;
    unsigned int params;
} SprFile;

extern void SprFile_RelocateNodes(SprFile *f, unsigned int frames);

int SprFile_Relocate(SprFile *f, unsigned int params) {
    if (f == 0) {
        return 0;
    }
    f->frames += (unsigned int)f;
    if (params != 0) {
        f->params = params;
    } else {
        f->params += (unsigned int)f;
    }
    SprFile_RelocateNodes(f, f->frames);
    return 1;
}

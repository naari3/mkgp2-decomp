/* __dt__15clCGameCoinBaseFv: deleting destructor of a two-model preview holder. */
typedef struct PreviewModels {
    void *vtbl;
    void *body;
    void *extra;
} PreviewModels;

extern char __vt__15clCGameCoinBase[];
extern void Object_DtorWithGXSync(void *obj, int del);
extern void MemoryManager_TimedFree(void *p);

PreviewModels *__dt__15clCGameCoinBaseFv(PreviewModels *self, short flag)
{
    if (self != 0) {
        self->vtbl = __vt__15clCGameCoinBase;
        Object_DtorWithGXSync(self->body, 1);
        Object_DtorWithGXSync(self->extra, 1);
        if (flag > 0) {
            MemoryManager_TimedFree(self);
        }
    }
    return self;
}

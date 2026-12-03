typedef struct Inner Inner;
extern void __dt__12clModelGroupFv(Inner *p, short flag);
extern void MemoryManager_TimedFree(void *p);

typedef struct Outer {
    void *x0;
    Inner *inner;
} Outer;

Outer *clModelMgr_Delete(Outer *self, short flag) {
    if (self) {
        if (self->inner) {
            __dt__12clModelGroupFv(self->inner, 1);
        }
        if (flag > 0) {
            MemoryManager_TimedFree(self);
        }
    }
    return self;
}

/*
 * 0x8013EC58: clCSPartsChallenge's Draw (slot +0x1C of TrophyFx_vtable_8048EBCC).
 * Its code and exception table sit in front of ResultFx.c, so it is the first
 * function of that class's unit (ResultFx.c, GC/2.6); kept apart until that
 * unit is a real class too.
 */
extern "C" {
extern void fn_801A0004(void *p);
}

struct EffectHolder {
    char pad[0x2c];
    void **items[3];
};

extern "C" void fn_8013EC58(EffectHolder *h) {
    int i;
    for (i = 0; i < 3; i++) {
        if (h->items[i]) {
            fn_801A0004(*h->items[i]);
        }
    }
}

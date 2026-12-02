typedef struct Obj { void *vt; void *a; void *b; } Obj;

void *DObjGetNext(Obj *o) {
    if (o != 0) {
        return o->a;
    }
    return 0;
}

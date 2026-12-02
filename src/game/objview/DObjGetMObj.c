typedef struct Obj { void *vt; void *a; void *b; } Obj;

void *DObjGetMObj(Obj *o) {
    if (o != 0) {
        return o->b;
    }
    return 0;
}

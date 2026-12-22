#ifndef GAME_TYPES_SCENEREFOBJECT_H
#define GAME_TYPES_SCENEREFOBJECT_H

/* What the race scenes' teardown deletes (clGameBattle.cpp,
 * clCSScenePlayDemo.cpp): objects deleted through their virtual destructor
 * and the reference-counted HSD objects released through their class
 * table (release, then destroy, when the count runs out). */
struct DeleteObject162 { virtual ~DeleteObject162(); };
struct DeleteCar162 {
    virtual void Key();
    virtual ~DeleteCar162();
};
struct RefObject162;
struct RefVtable162 {
    void *slots[12];
    void (*release)(RefObject162 *);
    void (*destroy)(RefObject162 *);
};
struct RefObject162 {
    RefVtable162 *vt;
    unsigned short refs;
};

static inline int Unref(RefObject162 *p) {
    unsigned char permanent = p->refs == (unsigned short)-1;
    if (permanent) return permanent;
    return p->refs-- == 0;
}
static inline void Release(RefObject162 *p) {
    if (p) {
        if (Unref(p)) {
            if (p) {
                p->vt->release(p);
                p->vt->destroy(p);
            }
        }
    }
}

#endif /* GAME_TYPES_SCENEREFOBJECT_H */

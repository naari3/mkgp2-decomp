#ifndef GAME_TYPES_CLCSPARTSINERFACE_H
#define GAME_TYPES_CLCSPARTSINERFACE_H

/*
 * clCSPartsInerface (sic, the RTTI name): the base of the result-screen
 * parts (trophy, yes/no window, message window, ranking panel, pedal
 * prompts...). 0x18 bytes.
 *
 * Slots: dtor, Start (begin the in-animation), Close (begin the
 * out-animation), Update, Draw (called from the owning scene's Update, it
 * queues the 2D sprites) and Render (called from the scene's Draw).
 *
 * The base slots are empty functions in game/clCSPartsPedal.cpp
 * (Start__17clCSPartsInerfaceFv ...). How a unit sees them decides what it
 * emits, so the units differ:
 *   CLCSPARTS_INLINE_SLOTS  the slots have inline empty bodies: the unit
 *                           emits the vtable and the slots weak
 *                           (clCSPartsPedal.cpp, clCSSceneTest.cpp,
 *                           clCSSceneCardBrowse.cpp).
 *   CLCSPARTS_EXTERN_DTOR   the destructor is out of line, so the unit
 *                           emits neither the vtable nor the dtor
 *                           (clCSSceneAccoladeTA_types.h users).
 *   CLCSPARTS_NO_CTOR       no inline constructor; the unit defines its own
 *                           (clCSPartsChallenge.cpp builds it from its .sdata2 labels).
 */
struct clCSPartsInerface {
    int obj;                 /* sprite layer (SetLayer) */
    unsigned char finished;  /* set by the part when its animation is over */
    float x, y;
    float alpha;

#ifndef CLCSPARTS_NO_CTOR
    clCSPartsInerface() {
        obj = 0;
        finished = 0;
        x = 0.0f;
        y = 0.0f;
        alpha = 1.0f;
    }
#else
    clCSPartsInerface();
#endif
#ifdef CLCSPARTS_EXTERN_DTOR
    virtual ~clCSPartsInerface();
#else
    virtual ~clCSPartsInerface() {}
#endif
#ifdef CLCSPARTS_INLINE_SLOTS
    virtual void Start() {}
    virtual void Close() {}
    virtual void Update() {}
    virtual void Draw() {}
    virtual void Render() {}
#else
    virtual void Start();
    virtual void Close();
    virtual void Update();
    virtual void Draw();
    virtual void Render();
#endif
    void SetPos(float px, float py) { x = px; y = py; }
    /* Layers 0..7 only; others are ignored. */
    void SetLayer(int l) {
        if (l >= 0 && l < 8) {
            obj = l;
        }
    }
};

#endif /* GAME_TYPES_CLCSPARTSINERFACE_H */

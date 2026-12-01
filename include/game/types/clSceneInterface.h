#ifndef GAME_TYPES_CLSCENEINTERFACE_H
#define GAME_TYPES_CLSCENEINTERFACE_H

struct clSceneInterface {
    virtual ~clSceneInterface() {}
#ifdef CLSCENEINTERFACE_WEAK_TABLE
    /* As in the original: no key function, so each unit that constructs a
     * scene emits a weak table and the linker keeps the first one. */
    virtual void Destroy() = 0;
    virtual void Update() = 0;
    virtual void Draw() = 0;
#else
    virtual void Destroy();
    virtual void Update();
    virtual void Draw();
#endif
    unsigned char done;
    unsigned char align[3];
    clSceneInterface() : done(false) {}
};

#endif /* GAME_TYPES_CLSCENEINTERFACE_H */

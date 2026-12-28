#ifndef GAME_TYPES_CLSCENEINTERFACE_H
#define GAME_TYPES_CLSCENEINTERFACE_H

struct clSceneInterface {
    virtual ~clSceneInterface() {}
    /* As in the original: no key function, so each unit that constructs a
     * scene emits a weak table and the linker keeps the first one. */
    virtual void Destroy() = 0;
    virtual void Update() = 0;
    virtual void Draw() = 0;
    unsigned char done;
    unsigned char align[3];
    clSceneInterface() : done(false) {}
    void SetScene();
};

#endif /* GAME_TYPES_CLSCENEINTERFACE_H */

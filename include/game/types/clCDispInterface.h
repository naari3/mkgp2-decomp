#ifndef GAME_TYPES_CLCDISPINTERFACE_H
#define GAME_TYPES_CLCDISPINTERFACE_H

struct PathManager;
struct clCDispInterface {
    virtual ~clCDispInterface() {}
    /* clCoinDisp.cpp is first in link order and keeps the weak table and the
     * out-of-line destructor. */
    virtual void Update() = 0;
    virtual void Draw() = 0;
    virtual void Start(int delay) = 0;
    int hideTimer; /* frames until the panel slides out (Start(delay) sets delay + 1); -1: none */
    clCDispInterface() {
        hideTimer = -1;
    }
    void SetMirrorPath(PathManager *path);
};

#endif /* GAME_TYPES_CLCDISPINTERFACE_H */

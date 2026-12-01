#ifndef GAME_TYPES_CLCDISPINTERFACE_H
#define GAME_TYPES_CLCDISPINTERFACE_H

struct clCDispInterface {
    virtual ~clCDispInterface() {}
#ifdef CLCDISPINTERFACE_WEAK_TABLE
    /* As in the original: three pure slots after the destructor. The unit
     * that is first in link order (clCoinDisp's) keeps the weak table and
     * the out-of-line destructor. */
    virtual void Update() = 0;
    virtual void Draw() = 0;
    virtual void Start(int delay) = 0;
#endif
    int id;
    clCDispInterface() {
        id = -1;
    }
};

#endif /* GAME_TYPES_CLCDISPINTERFACE_H */

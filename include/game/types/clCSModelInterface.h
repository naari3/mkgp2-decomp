#ifndef GAME_TYPES_CLCSMODELINTERFACE_H
#define GAME_TYPES_CLCSMODELINTERFACE_H

/* Both functions are inline, so every unit that uses the class writes its
 * table; the linker keeps KartPreview.cpp's and leaves zeros for the others. */
struct clCSModelInterface {
    virtual ~clCSModelInterface() {}
    virtual void Draw() {}
    clCSModelInterface() {}
};

#endif

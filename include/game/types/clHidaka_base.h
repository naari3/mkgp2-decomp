#ifndef GAME_TYPES_CLHIDAKA_BASE_H
#define GAME_TYPES_CLHIDAKA_BASE_H

class clHidaka_base {
public:
    virtual unsigned char Update() { return 0; }
    virtual void Draw() {}
    virtual ~clHidaka_base() {}
    clHidaka_base() {}
};

#endif

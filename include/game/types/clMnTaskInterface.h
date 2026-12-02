#ifndef GAME_TYPES_CLMNTASKINTERFACE_H
#define GAME_TYPES_CLMNTASKINTERFACE_H

struct clYTaskInterface {
    virtual ~clYTaskInterface();
    virtual void Finish() = 0;
    virtual void Update() = 0;
    virtual void Draw() = 0;
    int id;
    int wait;
    int finishState;
    clYTaskInterface(int n) : id(n), wait(0), finishState(0) {}
};
inline clYTaskInterface::~clYTaskInterface() {}

struct clMnTaskInterface : clYTaskInterface {
    clMnTaskInterface(int id);
    virtual ~clMnTaskInterface();
};

#endif

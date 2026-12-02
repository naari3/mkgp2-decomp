#ifndef GAME_TYPES_CLRACECOUNTNUM_H
#define GAME_TYPES_CLRACECOUNTNUM_H

/* RTTI names and layout from the original task interfaces. The non-inline
 * interface methods keep their tables in the existing interface unit. */
struct clYTaskInterface {
    virtual ~clYTaskInterface() {}
    virtual void Finish();
    virtual void Update();
    virtual void Draw();
    unsigned int id;
    int wait;
    int finishState;
    clYTaskInterface(int id_) : id(id_), wait(0), finishState(0) {}
};

struct clCTaskInterface : clYTaskInterface {
    clCTaskInterface(int id_) : clYTaskInterface(id_) {}
    virtual ~clCTaskInterface() {}
    virtual void Finish();
};

#endif

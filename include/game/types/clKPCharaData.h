#ifndef GAME_TYPES_CLKPCHARADATA_H
#define GAME_TYPES_CLKPCHARADATA_H
#include "game/types/CoursePropData.h"

/* One animated character of clKPChara (src/game/mapeffect/clKPChara.cpp):
 * a list node with its course placement and animation frame. */
class clKPCharaData {
public:
    /* state (clKPCharaData_NokoPata::Update): idle loop until a kart comes
     * within 500, a turn towards it, a watching loop while it stays near,
     * and a turn back once it has gone. */
    enum State {
        STATE_IDLE = 0,
        STATE_NOTICE = 1,
        STATE_WATCH = 2,
        STATE_RETURN = 3
    };
    clKPCharaData *next;
    int state; /* State */
    const CoursePropData *data;
    float frame;
    virtual void Update() {}
    clKPCharaData(const CoursePropData *d) : next(0), state(STATE_IDLE), data(d), frame(0.0f) {}
    ~clKPCharaData() {
        if (next) {
            delete next;
        }
    }
    void Append(clKPCharaData *item);
};
class clKPCharaData_MKoopa : public clKPCharaData {
public:
    virtual void Update();
    clKPCharaData_MKoopa(const CoursePropData *d) : clKPCharaData(d) {}
};
class clKPCharaData_NokoPata : public clKPCharaData {
public:
    virtual void Update();
    clKPCharaData_NokoPata(const CoursePropData *d) : clKPCharaData(d) {}
};
#endif

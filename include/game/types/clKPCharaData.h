#ifndef GAME_TYPES_CLKPCHARADATA_H
#define GAME_TYPES_CLKPCHARADATA_H
#include "game/types/CoursePropData.h"

/* One animated character of clKPChara (src/game/mapeffect/clKPChara.cpp):
 * a list node with its course placement and animation frame. */
class clKPCharaData {
public:
    clKPCharaData *next;
    int reserved;
    const CoursePropData *data;
    float frame;
    virtual void Update() {}
    clKPCharaData(const CoursePropData *d) : next(0), reserved(0), data(d), frame(0.0f) {}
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

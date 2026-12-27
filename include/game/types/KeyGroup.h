#ifndef GAME_TYPES_KEYGROUP_H
#define GAME_TYPES_KEYGROUP_H

/* A group of keys on the name entry keyboard that light up together
 * (0x1C; clFlowCard.cpp, also seen by clCSSceneAccoladeTA.cpp). */
struct KeyGroup {
    struct {
        short x;
        short y;
        int res;
    } img[2];
    struct {
        short x;
        short y;
    } label;
    int labelRes; /* 0x190D..0x1911; DrawKeyGroup computes the label sprite itself (name_entry.hpp) */
    signed char cols[4];
    bool HasCol(int c) {
        for (int i = 0; i < 4; i++) {
            if (cols[i] == c) {
                return true;
            }
        }
        return false;
    }
};

#endif /* GAME_TYPES_KEYGROUP_H */

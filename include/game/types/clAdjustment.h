#ifndef GAME_TYPES_CLADJUSTMENT_H
#define GAME_TYPES_CLADJUSTMENT_H

/* clAdjustment (RTTI): the test menu's lamp tester (game/clAdjustment.cpp).
 * The constructor preloads `count` resources; the destructor resets the
 * sprite handles. */
class clAdjustment {
public:
    clAdjustment(int mode);
    virtual ~clAdjustment();
    void Select(int group);
    void Update();
    void Draw();
    int count;
    int arg;
};

#endif /* GAME_TYPES_CLADJUSTMENT_H */

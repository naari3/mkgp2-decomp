#ifndef GAME_TYPES_CLADJUSTMENT_H
#define GAME_TYPES_CLADJUSTMENT_H

/* clAdjustment (RTTI): the test menu's monitor test patterns
 * (game/clAdjustment.cpp, clAdjustmentDraw.cpp). The constructor preloads
 * `count` resources; the destructor resets the sprite handles. */
class clAdjustment {
public:
    clAdjustment(int mode);
    virtual ~clAdjustment();
    void Select(int pattern);
    void Update();
    void Draw();
    int count;
    int pattern;  /* index into g_adjustPatternRes */
};

#endif /* GAME_TYPES_CLADJUSTMENT_H */

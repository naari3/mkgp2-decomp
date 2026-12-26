#ifndef GAME_KARTMOVE_GROUNDHEIGHT_H
#define GAME_KARTMOVE_GROUNDHEIGHT_H

/* The ground height KartMovement's constructor asks for: a local of one
 * float whose empty destructor is Vec3c's in the exception table. It has to
 * be in a header: with -sym on the compiler puts the inline functions of
 * each header into a section of their own, and the linker then drops this
 * one; in KartMovement.cpp itself it would stay behind the constructor. */
struct GroundHeight {
    float value;
    GroundHeight() {}
    ~GroundHeight() {}
};

#endif /* GAME_KARTMOVE_GROUNDHEIGHT_H */

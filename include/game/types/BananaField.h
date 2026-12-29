#ifndef GAME_TYPES_BANANAFIELD_H
#define GAME_TYPES_BANANAFIELD_H

struct Banana;
struct clNormal3D;

/* The bananas laid on the course of the reverse / WC challenges. The
 * constructor (BananaField.cpp) loads the banana model and drops
 * one banana on the ground at each spawn point of the course's table;
 * BananaField::CheckCollision and BananaField::Render run them. */
typedef struct BananaField BananaField;
struct BananaField {
    /* 0x000 */ struct clNormal3D *model;
    /* 0x004 */ struct Banana *items;
    /* 0x008 */ int count;
    /* 0x00C */ unsigned char hit;  /* a banana was hit this frame */
    BananaField(int course);
    void Render();
    void CheckCollision(float (*kart)[4], struct Vec *delta);
};

#endif /* GAME_TYPES_BANANAFIELD_H */

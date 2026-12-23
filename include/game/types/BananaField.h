#ifndef GAME_TYPES_BANANAFIELD_H
#define GAME_TYPES_BANANAFIELD_H

struct Banana;
struct clNormal3D;
struct Vec3;

/* The bananas laid on the course of the reverse / WC challenges. The
 * constructor (BananaPositionData_Init.cpp) loads the banana model and drops
 * one banana on the ground at each spawn point of the course's table;
 * BananaField::CheckCollision and BananaField::Render run them. */
typedef struct BananaField BananaField;
struct BananaField {
    /* 0x000 */ struct clNormal3D *model;
    /* 0x004 */ struct Banana *items;
    /* 0x008 */ int count;
    /* 0x00C */ unsigned char hit;  /* a banana was hit this frame */
    /* 0x00D */ unsigned char pad_00D[0x3];
#ifdef __cplusplus
    BananaField(int course);
    void Render();
    void CheckCollision(float (*kart)[4], struct Vec3 *delta);
#endif
};

#endif /* GAME_TYPES_BANANAFIELD_H */

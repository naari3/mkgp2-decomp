#ifndef GAME_TYPES_SPRITEPAIROWNER_H
#define GAME_TYPES_SPRITEPAIROWNER_H

/*
 * Two animated sprites (back and front) with a sprite handle each, faded
 * together: the coin / credit prompt of the card, continue and result
 * screens (0x74, 0x4A with handles 0x1874, 0x1875). 0x20 bytes, no
 * virtuals; the code is game/SpritePairOwner*.cpp, and the users call it
 * through the SpritePairOwner_* functions.
 */
struct Sprite;

struct SpritePairOwner {
    Sprite *sprites[2];  /* back, front */
    int handles[2];      /* sprite handles of the two */
    int resources[2];
    float alpha, speed;
    SpritePairOwner(int back, int front, int backHandle, int frontHandle, int layer);
    ~SpritePairOwner();
    void Tick();
    void Draw();
    void Reset();
};

#endif /* GAME_TYPES_SPRITEPAIROWNER_H */

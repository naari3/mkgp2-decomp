#ifndef GAME_TIRESPRITE_H
#define GAME_TIRESPRITE_H

/* Declarations of this unit's functions that other units call (written
 * by tools/owner_header.py from the callers' own declarations). */

struct TireSprite;
void TireSprite_Load();
void TireSprite_Release();
void TireSprite_Queue(TireSprite *s);

typedef struct TireSprite {
    signed char cell; /* the picture in the 2x4 atlas: bit 0 right half, bit 1 row 2, bit 2 row 3 */
    char pad01[0x14 - 1];
    signed char visible;
    float alpha;
    char pad1C[0x34 - 0x1C];
    float vx[4];
    float vy[4];
    float vz[4];
    char pad64[0x6C - 0x64];
    float px;
    float py;
    float pz;
    void DrawVertices(unsigned int color, float u, float v);
} TireSprite;

#endif /* GAME_TIRESPRITE_H */

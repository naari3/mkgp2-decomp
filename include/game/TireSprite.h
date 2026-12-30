#ifndef GAME_TIRESPRITE_H
#define GAME_TIRESPRITE_H

struct TireSprite;
void TireSprite_Load();
void TireSprite_Release();
void TireSprite_Queue(void *arg);

/* The picture in the 2x4 atlas: the left half for a mark that goes on, the
 * right half for its end. */
enum TireSpriteCell {
    TIRECELL_ROAD = 0,
    TIRECELL_END = 1, /* added to the ground's cell */
    TIRECELL_MUD = 2,
    TIRECELL_SAND = 4
};

struct TireSprite {
    signed char cell; /* TireSpriteCell; a tyre mark keeps it in its slot's flags */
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
};

#endif /* GAME_TIRESPRITE_H */

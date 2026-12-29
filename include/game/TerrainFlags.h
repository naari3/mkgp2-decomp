#ifndef GAME_TERRAINFLAGS_H
#define GAME_TERRAINFLAGS_H

/* The surface bits of a course polygon (what a wheel stands on). Named
 * after the strings Terrain_FlagsToDebugString builds ("ROAD_ISIDATAMI_..."),
 * 0x1000 has no string. In cup 2 (CUP_DK) Terrain_ApplyCup2FlagPatch reads a
 * TERRAINF_MUD_SPLASH surface as TERRAINF_WATER_SPLASH. */
enum TerrainFlag {
    TERRAINF_ROAD = 0x1,
    TERRAINF_RUNOFF = 0x2,
    TERRAINF_WOODROAD = 0x4,
    TERRAINF_WATER = 0x8,
    TERRAINF_SAND = 0x10,
    TERRAINF_MUD = 0x20,
    TERRAINF_WATER_SPLASH = 0x40,
    TERRAINF_MUD_SPLASH = 0x80,
    TERRAINF_KANAAMI1 = 0x100,  /* wire mesh */
    TERRAINF_KANAAMI2 = 0x200,
    TERRAINF_GRASS = 0x400,
    TERRAINF_ISIDATAMI = 0x800,  /* cobblestones */
    TERRAINF_SLOWDOWN = 0x100000,
    TERRAINF_SLIP = 0x200000,
    TERRAINF_SLOWDOWN2 = 0x400000,
    TERRAINF_SLIP2 = 0x800000,

    /* the four bits that slow a wheel or make it slip */
    TERRAINF_HANDLING = TERRAINF_SLOWDOWN | TERRAINF_SLIP | TERRAINF_SLOWDOWN2 | TERRAINF_SLIP2
};

/* The terrain type Terrain_FlagsToTypeId picks from the flags
 * (g_terrainTypeTable): what the kart effects key on (KartFxState::terrain,
 * DrawEffect::DispatchTerrainFx: dust, tyre marks, splashes, grass). */
enum TerrainType {
    TERRAIN_NONE = 0,
    TERRAIN_ROAD = 1,          /* road, run-off, wire mesh, cobblestones */
    TERRAIN_SAND = 2,
    TERRAIN_MUD = 3,           /* wood road or mud */
    TERRAIN_WATER_SPLASH = 4,
    TERRAIN_MUD_SPLASH = 5,
    TERRAIN_GRASS = 6
};

#endif /* GAME_TERRAINFLAGS_H */

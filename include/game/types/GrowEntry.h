#ifndef GAME_TYPES_GROWENTRY_H
#define GAME_TYPES_GROWENTRY_H

struct SpecialFaceSource;
struct ZoneVolume;
struct MapEffectFA;
struct HSD_JObj;

/* Merged from 3 per-TU views by tools/struct_merge.py: members are
 * the ones some TU accesses; the size is the largest any view declared. */
/* GrowEntry::state (clKPTrap): a trap waits until a kart enters its
 * trigger, runs its sub effect, then grows out of the floor (its faces join
 * the special face mesh) and stays. */
enum GrowState {
    GROW_WAIT = 0,
    GROW_TRIGGERED = 1,
    GROW_GROWING = 2,
    GROW_UP = 3
};

typedef struct GrowEntry GrowEntry;
struct GrowEntry {
    /* 0x000 */ struct HSD_JObj *jobj;
    /* 0x004 */ struct SpecialFaceSource *faces;
    /* 0x008 */ int faceCount;
    /* 0x00C */ struct ZoneVolume *trigger;
    /* 0x010 */ int state; /* GrowState */
    /* 0x014 */ float t;
    /* 0x018 */ float scale;
    /* 0x01C */ struct MapEffectFA *sub;
};

#endif /* GAME_TYPES_GROWENTRY_H */

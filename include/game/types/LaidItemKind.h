#ifndef GAME_TYPES_LAIDITEMKIND_H
#define GAME_TYPES_LAIDITEMKIND_H

/* A kind of item that stays on the course after it lands and is counted
 * there (g_laidItemKinds in Item.cpp, ItemObject::RegisterLaid). */
struct LaidItemKind {
    int kind;      /* 0x0 */
    int groupSize; /* 0x4: how many count as one (3 tacks, 5 firecrackers); the
                    * code has these numbers written out */
    int params[4]; /* 0x8: not read, meaning not known */
};

extern "C" {
extern const LaidItemKind g_laidItemKinds[24];
}

#endif /* GAME_TYPES_LAIDITEMKIND_H */

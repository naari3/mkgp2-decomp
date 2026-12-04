/*
 * Terrain traction and slip factors for a face's flags, 0x800A5284..0x800A5384.
 * One unit: the two functions share their float literals.
 */
extern int g_cupId;
extern int g_courseVariantIdx;

static inline unsigned int Terrain_PatchHi(unsigned int flags)
{
    unsigned int mask = 0;
    unsigned int add = 0;
    if (flags & 0x800000) {
        mask |= 0x800000;
        add |= 0x100000;
    }
    flags &= mask;
    flags |= add;
    return flags;
}

static inline float Terrain_TractionForFlags(unsigned int flags)
{
    unsigned int f = flags & 0x500000;
    if (f & 0x100000) {
        return 0.56f;
    }
    if (f & 0x400000) {
        return 0.42000002f;
    }
    return 1.0f;
}

float Terrain_GetTractionFactor(unsigned int flags)
{
    unsigned int hi = flags;
    unsigned int f = flags & 0xFF0FFFFF;
    if (g_cupId == 2 && (f & 0x80)) {
        f &= ~0x80;
        f |= 0x40;
        hi = Terrain_PatchHi(flags);
    }
    f |= hi & 0xF00000;
    return Terrain_TractionForFlags(f);
}

static inline float Terrain_SlipForFlags(unsigned int flags, int cup)
{
    unsigned int f = flags & 0xA00000;
    float v = 1.0f;
    if (cup == 2 && g_courseVariantIdx == 1) {
        v = 0.9f;
    }
    if (f & 0x200000) {
        v *= 0.63f;
    }
    if (f & 0x800000) {
        v *= 0.56f;
    }
    return v;
}

/* The cup id is read once into a long (s32) local and shared with the slip
 * helper; the int -> long conversion keeps it in its own register, so no
 * opt_common_subs pragma is needed. */
float Terrain_GetSlipFactor(unsigned int flags)
{
    unsigned int hi = flags;
    unsigned int f = flags & 0xFF0FFFFF;
    long cup = g_cupId;
    if (cup == 2 && (f & 0x80)) {
        f &= ~0x80;
        f |= 0x40;
        hi = Terrain_PatchHi(flags);
    }
    f |= hi & 0xF00000;
    return Terrain_SlipForFlags(f, cup);
}


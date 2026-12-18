/* GetKartParamBlock @ 0x80090FF0, 140 bytes, and its tables at .rodata
 * 0x80317680..0x80317948: the parameter set of a kart, by character, cc class
 * and kart variant, or by an explicit cc variant. */
#include "game/types/KartParamSet.h"

extern const KartParamSet kKartParams_Yoshi_150cc_Enhanced;
extern const KartParamSet kKartParams_Yoshi_150cc_Normal;
extern const KartParamSet kKartParams_Yoshi_150cc_Original;
extern const KartParamSet kKartParams_CcVariant1_100cc;
extern const KartParamSet kKartParams_CcVariant1_150cc;
extern const KartParamSet kKartParams_CcVariant1_50cc;
extern const KartParamSet kKartParams_CcVariant7_100cc;
extern const KartParamSet kKartParams_CcVariant7_150cc;
extern const KartParamSet kKartParams_CcVariant7_50cc;
extern const KartParamSet kKartParams_CcVariant4_100cc;
extern const KartParamSet kKartParams_CcVariant4_150cc;
extern const KartParamSet kKartParams_CcVariant4_50cc;
extern const KartParamSet kKartParams_CcVariant0_100cc;
extern const KartParamSet kKartParams_CcVariant0_150cc;
extern const KartParamSet kKartParams_CcVariant0_50cc;
extern const KartParamSet kKartParams_CcVariant3_100cc;
extern const KartParamSet kKartParams_CcVariant3_150cc;
extern const KartParamSet kKartParams_CcVariant3_50cc;
extern const KartParamSet kKartParams_CcVariant5_100cc;
extern const KartParamSet kKartParams_CcVariant5_150cc;
extern const KartParamSet kKartParams_CcVariant5_50cc;
extern const KartParamSet kKartParams_CcVariant2_100cc;
extern const KartParamSet kKartParams_CcVariant2_150cc;
extern const KartParamSet kKartParams_CcVariant2_50cc;
extern const KartParamSet kKartParams_CcVariant6_100cc;
extern const KartParamSet kKartParams_CcVariant6_150cc;
extern const KartParamSet kKartParams_CcVariant6_50cc;
extern const KartParamSet kKartParams_Donkey_100cc_Normal;
extern const KartParamSet kKartParams_Donkey_100cc_Original;
extern const KartParamSet kKartParams_Donkey_100cc_Enhanced;
extern const KartParamSet kKartParams_Donkey_150cc_Normal;
extern const KartParamSet kKartParams_Donkey_150cc_Original;
extern const KartParamSet kKartParams_Donkey_150cc_Enhanced;
extern const KartParamSet kKartParams_Donkey_50cc_Normal;
extern const KartParamSet kKartParams_Donkey_50cc_Original;
extern const KartParamSet kKartParams_Donkey_50cc_Enhanced;
extern const KartParamSet kKartParams_Kinopio_100cc_Normal;
extern const KartParamSet kKartParams_Kinopio_100cc_Original;
extern const KartParamSet kKartParams_Kinopio_100cc_Enhanced;
extern const KartParamSet kKartParams_Kinopio_150cc_Normal;
extern const KartParamSet kKartParams_Kinopio_150cc_Original;
extern const KartParamSet kKartParams_Kinopio_150cc_Enhanced;
extern const KartParamSet kKartParams_Kinopio_50cc_Normal;
extern const KartParamSet kKartParams_Kinopio_50cc_Original;
extern const KartParamSet kKartParams_Kinopio_50cc_Enhanced;
extern const KartParamSet kKartParams_Koopa_100cc_Normal;
extern const KartParamSet kKartParams_Koopa_100cc_Original;
extern const KartParamSet kKartParams_Koopa_100cc_Enhanced;
extern const KartParamSet kKartParams_Koopa_150cc_Normal;
extern const KartParamSet kKartParams_Koopa_150cc_Original;
extern const KartParamSet kKartParams_Koopa_150cc_Enhanced;
extern const KartParamSet kKartParams_Koopa_50cc_Normal;
extern const KartParamSet kKartParams_Koopa_50cc_Original;
extern const KartParamSet kKartParams_Koopa_50cc_Enhanced;
extern const KartParamSet kKartParams_Luigi_100cc_Normal;
extern const KartParamSet kKartParams_Luigi_100cc_Original;
extern const KartParamSet kKartParams_Luigi_100cc_Enhanced;
extern const KartParamSet kKartParams_Luigi_150cc_Normal;
extern const KartParamSet kKartParams_Luigi_150cc_Original;
extern const KartParamSet kKartParams_Luigi_150cc_Enhanced;
extern const KartParamSet kKartParams_Luigi_50cc_Normal;
extern const KartParamSet kKartParams_Luigi_50cc_Original;
extern const KartParamSet kKartParams_Luigi_50cc_Enhanced;
extern const KartParamSet kKartParams_Mametch_100cc_Normal;
extern const KartParamSet kKartParams_Mametch_100cc_Original;
extern const KartParamSet kKartParams_Mametch_100cc_Enhanced;
extern const KartParamSet kKartParams_Mametch_150cc_Normal;
extern const KartParamSet kKartParams_Mametch_150cc_Original;
extern const KartParamSet kKartParams_Mametch_150cc_Enhanced;
extern const KartParamSet kKartParams_Mametch_50cc_Normal;
extern const KartParamSet kKartParams_Mametch_50cc_Original;
extern const KartParamSet kKartParams_Mametch_50cc_Enhanced;
extern const KartParamSet kKartParams_Mario_100cc_Normal;
extern const KartParamSet kKartParams_Mario_100cc_Original;
extern const KartParamSet kKartParams_Mario_100cc_Enhanced;
extern const KartParamSet kKartParams_Mario_150cc_Normal;
extern const KartParamSet kKartParams_Mario_150cc_Original;
extern const KartParamSet kKartParams_Mario_150cc_Enhanced;
extern const KartParamSet kKartParams_Mario_50cc_Normal;
extern const KartParamSet kKartParams_Mario_50cc_Original;
extern const KartParamSet kKartParams_Mario_50cc_Enhanced;
extern const KartParamSet kKartParams_Monster_100cc_Normal;
extern const KartParamSet kKartParams_Monster_100cc_Original;
extern const KartParamSet kKartParams_Monster_100cc_Enhanced;
extern const KartParamSet kKartParams_Monster_150cc_Normal;
extern const KartParamSet kKartParams_Monster_150cc_Original;
extern const KartParamSet kKartParams_Monster_150cc_Enhanced;
extern const KartParamSet kKartParams_Monster_50cc_Normal;
extern const KartParamSet kKartParams_Monster_50cc_Original;
extern const KartParamSet kKartParams_Monster_50cc_Enhanced;
extern const KartParamSet kKartParams_MsPacman_100cc_Normal;
extern const KartParamSet kKartParams_MsPacman_100cc_Original;
extern const KartParamSet kKartParams_MsPacman_100cc_Enhanced;
extern const KartParamSet kKartParams_MsPacman_150cc_Normal;
extern const KartParamSet kKartParams_MsPacman_150cc_Original;
extern const KartParamSet kKartParams_MsPacman_150cc_Enhanced;
extern const KartParamSet kKartParams_MsPacman_50cc_Normal;
extern const KartParamSet kKartParams_MsPacman_50cc_Original;
extern const KartParamSet kKartParams_MsPacman_50cc_Enhanced;
extern const KartParamSet kKartParams_PacMan_100cc_Normal;
extern const KartParamSet kKartParams_PacMan_100cc_Original;
extern const KartParamSet kKartParams_PacMan_100cc_Enhanced;
extern const KartParamSet kKartParams_PacMan_150cc_Normal;
extern const KartParamSet kKartParams_PacMan_150cc_Original;
extern const KartParamSet kKartParams_PacMan_150cc_Enhanced;
extern const KartParamSet kKartParams_PacMan_50cc_Normal;
extern const KartParamSet kKartParams_PacMan_50cc_Original;
extern const KartParamSet kKartParams_PacMan_50cc_Enhanced;
extern const KartParamSet kKartParams_Peach_100cc_Normal;
extern const KartParamSet kKartParams_Peach_100cc_Original;
extern const KartParamSet kKartParams_Peach_100cc_Enhanced;
extern const KartParamSet kKartParams_Peach_150cc_Normal;
extern const KartParamSet kKartParams_Peach_150cc_Original;
extern const KartParamSet kKartParams_Peach_150cc_Enhanced;
extern const KartParamSet kKartParams_Peach_50cc_Normal;
extern const KartParamSet kKartParams_Peach_50cc_Original;
extern const KartParamSet kKartParams_Peach_50cc_Enhanced;
extern const KartParamSet kKartParams_Waluigi_100cc_Normal;
extern const KartParamSet kKartParams_Waluigi_100cc_Original;
extern const KartParamSet kKartParams_Waluigi_100cc_Enhanced;
extern const KartParamSet kKartParams_Waluigi_150cc_Normal;
extern const KartParamSet kKartParams_Waluigi_150cc_Original;
extern const KartParamSet kKartParams_Waluigi_150cc_Enhanced;
extern const KartParamSet kKartParams_Waluigi_50cc_Normal;
extern const KartParamSet kKartParams_Waluigi_50cc_Original;
extern const KartParamSet kKartParams_Waluigi_50cc_Enhanced;
extern const KartParamSet kKartParams_Wario_100cc_Normal;
extern const KartParamSet kKartParams_Wario_100cc_Original;
extern const KartParamSet kKartParams_Wario_100cc_Enhanced;
extern const KartParamSet kKartParams_Wario_150cc_Normal;
extern const KartParamSet kKartParams_Wario_150cc_Original;
extern const KartParamSet kKartParams_Wario_150cc_Enhanced;
extern const KartParamSet kKartParams_Wario_50cc_Normal;
extern const KartParamSet kKartParams_Wario_50cc_Original;
extern const KartParamSet kKartParams_Wario_50cc_Enhanced;
extern const KartParamSet kKartParams_Yoshi_100cc_Normal;
extern const KartParamSet kKartParams_Yoshi_100cc_Original;
extern const KartParamSet kKartParams_Yoshi_100cc_Enhanced;
extern const KartParamSet kKartParams_Yoshi_50cc_Normal;
extern const KartParamSet kKartParams_Yoshi_50cc_Original;
extern const KartParamSet kKartParams_Yoshi_50cc_Enhanced;

static const KartParamSet *const sKartParams_Char00[3][3] = {
    { &kKartParams_Mario_50cc_Normal, &kKartParams_Mario_50cc_Original, &kKartParams_Mario_50cc_Enhanced },
    { &kKartParams_Mario_100cc_Normal, &kKartParams_Mario_100cc_Original, &kKartParams_Mario_100cc_Enhanced },
    { &kKartParams_Mario_150cc_Normal, &kKartParams_Mario_150cc_Original, &kKartParams_Mario_150cc_Enhanced },
};

static const KartParamSet *const sKartParams_Char01[3][3] = {
    { &kKartParams_Luigi_50cc_Normal, &kKartParams_Luigi_50cc_Original, &kKartParams_Luigi_50cc_Enhanced },
    { &kKartParams_Luigi_100cc_Normal, &kKartParams_Luigi_100cc_Original, &kKartParams_Luigi_100cc_Enhanced },
    { &kKartParams_Luigi_150cc_Normal, &kKartParams_Luigi_150cc_Original, &kKartParams_Luigi_150cc_Enhanced },
};

static const KartParamSet *const sKartParams_Char02[3][3] = {
    { &kKartParams_Wario_50cc_Normal, &kKartParams_Wario_50cc_Original, &kKartParams_Wario_50cc_Enhanced },
    { &kKartParams_Wario_100cc_Normal, &kKartParams_Wario_100cc_Original, &kKartParams_Wario_100cc_Enhanced },
    { &kKartParams_Wario_150cc_Normal, &kKartParams_Wario_150cc_Original, &kKartParams_Wario_150cc_Enhanced },
};

static const KartParamSet *const sKartParams_Char03[3][3] = {
    { &kKartParams_Peach_50cc_Normal, &kKartParams_Peach_50cc_Original, &kKartParams_Peach_50cc_Enhanced },
    { &kKartParams_Peach_100cc_Normal, &kKartParams_Peach_100cc_Original, &kKartParams_Peach_100cc_Enhanced },
    { &kKartParams_Peach_150cc_Normal, &kKartParams_Peach_150cc_Original, &kKartParams_Peach_150cc_Enhanced },
};

static const KartParamSet *const sKartParams_Char04[3][3] = {
    { &kKartParams_Koopa_50cc_Normal, &kKartParams_Koopa_50cc_Original, &kKartParams_Koopa_50cc_Enhanced },
    { &kKartParams_Koopa_100cc_Normal, &kKartParams_Koopa_100cc_Original, &kKartParams_Koopa_100cc_Enhanced },
    { &kKartParams_Koopa_150cc_Normal, &kKartParams_Koopa_150cc_Original, &kKartParams_Koopa_150cc_Enhanced },
};

static const KartParamSet *const sKartParams_Char05[3][3] = {
    { &kKartParams_Kinopio_50cc_Normal, &kKartParams_Kinopio_50cc_Original, &kKartParams_Kinopio_50cc_Enhanced },
    { &kKartParams_Kinopio_100cc_Normal, &kKartParams_Kinopio_100cc_Original, &kKartParams_Kinopio_100cc_Enhanced },
    { &kKartParams_Kinopio_150cc_Normal, &kKartParams_Kinopio_150cc_Original, &kKartParams_Kinopio_150cc_Enhanced },
};

static const KartParamSet *const sKartParams_Char06[3][3] = {
    { &kKartParams_Donkey_50cc_Normal, &kKartParams_Donkey_50cc_Original, &kKartParams_Donkey_50cc_Enhanced },
    { &kKartParams_Donkey_100cc_Normal, &kKartParams_Donkey_100cc_Original, &kKartParams_Donkey_100cc_Enhanced },
    { &kKartParams_Donkey_150cc_Normal, &kKartParams_Donkey_150cc_Original, &kKartParams_Donkey_150cc_Enhanced },
};

static const KartParamSet *const sKartParams_Char07[3][3] = {
    { &kKartParams_Yoshi_50cc_Normal, &kKartParams_Yoshi_50cc_Original, &kKartParams_Yoshi_50cc_Enhanced },
    { &kKartParams_Yoshi_100cc_Normal, &kKartParams_Yoshi_100cc_Original, &kKartParams_Yoshi_100cc_Enhanced },
    { &kKartParams_Yoshi_150cc_Normal, &kKartParams_Yoshi_150cc_Original, &kKartParams_Yoshi_150cc_Enhanced },
};

static const KartParamSet *const sKartParams_Char08[3][3] = {
    { &kKartParams_PacMan_50cc_Normal, &kKartParams_PacMan_50cc_Original, &kKartParams_PacMan_50cc_Enhanced },
    { &kKartParams_PacMan_100cc_Normal, &kKartParams_PacMan_100cc_Original, &kKartParams_PacMan_100cc_Enhanced },
    { &kKartParams_PacMan_150cc_Normal, &kKartParams_PacMan_150cc_Original, &kKartParams_PacMan_150cc_Enhanced },
};

static const KartParamSet *const sKartParams_Char09[3][3] = {
    { &kKartParams_MsPacman_50cc_Normal, &kKartParams_MsPacman_50cc_Original, &kKartParams_MsPacman_50cc_Enhanced },
    { &kKartParams_MsPacman_100cc_Normal, &kKartParams_MsPacman_100cc_Original, &kKartParams_MsPacman_100cc_Enhanced },
    { &kKartParams_MsPacman_150cc_Normal, &kKartParams_MsPacman_150cc_Original, &kKartParams_MsPacman_150cc_Enhanced },
};

static const KartParamSet *const sKartParams_Char10[3][3] = {
    { &kKartParams_Monster_50cc_Normal, &kKartParams_Monster_50cc_Original, &kKartParams_Monster_50cc_Enhanced },
    { &kKartParams_Monster_100cc_Normal, &kKartParams_Monster_100cc_Original, &kKartParams_Monster_100cc_Enhanced },
    { &kKartParams_Monster_150cc_Normal, &kKartParams_Monster_150cc_Original, &kKartParams_Monster_150cc_Enhanced },
};

static const KartParamSet *const sKartParams_Char11[3][3] = {
    { &kKartParams_Waluigi_50cc_Normal, &kKartParams_Waluigi_50cc_Original, &kKartParams_Waluigi_50cc_Enhanced },
    { &kKartParams_Waluigi_100cc_Normal, &kKartParams_Waluigi_100cc_Original, &kKartParams_Waluigi_100cc_Enhanced },
    { &kKartParams_Waluigi_150cc_Normal, &kKartParams_Waluigi_150cc_Original, &kKartParams_Waluigi_150cc_Enhanced },
};

static const KartParamSet *const sKartParams_Char12[3][3] = {
    { &kKartParams_Mametch_50cc_Normal, &kKartParams_Mametch_50cc_Original, &kKartParams_Mametch_50cc_Enhanced },
    { &kKartParams_Mametch_100cc_Normal, &kKartParams_Mametch_100cc_Original, &kKartParams_Mametch_100cc_Enhanced },
    { &kKartParams_Mametch_150cc_Normal, &kKartParams_Mametch_150cc_Original, &kKartParams_Mametch_150cc_Enhanced },
};

/* [character][cc class][kart variant] */
static const KartParamSet *const (*const g_kartParamPtrTable[13])[3] = {
    sKartParams_Char00,
    sKartParams_Char01,
    sKartParams_Char02,
    sKartParams_Char03,
    sKartParams_Char04,
    sKartParams_Char05,
    sKartParams_Char06,
    sKartParams_Char07,
    sKartParams_Char08,
    sKartParams_Char09,
    sKartParams_Char10,
    sKartParams_Char11,
    sKartParams_Char12,
};

/* [cc variant][cc class]; rows 8..15 are not set */
static const KartParamSet *const g_kartParamCcVariantTable[16][3] = {
    { &kKartParams_CcVariant0_50cc, &kKartParams_CcVariant0_100cc, &kKartParams_CcVariant0_150cc },
    { &kKartParams_CcVariant1_50cc, &kKartParams_CcVariant1_100cc, &kKartParams_CcVariant1_150cc },
    { &kKartParams_CcVariant2_50cc, &kKartParams_CcVariant2_100cc, &kKartParams_CcVariant2_150cc },
    { &kKartParams_CcVariant3_50cc, &kKartParams_CcVariant3_100cc, &kKartParams_CcVariant3_150cc },
    { &kKartParams_CcVariant4_50cc, &kKartParams_CcVariant4_100cc, &kKartParams_CcVariant4_150cc },
    { &kKartParams_CcVariant5_50cc, &kKartParams_CcVariant5_100cc, &kKartParams_CcVariant5_150cc },
    { &kKartParams_CcVariant6_50cc, &kKartParams_CcVariant6_100cc, &kKartParams_CcVariant6_150cc },
    { &kKartParams_CcVariant7_50cc, &kKartParams_CcVariant7_100cc, &kKartParams_CcVariant7_150cc },
};

unsigned int GetKartParamBlock(int charId, int ccClass, int kartVariant, int ccVariant) {
    int normalizedVariant;

    switch (kartVariant) {
    default:
    case 0:
        normalizedVariant = 0;
        break;
    case 1:
        normalizedVariant = 0;
        break;
    case 2:
        normalizedVariant = 1;
        break;
    case 3:
        normalizedVariant = 2;
        break;
    }
    if (ccVariant < 0) {
        return (unsigned int)g_kartParamPtrTable[charId][ccClass][normalizedVariant];
    }
    return (unsigned int)g_kartParamCcVariantTable[ccVariant][ccClass];
}

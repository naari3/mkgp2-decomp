/* Time-attack ranking password: 25 characters of 5 bits each, shown on the
 * accolade screen and printed on the card receipt.
 * Names: clCSSceneAccoladeTA prints "password : %s" from TaPassword_GetText
 * and then "chara :%d", "class :%d", "stage :%d", "type  :%d", "dir   :%d",
 * "record:%f" from the getters; the parameter names of TaPassword_Build follow
 * its two callers (chara, kart, cc, cup, long round, reverse, coins), which
 * agree with the fields the getters read back (5 chara, 6 class - 1,
 * 8 stage - 1, 9 type, 10 dir, 11..16 the time digits). */
/* Joined 2026-12-03 from TaPassword_Read.c (the getters, first in .text) and
 * TaPassword_Build.c (one float pool). The data is defined above the getters,
 * so .rodata and .bss keep the order of the definitions. */
#include "game/TextRenderer_Draw.h"
extern "C" {
extern const unsigned char g_taPasswordAlphabet[32] = {
    'z', 't', 'j', '6', 'b', 'k', 'c', '9', 'n', 'h', '5', 'v', '1', 's', 'a', '2', 'u', 'w', 'x', '4', '7', 'e', 'p', 'y', 'm', 'd', '0', '8', 'f', 'g', 'r', '3'
};
extern const unsigned char g_taPasswordFieldBits[32] = {8, 8, 8, 8, 8, 4, 1, 2, 3, 1, 1, 4, 3, 4, 4, 4, 4, 1, 8, 8, 8, 3, 6, 3, 3, 2, 2, 2, 0, 0, 0, 0};
extern const unsigned char g_taPasswordFieldStart[32] = {27, 82, 15, 41, 52, 90, 36, 2, 49, 23, 106, 70, 12, 107, 102, 37, 111, 35, 4, 60, 94, 24, 76, 120, 117, 115, 68, 74, 0, 0, 0, 0};
extern const int g_taPasswordSwaps[6][12][2] = {
        {{2, 5}, {8, 6}, {18, 1}, {16, 7}, {21, 17}, {3, 14}, {-1, -1}, {0, 0}, {0, 0}, {0, 0}, {0, 0}, {0, 0}},
        {{7, 1}, {16, 19}, {3, 15}, {22, 11}, {5, 18}, {2, 14}, {8, 4}, {20, 13}, {-1, -1}, {0, 0}, {0, 0}, {0, 0}},
        {{5, 1}, {11, 20}, {10, 17}, {14, 21}, {7, 16}, {2, 15}, {8, 18}, {19, 13}, {-1, -1}, {0, 0}, {0, 0}, {0, 0}},
        {{7, 17}, {16, 10}, {3, 20}, {8, 22}, {6, 12}, {-1, -1}, {0, 0}, {0, 0}, {0, 0}, {0, 0}, {0, 0}, {0, 0}},
        {{7, 16}, {18, 21}, {3, 20}, {5, 19}, {1, 4}, {9, 14}, {6, 10}, {17, 15}, {-1, -1}, {0, 0}, {0, 0}, {0, 0}},
        {{16, 10}, {12, 1}, {9, 11}, {5, 17}, {4, 18}, {6, 21}, {2, 14}, {20, 13}, {-1, -1}, {0, 0}, {0, 0}, {0, 0}},
};
/* defined further down (line order of the .bss); the code above uses them */
extern unsigned char g_taPasswordBits[];
extern unsigned char g_taPasswordText[];
extern unsigned char g_taPasswordSavedText[];
unsigned char g_taPasswordValid;
unsigned char g_taPasswordSaved;

static inline unsigned char ReadBits(int start, int n) {
    unsigned char result = 0;
    int i;
    for (i = 0; i < n && i + start < 125; i++) {
        result |= ((g_taPasswordBits[(start + i) / 5] >> (4 - (start + i) % 5)) & 1) << (n - (i + 1));
    }
    return result;
}

static inline void ClearBytes(unsigned char *p, int n) {
    int i;
    for (i = 0; i < n; i++) {
        p[i] = 0;
    }
}

float TaPassword_GetRecord(void) {
    if (g_taPasswordValid) {
        float value = 0.0f;
        value += 60.0f * (float)ReadBits(g_taPasswordFieldStart[12], g_taPasswordFieldBits[12]);
        value += 10.0f * (float)ReadBits(g_taPasswordFieldStart[13], g_taPasswordFieldBits[13]);
        value += (float)ReadBits(g_taPasswordFieldStart[14], g_taPasswordFieldBits[14]);
        value += (float)ReadBits(g_taPasswordFieldStart[15], g_taPasswordFieldBits[15]) / 10.0f;
        value += (float)ReadBits(g_taPasswordFieldStart[16], g_taPasswordFieldBits[16]) / 100.0f;
        value += (float)ReadBits(g_taPasswordFieldStart[17], g_taPasswordFieldBits[17]) / 1000.0f;
        return value;
    }
    return 0.0f;
}

int TaPassword_GetDir(void) {
    if (g_taPasswordValid) {
        return ReadBits(g_taPasswordFieldStart[0xa], g_taPasswordFieldBits[0xa]);
    }
    return -1;
}

int TaPassword_GetType(void) {
    if (g_taPasswordValid) {
        return ReadBits(g_taPasswordFieldStart[9], g_taPasswordFieldBits[9]);
    }
    return -1;
}

int TaPassword_GetStage(void) {
    if (g_taPasswordValid) {
        return ReadBits(g_taPasswordFieldStart[8], g_taPasswordFieldBits[8]) + 1;
    }
    return -1;
}

int TaPassword_GetClass(void) {
    if (g_taPasswordValid) {
        return ReadBits(g_taPasswordFieldStart[6], g_taPasswordFieldBits[6]) + 1;
    }
    return -1;
}

int TaPassword_GetChara(void) {
    if (g_taPasswordValid) {
        return ReadBits(g_taPasswordFieldStart[5], g_taPasswordFieldBits[5]);
    }
    return -1;
}

void TaPassword_GetName(short *dest) {
    if (g_taPasswordValid) {
        int i;
        short *out = dest;
        for (i = 0; i < 5 && i < 5; i++) {
            out[i] = CardChar_ToGlyphCode(ReadBits(g_taPasswordFieldStart[i], g_taPasswordFieldBits[i]));
        }
    }
}

void TaPassword_ClearSavedText(void) {
    ClearBytes(g_taPasswordSavedText, 0x1a);
    g_taPasswordSaved = 0;
}

void *TaPassword_GetSavedText(void) {
    void *p = g_taPasswordSavedText;
    if (g_taPasswordSaved) {
        return p;
    }
    return 0;
}

void *TaPassword_GetText(void) {
    if (g_taPasswordValid) {
        return g_taPasswordText;
    }
    return 0;
}

#include "game/os_time.h"
#include "game/CardEncodePrivate.h"
#include "libc/stdint.h"

unsigned char g_taPasswordBits[28];
unsigned char g_taPasswordText[28];
unsigned char g_taPasswordSavedText[28];

static inline unsigned char EncodeNameChar(const unsigned short *name) {
    return (unsigned char)wchar_to_card_char(name);
}

static inline void WriteBits(int start, int n, unsigned char value) {
    int i;
    for (i = 0; i < n && i + start < 125; i++) {
        int group = (start + i) / 5;
        int shift = 4 - (start + i) % 5;
        g_taPasswordBits[group] &= ~(1 << shift);
        g_taPasswordBits[group] |= ((value >> (n - (i + 1))) & 1) << shift;
    }
}

static inline void WriteField(int field, int value) {
    WriteBits(g_taPasswordFieldStart[field], g_taPasswordFieldBits[field], value);
}

static inline unsigned char PackedChecksum(void) {
    unsigned int sum = 0;
    int i;
    for (i = 0; i < 128; i += 4) {
        sum += ReadBits(i, 4);
    }
    while (sum >> 4) {
        sum = (sum & 15) + (sum >> 4);
    }
    return (unsigned char)sum;
}

static inline void EncodeText(unsigned char *dst) {
    unsigned char text[26];
    int i, j;
    for (i = 0; i < 25; i++) {
        for (j = 0; j < 32; j++) {
            if (j == g_taPasswordBits[i]) {
                text[i] = g_taPasswordAlphabet[j];
                break;
            }
        }
    }
    text[25] = 0;
    {
        int k;
        for (k = 0; k < 26; k++) {
            dst[k] = text[k];
        }
    }
}

static inline void ClearPacked(void) {
    unsigned int i;
    for (i = 0; i < 25; i++) g_taPasswordBits[i] = 0;
}

static inline uintptr_t SwapRowOffset(unsigned char schedule) {
    return schedule * sizeof(g_taPasswordSwaps[0]);
}

static inline unsigned char ShufflePacked(unsigned int seed) {
    const int (*swap)[2];
    unsigned char schedule = seed % 6;
    /* fakematch (permuter): the scale and table address use separate registers.
     * natural: swap = g_taPasswordSwaps[schedule];
     * Tried (12-24), all 9 lines off with the scale in the register the
     * target gives the table address: the row as a const local, an
     * enum-typed index, &row[0], *(table + i), i[table], byte-pointer
     * sums in both orders, table[0] + i * 12. With the schedule computed
     * by the caller and passed in (index or row) 79 lines.
     * 12-25 (lane 1): tools/helpers/formclimb.py over 300 forms (schedule
     * as unsigned char / int / `const unsigned int &`, the row through a const
     * table pointer, by-value and const-reference helpers, the swap loop as
     * an inline, index or pointer walks): best 10 lines (the natural form).
     * 12-25 (lane 2, tools/helpers/formclimb.py, 240 forms): schedule as
     * unsigned char / unsigned / int, the row through an inline taking int,
     * unsigned, `const int &` or the table, a const row pointer, the swap loop
     * indexed, tmp as int, the modulo in an inline: none below 10 lines.
     * 12-25 (fable thread): the row pointer or the schedule assigned twice,
     * the row picked by a helper through a reference or pointer, the pointer
     * advanced from the first row, six loops: 10 lines again. Same cause as
     * clCSSceneCourceAdj.cpp's `entry`: natural forms give the result's
     * register to the table address, the target gives it to the scaled
     * index. */
    {
        uintptr_t address = SwapRowOffset(schedule);
        address += (uintptr_t)g_taPasswordSwaps;
        swap = (const int (*)[2])address;
    }
    while ((*swap)[0] != -1) {
        unsigned char tmp = g_taPasswordBits[(*swap)[0]];
        g_taPasswordBits[(*swap)[0]] = g_taPasswordBits[(*swap)[1]];
        g_taPasswordBits[(*swap)[1]] = tmp;
        swap++;
    }
    return schedule;
}

static inline void FillBytes(unsigned char *p, unsigned char v, int n) {
    int i;
    for (i = 0; i < n; i++) {
        p[i] = v;
    }
}

void TaPassword_Build(const unsigned short *name, int chara, int kart,
                 int ccClass, int cup, int longRound, int reverse, unsigned int coins,
                 unsigned char a, unsigned char b, unsigned char c,
                 unsigned char saveBackup, float time) {
    unsigned int seed;
    int i;
    unsigned char rotation;
    unsigned char schedule;
    unsigned char checksum;

    int encodedKart = kart >= 2 ? kart - 1 : kart;
    seed = (unsigned int)(1000.0f * (float)OSTicksToMilliseconds(OSGetTime()));
    ClearPacked();
    for (i = 0; i < 5 && i < 5; i++) WriteField(i, EncodeNameChar(name + i));
    WriteField(5, (unsigned char)chara);
    WriteField(6, (unsigned char)(ccClass - 1));
    WriteField(7, (unsigned char)encodedKart);
    WriteField(8, (unsigned char)(cup - 1));
    WriteField(9, (unsigned char)longRound);
    WriteField(10, (unsigned char)reverse);
    WriteField(11, (unsigned char)((int)(time / 60.0f) % 10));
    WriteField(12, (unsigned char)((int)(time / 10.0f) % 6));
    WriteField(13, (unsigned char)((int)time % 10));
    WriteField(14, (unsigned char)((int)(10.0f * time) % 10));
    WriteField(15, (unsigned char)((int)(100.0f * time) % 10));
    WriteField(16, (unsigned char)((int)(1000.0f * time) % 10));
    WriteField(17, (unsigned char)((coins & 0x10000u) >> 16));
    WriteField(18, (unsigned char)(coins >> 8));
    WriteField(19, (unsigned char)coins);
    WriteField(20, a);
    WriteField(21, b);
    WriteField(22, c);
    WriteField(25, (unsigned char)(seed & 8));
    WriteField(26, (unsigned char)(seed & 0x30));
    WriteField(27, (unsigned char)(seed & 0xC0));
    WriteField(28, (unsigned char)(seed & 0x300));
    WriteField(29, (unsigned char)(seed & 0xC00));

    schedule = ShufflePacked(seed);
    rotation = seed % 5;
    {
        unsigned char *p;
        int i;
        p = g_taPasswordBits;
        for (i = 1; i < 24; i++) {
            unsigned short value = p[i] << rotation;
            p[i] = (value | ((value & 0x3E0) >> 5)) & 31;
        }
    }
    WriteField(23, rotation);
    WriteField(24, schedule);

    checksum = PackedChecksum();
    WriteBits(0, 2, checksum >> 2);
    WriteBits(123, 2, checksum);
    EncodeText(g_taPasswordText);
    g_taPasswordValid = 1;
    if (saveBackup == 1) {
        g_taPasswordSaved = 1;
        EncodeText(g_taPasswordSavedText);
    }
}

void TaPassword_Clear(void) {
    g_taPasswordValid = 0;
    FillBytes(g_taPasswordBits, 0, 25);
    FillBytes(g_taPasswordText, 0, 0x1a);
}
} /* extern "C" */

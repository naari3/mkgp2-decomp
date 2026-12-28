/* 0x8018A8D4..0x8018CD68. Time-attack ranking password: 25 characters of 5
 * bits each, shown on the accolade screen and printed on the card face.
 * Names: clCSSceneAccoladeTA prints "password : %s" from TaPassword_GetText
 * and then "chara :%d", "class :%d", "stage :%d", "type  :%d", "dir   :%d",
 * "record:%f" from the getters; the parameter names of TaPassword_Build follow
 * its two callers (chara, kart, cc, cup, long round, reverse, coins), which
 * agree with the fields the getters read back (5 chara, 6 class - 1,
 * 8 stage - 1, 9 type, 10 dir, 11..16 the time digits). */
/* The getters come first in .text. The data is defined above them, so
 * .rodata and .bss keep the order of the definitions. */
#include "game/TextRenderer_Draw.h"
#include "game/os_time.h"
#include "libc/stdint.h"

/* Bit offsets and the six sentinel-terminated scrambling schedules. */
extern const unsigned char g_taPasswordAlphabet[32];
extern const unsigned char g_taPasswordFieldBits[32];
extern const unsigned char g_taPasswordFieldStart[32]; /* field bit offsets */
extern const int g_taPasswordSwaps[6][12][2];   /* byte swap schedules */
extern unsigned char g_taPasswordBits[28], g_taPasswordText[28], g_taPasswordSavedText[28];
extern unsigned char g_taPasswordValid, g_taPasswordSaved;
extern unsigned short wchar_to_card_char(const unsigned short *);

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

unsigned char g_taPasswordBits[28];
unsigned char g_taPasswordText[28];
unsigned char g_taPasswordSavedText[28];
} /* extern "C" */

static void FillBytes(unsigned char *p, unsigned char v, int n) {
    int i;
    for (i = 0; i < n; i++) {
        p[i] = v;
    }
}

extern "C" void TaPassword_Clear(void) {
    g_taPasswordValid = 0;
    FillBytes(g_taPasswordBits, 0, 25);
    FillBytes(g_taPasswordText, 0, 0x1a);
}

/* n bits from bit start of the 125-bit password, which is kept as 25
 * characters of 5 bits, high bit first. */
static unsigned char ReadBits(int start, int n) {
    unsigned char result = 0;
    int i;
    for (i = 0; i < n && i + start < 125; i++) {
        result |= ((g_taPasswordBits[(start + i) / 5] >> (4 - (start + i) % 5)) & 1) << (n - (i + 1));
    }
    return result;
}

static unsigned char EncodeNameChar(const unsigned short *name) {
    return (unsigned char)wchar_to_card_char(name);
}

/* Writes the low n bits of value at bit start of the password. */
static void WriteBits(int start, int n, unsigned char value) {
    int i;
    for (i = 0; i < n && i + start < 125; i++) {
        int group = (start + i) / 5;
        int shift = 4 - (start + i) % 5;
        g_taPasswordBits[group] &= ~(1 << shift);
        g_taPasswordBits[group] |= ((value >> (n - (i + 1))) & 1) << shift;
    }
}

static void WriteField(int field, int value) {
    WriteBits(g_taPasswordFieldStart[field], g_taPasswordFieldBits[field], value);
}

/* The password's check digit: its 4-bit groups summed and folded to 4 bits.
 * */
static unsigned char PackedChecksum(void) {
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

/* The 25 characters as text (g_taPasswordAlphabet), ended by a 0. */
static void EncodeText(unsigned char *dst) {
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

static void ClearPacked(void) {
    unsigned int i;
    for (i = 0; i < 25; i++) {
        g_taPasswordBits[i] = 0;
    }
}

/* Swaps the pairs of one of the six tables. */
static void ShufflePacked(int schedule) {
    for (int n = 0; g_taPasswordSwaps[schedule][n][0] != -1; n++) {
        unsigned char tmp = g_taPasswordBits[g_taPasswordSwaps[schedule][n][0]];
        g_taPasswordBits[g_taPasswordSwaps[schedule][n][0]] =
            g_taPasswordBits[g_taPasswordSwaps[schedule][n][1]];
        g_taPasswordBits[g_taPasswordSwaps[schedule][n][1]] = tmp;
    }
}

/* Builds the password for a time attack record: packs the first five name
 * characters, the race fields, the time as six digits (minutes to
 * thousandths), the 17-bit coin count and the title into the fields of
 * g_taPasswordBits. Fields 25-29 look meant as filler from the clock, but
 * the masked values lose their set bits in the 0-2 bit fields, so they are
 * always 0. It then
 * shuffles the 5-bit groups by one of six swap lists, rotates groups 1-23
 * by 0-4 bits (both picked from the clock and stored in fields 24 and 23),
 * writes a 4-bit checksum into the first and last two bits, and turns the
 * groups into text (g_taPasswordText; also g_taPasswordSavedText when
 * saveBackup is 1). kart above 1 is stored one lower. */
extern "C" void TaPassword_Build(const unsigned short *name, int chara, int kart, int ccClass, int cup, int longRound,
                      int reverse, unsigned int coins, unsigned char title, unsigned char titleParam,
                      unsigned char titleName, unsigned char saveBackup, float time) {
    unsigned int seed;
    int i;
    unsigned char rotation;
    unsigned char schedule;
    unsigned char checksum;

    int encodedKart = kart >= 2 ? kart - 1 : kart;
    seed = (unsigned int)(1000.0f * (float)OSTicksToMilliseconds(OSGetTime()));
    ClearPacked();
    for (i = 0; i < 5 && i < 5; i++) {
        WriteField(i, EncodeNameChar(name + i));
    }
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
    WriteField(20, title);
    WriteField(21, titleParam);
    WriteField(22, titleName);
    WriteField(25, (unsigned char)(seed & 8));
    WriteField(26, (unsigned char)(seed & 0x30));
    WriteField(27, (unsigned char)(seed & 0xC0));
    WriteField(28, (unsigned char)(seed & 0x300));
    WriteField(29, (unsigned char)(seed & 0xC00));

    schedule = seed % 6;
    ShufflePacked(schedule);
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

extern "C" char *TaPassword_GetText(void) {
    if (g_taPasswordValid) {
        return (char *)g_taPasswordText;
    }
    return 0;
}

extern "C" char *TaPassword_GetSavedText(void) {
    char *p = (char *)g_taPasswordSavedText;
    if (g_taPasswordSaved) {
        return p;
    }
    return 0;
}

extern "C" void TaPassword_ClearSavedText(void) {
    FillBytes(g_taPasswordSavedText, 0, 0x1a);
    g_taPasswordSaved = 0;
}

extern "C" void TaPassword_GetName(unsigned short *dest) {
    if (g_taPasswordValid) {
        int i;
        for (i = 0; i < 5 && i < 5; i++) {
            dest[i] = CardChar_ToGlyphCode(ReadBits(g_taPasswordFieldStart[i], g_taPasswordFieldBits[i]));
        }
    }
}

extern "C" int TaPassword_GetChara(void) {
    if (g_taPasswordValid) {
        return ReadBits(g_taPasswordFieldStart[5], g_taPasswordFieldBits[5]);
    }
    return -1;
}

extern "C" int TaPassword_GetClass(void) {
    if (g_taPasswordValid) {
        return ReadBits(g_taPasswordFieldStart[6], g_taPasswordFieldBits[6]) + 1;
    }
    return -1;
}

extern "C" int TaPassword_GetStage(void) {
    if (g_taPasswordValid) {
        return ReadBits(g_taPasswordFieldStart[8], g_taPasswordFieldBits[8]) + 1;
    }
    return -1;
}

extern "C" int TaPassword_GetType(void) {
    if (g_taPasswordValid) {
        return ReadBits(g_taPasswordFieldStart[9], g_taPasswordFieldBits[9]);
    }
    return -1;
}

extern "C" int TaPassword_GetDir(void) {
    if (g_taPasswordValid) {
        return ReadBits(g_taPasswordFieldStart[0xa], g_taPasswordFieldBits[0xa]);
    }
    return -1;
}

/* The getters read the fields of g_taPasswordBits as TaPassword_Build left
 * them, after the shuffle and the rotation, so most values come back
 * scrambled; -1 (0.0f, nothing for the name) without a password. The
 * record also reads fields 12-17, one later than the time digits (11-16).
 * Only clCSSceneAccoladeTA's debug print calls them. */
extern "C" float TaPassword_GetRecord(void) {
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

extern unsigned char g_taPasswordValid;
extern const unsigned char g_taPasswordFieldBits[];
extern const unsigned char g_taPasswordFieldStart[];
extern unsigned char g_taPasswordBits[];

static inline unsigned char ReadBits(int start, int n) {
    unsigned char result = 0;
    int i;
    for (i = 0; i < n && i + start < 125; i++) {
        result |= ((g_taPasswordBits[(start + i) / 5] >> (4 - (start + i) % 5)) & 1) << (n - (i + 1));
    }
    return result;
}

extern short CardChar_ToGlyphCode(int value);
void TaPassword_GetName(short *dest) {
    if (g_taPasswordValid) {
        int i;
        short *out = dest;
        for (i = 0; i < 5 && i < 5; i++) {
            out[i] = CardChar_ToGlyphCode(ReadBits(g_taPasswordFieldStart[i], g_taPasswordFieldBits[i]));
        }
    }
}

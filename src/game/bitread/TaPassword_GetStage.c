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

int TaPassword_GetStage(void) {
    if (g_taPasswordValid) {
        return ReadBits(g_taPasswordFieldStart[8], g_taPasswordFieldBits[8]) + 1;
    }
    return -1;
}

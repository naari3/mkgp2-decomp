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

/* Readers of the time-attack ranking password; TaPassword_Build.c builds it
 * and owns the data. */
extern const unsigned char g_taPasswordFieldBits[];
extern const unsigned char g_taPasswordFieldStart[];
extern unsigned char g_taPasswordBits[];
extern unsigned char g_taPasswordText[];
extern unsigned char g_taPasswordSavedText[];
extern unsigned char g_taPasswordValid;
extern unsigned char g_taPasswordSaved;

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

#pragma push
#pragma use_lmw_stmw on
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
#pragma pop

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

extern unsigned char g_taPasswordSavedText[0x1a];
extern unsigned char g_taPasswordSaved;

static inline void Clear(unsigned char *p, int n) {
    int i;
    for (i = 0; i < n; i++) {
        p[i] = 0;
    }
}

void TaPassword_ClearSavedText(void) {
    Clear(g_taPasswordSavedText, 0x1a);
    g_taPasswordSaved = 0;
}

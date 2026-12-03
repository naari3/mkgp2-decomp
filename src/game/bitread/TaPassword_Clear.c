extern unsigned char g_taPasswordBits[];
extern unsigned char g_taPasswordText[];
extern unsigned char g_taPasswordValid;
static inline void Fill(unsigned char *p, unsigned char v, int n) {
    int i;
    for (i = 0; i < n; i++) {
        p[i] = v;
    }
}
void TaPassword_Clear(void) {
    g_taPasswordValid = 0;
    Fill(g_taPasswordBits, 0, 25);
    Fill(g_taPasswordText, 0, 0x1a);
}

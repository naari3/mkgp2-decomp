extern unsigned char g_taPasswordValid;
extern char g_taPasswordText[];

void *TaPassword_GetText(void) {
    if (g_taPasswordValid) {
        return g_taPasswordText;
    }
    return 0;
}

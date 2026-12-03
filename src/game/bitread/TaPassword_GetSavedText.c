extern unsigned char g_taPasswordSaved;
extern char g_taPasswordSavedText[];

void *TaPassword_GetSavedText(void) {
    void *p = g_taPasswordSavedText;
    if (g_taPasswordSaved) {
        return p;
    }
    return 0;
}

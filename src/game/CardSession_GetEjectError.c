extern int g_cardSessionRwError;
extern int g_cardSessionEjectError;
extern unsigned char g_cardSessionRwStarted;
extern unsigned char g_cardSessionRwDone;
extern unsigned char g_cardSessionFinished;

int CardSession_GetEjectError(void) {
    return g_cardSessionEjectError;
}

int CardSession_GetRwError(void) {
    return g_cardSessionRwError;
}

unsigned char CardSession_IsFinished(void) {
    return g_cardSessionFinished;
}

unsigned char CardSession_IsRwDone(void) {
    return g_cardSessionRwDone;
}

unsigned char CardSession_IsRwStarted(void) {
    return g_cardSessionRwStarted;
}

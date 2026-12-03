extern unsigned int g_replayRandCursor;

unsigned int ReplayRandCursor_Advance(void* self, unsigned int bound) {
    unsigned int result = g_replayRandCursor % bound;
    ++g_replayRandCursor;
    return result;
}

void ReplayRandCursor_Reset(void* self) {
    g_replayRandCursor = 0;
}

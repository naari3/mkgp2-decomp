#ifndef GAME_HUDPARTMASK_H
#define GAME_HUDPARTMASK_H

/* The race HUD's part-slot bits for HudManager::DrawMasked, defined in
 * HudManager.cpp (.sdata2 0x806DC178): g_hudPartMaskN == 1 << N. Slot 0 is
 * the rival faces, 3 laps, 4 rank, 5 record, 6 speed gauge, 8 coins,
 * 9 card title, 10 course map, 11 final rank, 12 rival mirror, 16 the
 * task list's slot-0x10 scene. The race scenes load them from memory and
 * combine them into one mask per draw pass. */
#ifdef __cplusplus
extern "C" {
#endif
extern const unsigned int g_hudPartMask0;
extern const unsigned int g_hudPartMask1;
extern const unsigned int g_hudPartMask2;
extern const unsigned int g_hudPartMask3;
extern const unsigned int g_hudPartMask4;
extern const unsigned int g_hudPartMask5;
extern const unsigned int g_hudPartMask6;
extern const unsigned int g_hudPartMask7;
extern const unsigned int g_hudPartMask8;
extern const unsigned int g_hudPartMask9;
extern const unsigned int g_hudPartMask10;
extern const unsigned int g_hudPartMask11;
extern const unsigned int g_hudPartMask12;
extern const unsigned int g_hudPartMask13;
extern const unsigned int g_hudPartMask14;
extern const unsigned int g_hudPartMask15;
extern const unsigned int g_hudPartMask16;
#ifdef __cplusplus
}
#endif

#endif /* GAME_HUDPARTMASK_H */

#ifndef GAME_CLMENUINPUT_H
#define GAME_CLMENUINPUT_H

/* Data of this unit that other units use (tools/data_header.py, from the
 * users' own declarations). */
#ifdef __cplusplus
extern "C" {
#endif
extern void *teSingleton_clMenuInput_vtable_803FDF28[];
extern void *clMenuInput_vtable_803FDF40[];
#ifdef __cplusplus
}
#endif

/* The post-race score entry flow, without and with the card save. */
#ifdef __cplusplus
extern "C" {
#endif
void PostRace_StartScoreEntryFlow(void);
void PostRace_StartScoreEntryFlow_WithCardSave(void);
#ifdef __cplusplus
}
#endif

#endif /* GAME_CLMENUINPUT_H */

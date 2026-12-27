#ifndef GAME_VOICE_RACEVOICE_H
#define GAME_VOICE_RACEVOICE_H

/* The race announcer and live voice system (src/game/voice/RaceVoice.cpp):
 * the voice queue, the per-kart call triggers the item code reports to,
 * and the live (network sync) voice stream. Only the functions other
 * files call are declared here.
 *
 * RaceVoice.cpp itself does not include this header: two declarations are
 * the callers' view, which the target shows differs from the definition.
 *   - RaceVoice_OnItemHitKart is defined with (short item, unsigned char
 *     childHit), but every caller passes item as an int (the callers sign-extend
 *     ItemAlias_HitRemapLookup's short result), and C++ callers pass childHit as
 *     a bool (normalised at the call).
 *   - RaceVoice_IsSilent is defined returning unsigned int, but callers
 *     test only the low byte. */

#ifdef __cplusplus
extern "C" {
#endif

struct KartDriver;
struct CarObject;

/* System lifetime and per-race setup. */
int VoiceSystem_Init(void);
int VoiceSystem_Shutdown(void);
int VoiceSystem_BindKartDriver(int kart, int playerType, int character, struct KartDriver *driver);
int VoiceSystem_BindKartCarObject(int kart, struct clCarObject *carObject);
void VoiceSystem_SetCheckpointsForTotalLaps(int totalLaps);
void VoiceSystem_CountCoinStreak(void);
void VoiceSystem_StartGoalFanfare(void);
int Race_PerFrameTickAndAudio(void);

/* Queue and stream. */
int RaceVoice_RestartIntro(int unused);
int VoiceStream_Play(int id);
int VoiceStream_Poll(void);
int PlaySoundDSP(int soundId);
unsigned char RaceVoice_IsSilent(void);
void RaceVoice_LiveTestButton(void);
int RaceVoice_PlaySyncRecvVoice(void);

/* Reports from the item code: kart used, blocked or hit target. */
int RaceVoice_OnItemUse(int kart, int item);
void RaceVoice_OnItemMove(void *pos);
int RaceVoice_OnItemBlocked(struct KartDriver *kart, struct KartDriver *target);
#ifdef __cplusplus
int RaceVoice_OnItemHitKart(struct KartDriver *kart, struct KartDriver *target, int item, bool childHit);
#else
int RaceVoice_OnItemHitKart(struct KartDriver *kart, struct KartDriver *target, int item, unsigned char childHit);
#endif
int RaceVoice_OnItemDeflected(struct KartDriver *kart, struct KartDriver *target);
int RaceVoice_OnItemHeld(struct KartDriver *kart, struct KartDriver *target);

/* Per-kart announcer state. */
int RaceVoice_SetSpeaker(struct KartDriver *kart, int priority, unsigned char shielded);
int RaceVoice_MarkAnnounced(struct KartDriver *kart);
int RaceVoice_SetRivalPair(struct KartDriver *a, struct KartDriver *b);
int RaceVoice_SetHomingTarget(int idx, int target);
int RaceVoice_SilenceEntry(int kart);
int RaceVoice_ResetOvertakeCountdown(int idx);
int RaceVoice_TickOvertakeTimer(int kart);
int RaceVoice_OnItemHitWall(struct KartDriver *kart);

#ifdef __cplusplus
}
#endif

/* Data of this unit that other units use (tools/data_header.py, from the
 * users' own declarations). */
#ifdef __cplusplus
extern "C" {
#endif
struct PathManager;
extern struct PathManager *g_raceRankingPathObject;
#ifdef __cplusplus
}
#endif

#endif /* GAME_VOICE_RACEVOICE_H */

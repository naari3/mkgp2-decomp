#ifndef GAME_VOICE_RACEVOICE_H
#define GAME_VOICE_RACEVOICE_H

/* The race announcer and live voice system (src/game/voice/RaceVoice.cpp):
 * the voice queue, the per-kart call triggers the item code reports to,
 * and the live (network sync) voice stream. Only the functions other
 * files call are declared here.
 *
 * The int results are status words nobody reads: 0 before VoiceSystem_Init
 * (Init itself when the system is already up, Shutdown always), for a kart
 * index outside 0..7 or a null kart, and when an item call is dropped
 * (target in a warp zone); otherwise 1. PlaySoundDSP is 0 when the sound
 * did not start.
 */

extern "C" {


struct KartDriver;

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
bool RaceVoice_IsSilent(void);
void RaceVoice_LiveTestButton(void);
int RaceVoice_PlaySyncRecvVoice(void);

/* Reports from the item code: kart used, blocked or hit target. */
int RaceVoice_OnItemUse(int kart, int item);
void RaceVoice_OnItemMove(void *pos);
int RaceVoice_OnItemBlocked(struct KartDriver *kart, struct KartDriver *target);
int RaceVoice_OnItemHitKart(struct KartDriver *kart, struct KartDriver *target, short item, bool childHit);
int RaceVoice_OnItemDeflected(struct KartDriver *kart, struct KartDriver *target);
int RaceVoice_OnItemHeld(struct KartDriver *kart, struct KartDriver *target);

/* Per-kart announcer state. */
/* Sets the kart a dimension bomb is stuck to, unless a bomb with fewer
 * frames left is already set. */
int RaceVoice_SetSpeaker(struct KartDriver *kart, int bombTimer, unsigned char shielded);
int RaceVoice_MarkAnnounced(struct KartDriver *kart);
int RaceVoice_SetRivalPair(struct KartDriver *a, struct KartDriver *b);
int RaceVoice_SetHomingTarget(int idx, int target);
int RaceVoice_SilenceEntry(int kart);
int RaceVoice_ResetOvertakeCountdown(int idx);
int RaceVoice_TickOvertakeTimer(int kart);
int RaceVoice_OnItemHitWall(struct KartDriver *kart);

}

/* Data of this unit that other units use (tools/data_header.py, from the
 * users' own declarations). */
extern "C" {
struct PathManager;
extern struct PathManager *g_raceRankingPathObject;
}

#endif /* GAME_VOICE_RACEVOICE_H */

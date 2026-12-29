#ifndef GAME_TYPES_CLCSCENECARDBROWSE_H
#define GAME_TYPES_CLCSCENECARDBROWSE_H
#include "game/PlayerDataProgressPrivate.h"
#include "game/types/clSceneInterface.h"
#include "game/types/clMnTimeSprTask.h"
#include "game/types/clMnPedalTasks.h"
#include "game/types/clCSPartsPedal.h"
#include "game/types/clCSKartModel.h"
/* The card browse scene: five pages of what the card in the reader holds
 * (settings, items, grand prix, versus and time attack records); the first
 * page also sets the card's BGM volume and camera. */
struct clCSSceneCardBrowse : clSceneInterface {
    virtual ~clCSSceneCardBrowse();
    virtual void Destroy();
    virtual void Update();
    void ApplyVolume();
    virtual void Draw();
    /* state: fade in, browse a page, slide to the next page, leave (sets
     * the sync target), fade out. */
    enum State {
        STATE_FADE_IN = 0,
        STATE_BROWSE = 1,
        STATE_SLIDE = 2,
        STATE_LEAVE = 8,
        STATE_FADE_OUT = 9
    };
    /* page / nextPage, after the Draw*Data member each draws. */
    enum Page {
        PAGE_BASIC = 0,
        PAGE_ITEM = 1,
        PAGE_GRANDPRIX = 2,
        PAGE_VERSUS = 3,
        PAGE_TIMEATTACK = 4,
        PAGE_COUNT = 5
    };
    unsigned char active; char pad9[3];
    int state; float timer;
    int page;                /* Page */
    int nextPage;
    unsigned char brakeHeld, brakePressed; char pad1e[2]; /* brake pedal past 0.7; pressed only on the first frame (toggles the camera) */
    PlayerData *player;
    clCSKartModel *driver;
    int timeout;             /* frames left (1800 = 30 s) */
    clMnTimeSprTask *timeSpr;   /* the countdown */
    clMnPedalSprTask *pedalSpr; /* the pedal prompt */
    clCSPartsPageChange *badge; clCSPartsPedal *prompt; clCSPartsHandle *item, *extraItem;
    float blink;
    int character;           /* the driver shown (PlayerData::variant) */
    bool camera;    /* PlayerData::camera, toggled on page 0 */
    char pad4d[3];
    float volumeNoticeTimer, volumePulseTimer;    /* page 0: volume warning and volume pulse timers */
    unsigned char volume;    /* PlayerData::volume, 0..4 */
    char pad59[3];
    float blink2;            /* page 1: the selected item's bounce */
    int count;               /* page 1: items unlocked */
    int selItem;             /* page 1: selected item index, -1 for none */
    int lastItem;            /* PlayerData::lastGetItem */
    /* page 2 (grand prix): rule bit 0 adds the ura tag, rule 2 and up shows
     * 150cc in place of the challenge; flags[cup] bits 0-3 the rounds cleared,
     * bit 4 the challenge. Nothing in the scene writes them. */
    int rule;
    unsigned char flags[6]; char pad76[2];
    unsigned short wins, losses;
    signed char digitsA[3], digitsB[3]; /* wins / losses, hundreds tens ones */
    char pad82[2];
    int scroll, scrollTimer; /* page 3 */
    float time[6]; int course[6]; int mode[6]; int reverse[6]; int kind[6]; /* page 4 records
        * (reverse: the REVERSE label); the ctor clears the first four and
        * nothing fills them, so the page shows none */
    clCSSceneCardBrowse();
    void UpdatePage(int mode);
    void DrawTimeAttackData(int layer, float x, float y, float alpha);
    void DrawVersusData(int layer, float x, float y, float alpha);
    void DrawGrandPrixData(int layer, float x, float y, float alpha);
    void DrawItemData(int layer, float x, float y, float alpha);
    void DrawBasicData(int layer, float x, float y, float alpha);
    void DrawPage(int page, int layer, float x, float y, float alpha);
};
#endif

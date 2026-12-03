#ifndef GAME_TYPES_CLCSCENECARDBROWSE_H
#define GAME_TYPES_CLCSCENECARDBROWSE_H
#include "game/PlayerDataProgressPrivate.h"
#include "game/types/clSceneInterface.h"
struct SelectPanel { char prefix[0x1c]; float x,y; void SetPos(float a,float b) { x=a; y=b; } };
#define CLCSPARTS_EXTERN_DTOR
#include "game/types/clCSPartsPedal.h"
/* View of the kart model the browser shows (game/KartPreview.c). */
struct clCSKartModel { char data[0x90]; clCSKartModel(int, unsigned char); };
struct clCSSceneCardBrowse : clSceneInterface {
    virtual ~clCSSceneCardBrowse();
    virtual void Destroy();
    virtual void Update();
    virtual void Draw();
    unsigned char active; char pad9[3];
    int state; float timer;
    int page;                /* 0 basic data, 1 items, 2 grand prix, 3 versus, 4 time attack */
    int nextPage;
    unsigned char stickHeld, toggleEnabled; char pad1e[2];
    PlayerData *player;
    clCSKartModel *driver;
    int timeout;             /* frames left (0x708 = 30 s) */
    void *timeSpr;           /* clMnTimeSprTask: the countdown */
    SelectPanel *pedalSpr;   /* clMnPedalSprTask */
    clCSPartsPageChange *badge; clCSPartsPedal *prompt; clCSPartsHandle *item, *extraItem;
    float blink;
    int character;           /* the driver shown (PlayerData::variant) */
    unsigned char camera;    /* PlayerData::camera, toggled on page 0 */
    char pad4d[3];
    float fade50, fade54;    /* page 0: volume warning and volume pulse timers */
    unsigned char volume;    /* PlayerData::volume, 0..4 */
    char pad59[3];
    float blink2;            /* page 1: the selected item's bounce */
    int count;               /* page 1: items unlocked */
    int selItem;             /* page 1: selected item index, -1 for none */
    int lastItem;            /* PlayerData::lastGetItem */
    int rule;
    unsigned char flags[6]; char pad76[2];
    unsigned short wins, losses;
    signed char digitsA[3], digitsB[3]; /* wins / losses, hundreds tens ones */
    char pad82[2];
    int scroll, scrollTimer; /* page 3 */
    float time[6]; int course[6]; int mode[6]; int isNew[6]; int kind[6]; /* page 4 records */
    void PrintPartsInterfaceName();
    clCSSceneCardBrowse();
};
#endif

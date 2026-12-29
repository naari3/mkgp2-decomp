#ifndef GAME_CLCSSCENECREATORS_H
#define GAME_CLCSSCENECREATORS_H

/* The clCSScene* constructors as the units that switch scenes call them.
 * Each definition returns its own class derived from clSceneInterface, so
 * the units that define them do not include this header. */

struct clSceneInterface;

struct clSceneInterface *clCSSceneAccolade_Create(void);
struct clSceneInterface *clCSSceneAttract_Create(void);
struct clSceneInterface *clCSSceneCardBrowse_Create(void);
struct clSceneInterface *clCSSceneCoinMilage_Create(void);
struct clSceneInterface *clCSSceneCourceAdj_Create(void);
struct clSceneInterface *clCSSceneGetRace_Create(void);
struct clSceneInterface *clCSSceneNextRace_Create(void);
struct clSceneInterface *clCSScenePlayDemo_Create(int demo, int record);
struct clSceneInterface *clCSSceneTest_Create(unsigned int id, unsigned int value);
struct clSceneInterface *clEzNamCam2_Create(int player, int mode);
struct clSceneInterface *clMnCard_Create(void);
struct clSceneInterface *clRsContinueGP_Create(void);
extern "C" {

struct clSceneInterface *clCSSceneEnding_Create(int cup);
struct clSceneInterface *clCSSceneGetTitle_Create(void);

}

#endif /* GAME_CLCSSCENECREATORS_H */

#ifndef GAME_CLJOBRUNNER_H
#define GAME_CLJOBRUNNER_H

/* Functions of clJobRunner.cpp that other units call. */

/* The scenes of main.cpp's g_sceneDefs by row, named after their names in the
 * debug scene list ("miyazaki>cdemo" and "miyazaki>cmain" are the challenge
 * games' demo and the games). */
enum SceneId {
    SCENE_TITLE = 0,
    SCENE_MODE_SELECT = 1,
    SCENE_GAME = 2,
    SCENE_KART2 = 3,
    SCENE_GAME_MAIN = 4,
    SCENE_CAB = 5,
    SCENE_MIYOSHI = 6,
    SCENE_MIYOSHI_MAIN = 7,
    SCENE_YAMANA = 8,
    SCENE_HIDAKA = 9,
    SCENE_YOKOME = 10,
    SCENE_MIYAZAKI = 11,
    SCENE_TEST_MODE = 12,
    SCENE_RESULT = 13,
    SCENE_CHALLENGE_DEMO = 14,
    SCENE_CHALLENGE = 15,
    SCENE_SPRITE_VIEWER = 16,
    SCENE_FLASH_VIEWER = 17,
    SCENE_LIVE_TEST = 18,
    SCENE_ENDING = 19
};

/* What a scene's Update returns when it names no scene to go to. */
enum FlowJump {
    FLOWJUMP_NEXT = -1, /* the next entry with a scene */
    FLOWJUMP_STAY = -2,
    FLOWJUMP_END = -3,  /* end the application */
    FLOWJUMP_MENU = -4  /* the debug sequence menu */
};

struct clJobRunner {
    clJobRunner();
    virtual int Update() = 0;
    virtual void Draw() = 0;
    virtual ~clJobRunner();
};

extern "C" {

int Scene_Update(struct clJobRunner *scene);
void Scene_Draw(struct clJobRunner *scene);

}

#endif /* GAME_CLJOBRUNNER_H */

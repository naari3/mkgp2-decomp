#ifndef GAME_TYPES_MENUFACTORYID_H
#define GAME_TYPES_MENUFACTORYID_H

/* clMnSystem01Single::state / clMnSystem01Battle::state: the step that
 * menuFactory (their Factory) makes a sub scene for. Named are the steps
 * whose sub scene, check or result says what they are; the others keep
 * their numbers. */
enum MenuFactoryId {
    MNFACTORY_END = -1,        /* fade out, then the menu scene is done */
    MNFACTORY_CARD = 1,        /* clMnCard: insert / read the card */
    MNFACTORY_CHARA = 2,       /* the character choice: OnTaskDone keeps it in the player data */
    MNFACTORY_NAME = 3,        /* the name entry of a new card: OnTaskDone copies the name */
    MNFACTORY_CARD_BROWSE = 5, /* clCSSceneCardBrowse (grand prix only) */
    MNFACTORY_NAMCAM = 7,      /* clEzNamCam2: the face photo */
    MNFACTORY_CLASS = 11       /* the class choice (grand prix: whether ura is unlocked) */
};

#endif /* GAME_TYPES_MENUFACTORYID_H */

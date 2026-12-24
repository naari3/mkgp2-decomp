#ifndef GAME_TYPES_JYUGEMUFLAG_H
#define GAME_TYPES_JYUGEMUFLAG_H

struct clNormal3D;
struct clCamera;

/* Lakitu's goal flag over the player's kart (0xC bytes,
 * src/game/JyugemuFlag.cpp; the members keep their Jyugemu_Flag_* names
 * through tools/extab_user_renames.json). It follows the kart, offset by
 * the course scene's offset/yaw. */
struct KartDriver;
struct JyugemuFlag {
    clNormal3D *model;
    clCamera *scene;
    struct KartDriver *driver;

    JyugemuFlag(clCamera *scene); /* Jyugemu_Flag_Ctor */
    ~JyugemuFlag();               /* Jyugemu_Flag_Dtor */
    int Update();
    int Tick();
    int Render();
    int SetKartDriver(struct KartDriver *driver);
};

#endif /* GAME_TYPES_JYUGEMUFLAG_H */

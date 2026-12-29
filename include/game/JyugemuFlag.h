#ifndef GAME_JYUGEMUFLAG_H
#define GAME_JYUGEMUFLAG_H

/* Declarations of this unit's functions that other units call (written
 * by tools/owner_header.py from the callers' own declarations). */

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
    KartDriver *driver;

    JyugemuFlag(clCamera *scene);
    ~JyugemuFlag();
    int Update();
    int Tick();
    int Render();
    int SetKartDriver(KartDriver *driver);
};

#endif /* GAME_JYUGEMUFLAG_H */

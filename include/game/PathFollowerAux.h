#ifndef GAME_PATHFOLLOWERAUX_H
#define GAME_PATHFOLLOWERAUX_H

/* A second empty singleton next to PathData; nothing reads it, its owner
 * (clEnemyThinkBox) only creates and releases it. */
class PathDataAux {
public:
    static void Release(void);
    static PathDataAux *Get(void);
};

#endif /* GAME_PATHFOLLOWERAUX_H */

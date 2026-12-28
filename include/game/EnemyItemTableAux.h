#ifndef GAME_ENEMYITEMTABLEAUX_H
#define GAME_ENEMYITEMTABLEAUX_H

/* A second empty singleton next to EnemyItemTable; nothing reads it, its
 * owner (clEnemyThinkBox) only creates and releases it. */
class EnemyItemTableAux {
public:
    static void Release(void);
    static EnemyItemTableAux *Get(void);
};

#endif /* GAME_ENEMYITEMTABLEAUX_H */

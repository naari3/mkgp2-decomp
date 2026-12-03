#ifndef GAME_TYPES_CARDEJECTTASK_H
#define GAME_TYPES_CARDEJECTTASK_H

/* Declare before including (each user already does): clMnTaskInterface, TextManager */

struct CardEjectTask : clMnTaskInterface {
    TextManager *texts;
    CardEjectTask(int id);
    ~CardEjectTask();
    virtual void _key3();
};

#endif /* GAME_TYPES_CARDEJECTTASK_H */

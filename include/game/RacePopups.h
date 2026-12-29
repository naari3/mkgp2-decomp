#ifndef GAME_RACEPOPUPS_H
#define GAME_RACEPOPUPS_H

struct clCTaskInterface;

struct clCTaskInterface *clStartGo_Create(int layer, int id);
void clStartGo_Load(void);
void clStartGo_Unload(void);
struct clCTaskInterface *clStartNum_Create(int kind, int layer, int id);
void clStartNum_Load(void);
void clStartNum_Unload(void);
extern "C" {


}

#endif /* GAME_RACEPOPUPS_H */

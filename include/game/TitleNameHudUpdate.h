#ifndef GAME_TITLENAMEHUDUPDATE_H
#define GAME_TITLENAMEHUDUPDATE_H

struct clTitleDisp2;

extern "C" {

clTitleDisp2 *clTitleDisp2_Create(int layer);
void clTitleDisp2_Load(void);

}

extern "C" {

void clTitleDisp2_Unload(void);

}

#endif /* GAME_TITLENAMEHUDUPDATE_H */

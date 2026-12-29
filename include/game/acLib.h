#ifndef GAME_ACLIB_H
#define GAME_ACLIB_H

struct AmOptions;

int AcLib_Init(int a, int b, struct AmOptions *opts);
int AcLib_Update(void);
void AcLib_DisableCoinInput(void);
void AcLib_Shutdown(void);
extern "C" {



}

#endif /* GAME_ACLIB_H */

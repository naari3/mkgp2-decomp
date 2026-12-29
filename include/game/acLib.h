#ifndef GAME_ACLIB_H
#define GAME_ACLIB_H

struct AmOptions;

extern "C" {

int AcLib_Init(int a, int b, struct AmOptions *opts);
int AcLib_Update(void);

void AcLib_DisableCoinInput(void);
void AcLib_Shutdown(void);

}

#endif /* GAME_ACLIB_H */

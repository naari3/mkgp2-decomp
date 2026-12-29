#ifndef GAME_TACHOMETER_H
#define GAME_TACHOMETER_H

int Tachometer_Init();
extern "C" {

int Tachometer_Destroy();
int Tachometer_RenderDigits();
int Tachometer_SetCoinCount(int count);
int Tachometer_SetSlideX(float value);
int Tachometer_SetScale(float value);
int Tachometer_UpdateDisplaySpeed(float speed, float maxSpeed);

}

#endif /* GAME_TACHOMETER_H */

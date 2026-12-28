#ifndef GAME_FLOATRANGE_H
#define GAME_FLOATRANGE_H

extern "C" {
float ClampFloat(float v, float lo, float hi);
float WrapFloat(float v, float lo, float hi); /* adds or takes away hi - lo until v is in the range */
}

#endif /* GAME_FLOATRANGE_H */

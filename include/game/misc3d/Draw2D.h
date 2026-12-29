#ifndef GAME_MISC3D_DRAW2D_H
#define GAME_MISC3D_DRAW2D_H

/* game/misc3d/Draw2D.cpp: 2D drawing helpers. `layer` is the sprite layer the
 * draw goes to (ResCtrl::CreateHandleEx stores it as the handle's type). */

/* The flags of Draw2D_Sprite and its variants. */
enum Draw2DFlag {
    DRAW2D_ADD = 1, /* added to the picture behind it */
    DRAW2D_TINT = 2 /* RESCTRL_TEV_TINT */
};

extern "C" {

/* Sprites from the sprite manager, by sprite id. */
void Draw2D_Sprite(int layer, float x, float y, int id, unsigned int flags = 0);
void Draw2D_SpriteAlpha(int layer, float x, float y, float alpha, int id, unsigned int flags = 0);
void Draw2D_SpriteRGBA(int layer, float x, float y, float red, float green, float blue, float alpha, int id, unsigned int flags = 0);
void Draw2D_SpriteRotated(int layer, float x, float y, float rotation, int id, unsigned int flags = 0);
void Draw2D_SpriteScaled(int layer, float x, float y, float sx, float sy, int id, unsigned int flags = 0);
void Draw2D_SpriteScaledAlpha(int layer, float x, float y, float sx, float sy, float alpha, int id, unsigned int flags = 0);
void Draw2D_SpriteScaledRGBA(int layer, float x, float y, float sx, float sy, float red, float green, float blue, float alpha, int id, unsigned int flags);
void Draw2D_SpriteScaledRotAlpha(int layer, float x, float y, float sx, float sy, float rotation, float alpha, int id, unsigned int flags);

/* printf-style text in font 0 or font 1; the W forms take 16-bit text. */
void Draw2D_TextF0(int layer, float x, float y, const char *fmt, ...);
void Draw2D_TextF0Alpha(int layer, float x, float y, float alpha, const char *fmt, ...);
void Draw2D_TextF0RGBA(int layer, float x, float y, float red, float green, float blue, float alpha, const char *fmt, ...);
void Draw2D_TextF0Scaled(int layer, float x, float y, float sx, float sy, const char *fmt, ...);
void Draw2D_TextF0ScaledAlpha(int layer, float x, float y, float sx, float sy, float alpha, const char *fmt, ...);
void Draw2D_TextF0ScaledRGBA(int layer, float x, float y, float sx, float sy, float red, float green, float blue, float alpha, const char *fmt, ...);
void Draw2D_TextF1(int layer, float x, float y, const char *fmt, ...);
void Draw2D_TextF1Alpha(int layer, float x, float y, float alpha, const char *fmt, ...);
void Draw2D_TextF1RGBA(int layer, float x, float y, float red, float green, float blue, float alpha, const char *fmt, ...);
void Draw2D_TextF1Scaled(int layer, float x, float y, float sx, float sy, const char *fmt, ...);
void Draw2D_TextF1ScaledAlpha(int layer, float x, float y, float sx, float sy, float alpha, const char *fmt, ...);
void Draw2D_TextF1ScaledRGBA(int layer, float x, float y, float sx, float sy, float red, float green, float blue, float alpha, const char *fmt, ...);
void Draw2D_WTextF0(int layer, float x, float y, const unsigned short *fmt, ...);
void Draw2D_WTextF0Alpha(int layer, float x, float y, float alpha, const unsigned short *fmt, ...);
void Draw2D_WTextF0RGBA(int layer, float x, float y, float red, float green, float blue, float alpha, const unsigned short *fmt, ...);
void Draw2D_WTextF0Scaled(int layer, float x, float y, float sx, float sy, const unsigned short *fmt, ...);
void Draw2D_WTextF0ScaledAlpha(int layer, float x, float y, float sx, float sy, float alpha, const unsigned short *fmt, ...);
void Draw2D_WTextF0ScaledRGBA(int layer, float x, float y, float sx, float sy, float red, float green, float blue, float alpha, const unsigned short *fmt, ...);
void Draw2D_WTextF1(int layer, float x, float y, const unsigned short *fmt, ...);
void Draw2D_WTextF1Alpha(int layer, float x, float y, float alpha, const unsigned short *fmt, ...);
void Draw2D_WTextF1RGBA(int layer, float x, float y, float red, float green, float blue, float alpha, const unsigned short *fmt, ...);
void Draw2D_WTextF1Scaled(int layer, float x, float y, float sx, float sy, const unsigned short *fmt, ...);
void Draw2D_WTextF1ScaledAlpha(int layer, float x, float y, float sx, float sy, float alpha, const unsigned short *fmt, ...);
void Draw2D_WTextF1ScaledRGBA(int layer, float x, float y, float sx, float sy, float red, float green, float blue, float alpha, const unsigned short *fmt, ...);

/* Race times as clock digits, M'SS"mmm with Shift-JIS quote marks. flags 1
 * prints two minute digits; flags 2 too, but a full-width space for a tens
 * digit of 0; otherwise one minute digit. Time_GetClockDigit gives digit n
 * of t seconds laid out as "MM'SS\"mmm" read from the right: 0-2 the
 * milliseconds, 4-5 the seconds, 7-8 the minutes, and 3 and 6 the separator
 * codes 0xB and 0xA. */
void Draw2D_Time(int layer, unsigned int flags, float x, float y, float time);
void Draw2D_TimeAlpha(int layer, unsigned int flags, float x, float y, float alpha, float time);
void Draw2D_TimeF0(int layer, unsigned int flags, float x, float y, float time);
void Draw2D_TimeF0Alpha(int layer, unsigned int flags, float x, float y, float alpha, float time);
void Draw2D_TimeF0RGBA(int layer, unsigned int flags, float x, float y, float red, float green, float blue, float alpha, float time);
void Draw2D_TimeF0Scaled(int layer, unsigned int flags, float x, float y, float sx, float sy, float time);
void Draw2D_TimeRGBA(int layer, unsigned int flags, float x, float y, float red, float green, float blue, float alpha, float time);
void Draw2D_TimeScaled(int layer, unsigned int flags, float x, float y, float sx, float sy, float time);
int Time_GetClockDigit(unsigned int digit, float t);

/* A full-screen colour fill. */
void DrawScreenFill(int layer, float red, float green, float blue, float alpha);

}

#endif /* GAME_MISC3D_DRAW2D_H */

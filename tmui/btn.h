/* btn.h: button clicking logic with proper abort mechanism
Copyright (C) 2026 TheMaither <themaither@gmail.com> */

#ifndef TMUILIB_BTN_H_INCLUDED
#define TMUILIB_BTN_H_INCLUDED

#ifdef __cplusplus
extern "C"
{
#endif

void Btn_init (void);
void autodep_Btn_init (void);

/* should be called every frame before IsBtnPressed and IsBtnDown */
void BtnReadEvents (void);

/* only registers if button was released after being pressed */
int  IsBtnPressed (void);

/* similar to Raylib IsKeyPressed and IsKeyDown */
int  IsBtnPressedRN (void);
int  IsBtnDown (void);

int IsDirectionPressed (int direction);

enum {
  BTN_DIRECTION_LEFT,
  BTN_DIRECTION_DOWN,
  BTN_DIRECTION_UP,
  BTN_DIRECTION_RIGHT
};

int IsEscapePressed (void);

/* should be called when you move focus out of a thing you clicked */
void BtnAbort (void);

int UsingMouse (void);

#ifdef __cplusplus
}
#endif

#endif /* TMUILIB_BTN_H_INCLUDED */

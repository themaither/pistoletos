/* btn.h: button clicking logic with proper abort mechanism
Copyright (C) 2026 TheMaither <themaither@gmail.com> */

#ifndef BTN_H_INCLUDED
#define BTN_H_INCLUDED

#ifdef __cplusplus
extern "C"
{
#endif

extern int mouse;

void Btn_init (void);
void autodep_Btn_init (void);

/* should be called every frame before IsBtnPressed and IsBtnDown */
void BtnReadEvents (void);

/* Should be called before command processing */
void BtnReadEvents_early (void);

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

#endif /* BTN_H_INCLUDED */

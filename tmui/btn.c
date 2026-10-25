#include <config.h>

#include "btn.h"

#include <raylib.h>
#include <math.h>

static int press = -1;
static int pressed = 0;
static int abadoned = 0;

int mouse = 0;

void
BtnReadEvents (void)
{
  Vector2 delta = GetMouseDelta ();

  if (fabs (delta.x) > 0. && fabs (delta.y) > 0.)
    mouse = 1;

  if (IsMouseButtonDown (MOUSE_BUTTON_LEFT))
    {
      if (!abadoned)
        press = -2;
    }
  if (IsKeyDown (KEY_SPACE))
    {
      if (!abadoned)
        press = KEY_SPACE;
    }
  else if (IsKeyDown (KEY_KP_ADD))
    {
      if (!abadoned)
        press = KEY_KP_ADD;
    }
  else if (IsKeyDown (KEY_ENTER))
    {
      if (!abadoned)
        press = KEY_ENTER;
    }
  else
    abadoned = 0;

  if (pressed)
    pressed = 0;

  if (press != -1)
    {
      if (press == -2 && IsMouseButtonUp (MOUSE_BUTTON_LEFT))
        {
          pressed = 1;
          press = -1;
        }
      else if (IsKeyUp (press) && !pressed && !abadoned)
        {
          pressed = 1;
          press = -1;
        }
    }
}

int
UsingMouse (void)
{
  return mouse;
}

int
IsBtnPressed (void)
{
  return pressed;
}

int
IsBtnPressedRN (void)
{
  return IsKeyPressed (KEY_SPACE)
      || IsKeyPressed (KEY_KP_ADD)
      || IsKeyPressed (KEY_ENTER)
      || IsMouseButtonPressed (MOUSE_BUTTON_LEFT);
}

int
IsBtnDown (void)
{
  return press != -1;
}

void
BtnAbort (void)
{
  press = -1;
  pressed = 0;
  abadoned = 1;
  mouse = 0;
}

int
IsDirectionPressed (int direction)
{
  switch (direction)
    {
    case BTN_DIRECTION_LEFT:
      return IsKeyPressed (KEY_A) || IsKeyPressed (KEY_LEFT);
    case BTN_DIRECTION_DOWN:
      return IsKeyPressed (KEY_S) || IsKeyPressed (KEY_DOWN);
    case BTN_DIRECTION_UP:
      return IsKeyPressed (KEY_W) || IsKeyPressed (KEY_UP);
    case BTN_DIRECTION_RIGHT:
      return IsKeyPressed (KEY_D) || IsKeyPressed (KEY_RIGHT);
    }
}

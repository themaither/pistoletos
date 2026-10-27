#include <config.h>

#include "btn.h"

#include <raylib.h>
#include <math.h>
#include <clibus.h>
#include <dlf.h>
#include <string.h>

static int S_autodep_load_counter = 0;

static int press = -1;
static int pressed = 0;
static int abadoned = 0;

static int M_emulated_press = 0;
static int M_emulated_left = 0;
static int M_emulated_up = 0;
static int M_emulated_down = 0;
static int M_emulated_right = 0;
static int M_emulated_esc = 0;

int mouse = 0;

static void
cli ()
{
  const char *field;
  float number;

  field = dlgets ();
  if (!field)
    {
      dlf_errorf ("Expected more fields. Type 'btn help' for more info.");
      return;
    }
  else if (strcmp (field, "help") == 0)
    {
      puts (".. User input emulation ..");
      puts ("btn press --- Press a button");
      puts ("btn esc --- Press escape");
      puts ("btn left  |");
      puts ("btn up    |");
      puts ("btn down  |");
      puts ("btn right | --- Press direction button");
    }
  else if (strcmp (field, "press") == 0)
    {
      M_emulated_press = 1;
      return;
    }
  else if (strcmp (field, "esc") == 0)
    {
      M_emulated_esc = 1;
      return;
    }
  else if (strcmp (field, "left") == 0)
    {
      M_emulated_left = 1;
      return;
    }
  else if (strcmp (field, "up") == 0)
    {
      M_emulated_up = 1;
      return;
    }
  else if (strcmp (field, "down") == 0)
    {
      M_emulated_down = 1;
      return;
    }
  else if (strcmp (field, "right") == 0)
    {
      M_emulated_right = 1;
      return;
    }
  else
    {
      dlf_errorf ("Unrecognized directive '%s'. Type 'btn help' for more info.",
                  field);
      return;
    }
}

void
Btn_init (void)
{
  clibus_doc ("   User input emulation");
  clibus_usage ("btn [COMMAND]...");
  clibus_push ("btn", cli);
}

void
autodep_Btn_init (void)
{
  autodep_dlf_init ();

  if (S_autodep_load_counter == 0)
    Btn_init ();

  ++S_autodep_load_counter;
}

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
  if (M_emulated_press)
    {
      M_emulated_press = 0;
      return 1;
    }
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
      if (M_emulated_left)
        {
          M_emulated_left = 0;
          return 1;
        }
      return IsKeyPressed (KEY_A) || IsKeyPressed (KEY_LEFT);
    case BTN_DIRECTION_DOWN:
      if (M_emulated_down)
        {
          M_emulated_down = 0;
          return 1;
        }
      return IsKeyPressed (KEY_S) || IsKeyPressed (KEY_DOWN);
    case BTN_DIRECTION_UP:
      if (M_emulated_up)
        {
          M_emulated_up = 0;
          return 1;
        }
      return IsKeyPressed (KEY_W) || IsKeyPressed (KEY_UP);
    case BTN_DIRECTION_RIGHT:
      if (M_emulated_right)
        {
          M_emulated_right = 0;
          return 1;
        }
      return IsKeyPressed (KEY_D) || IsKeyPressed (KEY_RIGHT);
    }
}

int
IsEscapePressed (void)
{
  if (M_emulated_esc)
    {
      M_emulated_esc = 0;
      return 1;
    }
  return IsKeyPressed (KEY_ESCAPE);
}

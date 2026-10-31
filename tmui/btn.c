#include <config.h>

#include "btn.h"

#include <raylib.h>
#include <math.h>
#include <clibus.h>
#include <dlf.h>
#include <string.h>

static int S_autodep_load_counter = 0;

static int S_press = -1;
static int S_pressed = 0;
static int S_abadoned = 0;

static int S_emulated_press = 0;
static int S_emulated_left = 0;
static int S_emulated_up = 0;
static int S_emulated_down = 0;
static int S_emulated_right = 0;
static int S_emulated_esc = 0;

static int S_mouse = 0;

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
      S_emulated_press = 1;
      return;
    }
  else if (strcmp (field, "esc") == 0)
    {
      S_emulated_esc = 1;
      return;
    }
  else if (strcmp (field, "left") == 0)
    {
      S_emulated_left = 1;
      return;
    }
  else if (strcmp (field, "up") == 0)
    {
      S_emulated_up = 1;
      return;
    }
  else if (strcmp (field, "down") == 0)
    {
      S_emulated_down = 1;
      return;
    }
  else if (strcmp (field, "right") == 0)
    {
      S_emulated_right = 1;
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
    S_mouse = 1;

  if (IsMouseButtonDown (MOUSE_BUTTON_LEFT))
    {
      if (!S_abadoned)
        S_press = -2;
    }
  if (IsKeyDown (KEY_SPACE))
    {
      if (!S_abadoned)
        S_press = KEY_SPACE;
    }
  else if (IsKeyDown (KEY_KP_ADD))
    {
      if (!S_abadoned)
        S_press = KEY_KP_ADD;
    }
  else if (IsKeyDown (KEY_ENTER))
    {
      if (!S_abadoned)
        S_press = KEY_ENTER;
    }
  else
    S_abadoned = 0;

  if (S_pressed)
    S_pressed = 0;

  if (S_press != -1)
    {
      if (S_press == -2 && IsMouseButtonUp (MOUSE_BUTTON_LEFT))
        {
          S_pressed = 1;
          S_press = -1;
        }
      else if (IsKeyUp (S_press) && !S_pressed && !S_abadoned)
        {
          S_pressed = 1;
          S_press = -1;
        }
    }
}

int
UsingMouse (void)
{
  return S_mouse;
}

int
IsBtnPressed (void)
{
  if (S_emulated_press)
    {
      S_emulated_press = 0;
      return 1;
    }
  return S_pressed;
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
  return S_press != -1;
}

void
BtnAbort (void)
{
  S_press = -1;
  S_pressed = 0;
  S_abadoned = 1;
  S_mouse = 0;
}

int
IsDirectionPressed (int direction)
{
  switch (direction)
    {
    case BTN_DIRECTION_LEFT:
      if (S_emulated_left)
        {
          S_emulated_left = 0;
          return 1;
        }
      return IsKeyPressed (KEY_A) || IsKeyPressed (KEY_LEFT);
    case BTN_DIRECTION_DOWN:
      if (S_emulated_down)
        {
          S_emulated_down = 0;
          return 1;
        }
      return IsKeyPressed (KEY_S) || IsKeyPressed (KEY_DOWN);
    case BTN_DIRECTION_UP:
      if (S_emulated_up)
        {
          S_emulated_up = 0;
          return 1;
        }
      return IsKeyPressed (KEY_W) || IsKeyPressed (KEY_UP);
    case BTN_DIRECTION_RIGHT:
      if (S_emulated_right)
        {
          S_emulated_right = 0;
          return 1;
        }
      return IsKeyPressed (KEY_D) || IsKeyPressed (KEY_RIGHT);
    }
}

int
IsEscapePressed (void)
{
  if (S_emulated_esc)
    {
      S_emulated_esc = 0;
      return 1;
    }
  return IsKeyPressed (KEY_ESCAPE);
}

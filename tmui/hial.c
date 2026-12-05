#include <config.h>

#include "hial.h"

#include <tmlib.h>
#include <raylib.h>
#include <math.h>
#include <string.h>

static int S_pressed = 0;
static int S_dir_pressed = -1;
static int S_mouse = 0;

static void
cli (void)
{
  if (strcmp (strf (1), "press") == 0)
    {
      hial_press ();
      return;
    }

  if (strcmp (strf (1), "release") == 0)
    {
      hial_release ();
      return;
    }

  if (strcmp (strf (1), "cancel") == 0)
    {
      hial_cancel ();
      return;
    }

  if (strcmp (strf (1), "dir_press") == 0)
    {
      if (strcmp (strf (2), "left") == 0)
        {
          hial_dir_press (HIAL_DIR_LEFT);
          return;
        }

      if (strcmp (strf (2), "right") == 0)
        {
          hial_dir_press (HIAL_DIR_RIGHT);
          return;
        }

      if (strcmp (strf (2), "up") == 0)
        {
          hial_dir_press (HIAL_DIR_UP);
          return;
        }

      if (strcmp (strf (2), "down") == 0)
        {
          hial_dir_press (HIAL_DIR_DOWN);
          return;
        }
    }

  if (strcmp (strf (1), "dir_release") == 0)
    {
      hial_dir_release ();
      return;
    }
}

void
hial_init (void)
{
  clibus_push ("hial", cli);
}

void
hial_frame (void)
{
  Vector2 delta = GetMouseDelta ();

  if (fabs (delta.x) > 0. && fabs (delta.y) > 0.)
    S_mouse = 1;

  if (S_pressed == 1)
    S_pressed = 2;

  if (S_pressed == 3)
    S_pressed = 0;

  if (S_dir_pressed != -1)
    S_dir_pressed = 4;
}

void
hial_press (void)
{
  if (S_pressed == 0 || S_pressed == 4)
    S_pressed = 1;

  loud_sendl ("hial press");
}

void
hial_release (void)
{
  if (S_pressed == 2)
    S_pressed = 3;

  if (S_pressed == 4)
    S_pressed = 0;

  loud_sendl ("hial release");
}

int
hial_pressed  (void)
{
  return S_pressed == 1;
}

int
hial_held (void)
{
  return S_pressed == 2;
}

int
hial_released (void)
{
  return S_pressed == 3;
}

void
hial_cancel (void)
{
  if (S_pressed != 0)
    S_pressed = 4;

  S_mouse = 0;

  loud_sendl ("hial cancel");
}

void
hial_early_frame (void)
{
  static int initiator = 0;
  static int dir_initiator = 0;

  if (IsMouseButtonPressed (MOUSE_BUTTON_LEFT) && S_pressed != 4)
    {
      initiator = 1;
      hial_press ();
    }

  if (IsKeyPressed (KEY_SPACE) && S_pressed != 4)
    {
      initiator = 2;
      hial_press ();
    }

  if (IsKeyPressed (KEY_ENTER) && S_pressed != 4)
    {
      initiator = 3;
      hial_press ();
    }

  if (IsKeyPressed (KEY_KP_ADD) && S_pressed != 4)
    {
      initiator = 4;
      hial_press ();
    }

  if (initiator == 1 && IsMouseButtonReleased (MOUSE_BUTTON_LEFT))
    {
      hial_release ();
      initiator = 0;
    }

  if (initiator == 2 && IsKeyUp (KEY_SPACE))
    {
      hial_release ();
      initiator = 0;
    }

  if (initiator == 3 && IsKeyUp (KEY_ENTER))
    {
      hial_release ();
      initiator = 0;
    }

  if (initiator == 4 && IsKeyUp (KEY_KP_ADD))
    {
      hial_release ();
      initiator = 0;
    }

  if (IsKeyPressed (KEY_W))
    {
      dir_initiator = 1;
      hial_dir_press (HIAL_DIR_UP);
    }

  if (IsKeyPressed (KEY_S))
    {
      dir_initiator = 2;
      hial_dir_press (HIAL_DIR_DOWN);
    }

  if (IsKeyPressed (KEY_A))
    {
      dir_initiator = 3;
      hial_dir_press (HIAL_DIR_LEFT);
    }

  if (IsKeyPressed (KEY_D))
    {
      dir_initiator = 4;
      hial_dir_press (HIAL_DIR_RIGHT);
    }

  if (dir_initiator == 1 && IsKeyUp (KEY_W))
    {
      hial_dir_release ();
      dir_initiator = 0;
    }

  if (dir_initiator == 2 && IsKeyUp (KEY_S))
    {
      hial_dir_release ();
      dir_initiator = 0;
    }

  if (dir_initiator == 3 && IsKeyUp (KEY_A))
    {
      hial_dir_release ();
      dir_initiator = 0;
    }

  if (dir_initiator == 4 && IsKeyUp (KEY_D))
    {
      hial_dir_release ();
      dir_initiator = 0;
    }

  if (IsKeyPressed (KEY_UP))
    {
      dir_initiator = 5;
      hial_dir_press (HIAL_DIR_UP);
    }

  if (IsKeyPressed (KEY_DOWN))
    {
      dir_initiator = 6;
      hial_dir_press (HIAL_DIR_DOWN);
    }

  if (IsKeyPressed (KEY_LEFT))
    {
      dir_initiator = 7;
      hial_dir_press (HIAL_DIR_LEFT);
    }

  if (IsKeyPressed (KEY_RIGHT))
    {
      dir_initiator = 8;
      hial_dir_press (HIAL_DIR_RIGHT);
    }

  if (dir_initiator == 5 && IsKeyUp (KEY_UP))
    {
      hial_dir_release ();
      dir_initiator = 0;
    }

  if (dir_initiator == 6 && IsKeyUp (KEY_DOWN))
    {
      hial_dir_release ();
      dir_initiator = 0;
    }

  if (dir_initiator == 7 && IsKeyUp (KEY_LEFT))
    {
      hial_dir_release ();
      dir_initiator = 0;
    }

  if (dir_initiator == 8 && IsKeyUp (KEY_RIGHT))
    {
      hial_dir_release ();
      dir_initiator = 0;
    }
}

void
hial_dir_press (int dir)
{
  switch (dir)
    {
      case HIAL_DIR_LEFT:
        loud_sendl ("implied hial dir_press left");
        break;
      case HIAL_DIR_DOWN:
        loud_sendl ("implied hial dir_press down");
        break;
      case HIAL_DIR_UP:
        loud_sendl ("implied hial dir_press up");
        break;
      case HIAL_DIR_RIGHT:
        loud_sendl ("implied hial dir_press right");
        break;
    }

  S_dir_pressed = dir;
  hial_cancel ();

  switch (dir)
    {
      case HIAL_DIR_LEFT:
        loud_sendl ("hial dir_press left");
        break;
      case HIAL_DIR_DOWN:
        loud_sendl ("hial dir_press down");
        break;
      case HIAL_DIR_UP:
        loud_sendl ("hial dir_press up");
        break;
      case HIAL_DIR_RIGHT:
        loud_sendl ("hial dir_press right");
        break;
    }
}

void
hial_dir_release (void)
{
  S_dir_pressed = -1;
  loud_sendl ("hial dir_release");
}

int
hial_dir_pressed (int dir)
{
  return S_dir_pressed == dir;
}

int
hial_mouse (void)
{
  return S_mouse;
}

int
hial_mouse_x (void)
{
  return GetMouseX ();
}

int
hial_mouse_y (void)
{
  return GetMouseY ();
}

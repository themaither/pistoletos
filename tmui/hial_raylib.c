#include <config.h>

#include "hial.h"

#include <tmlib.h>
#include <raylib.h>
#include <math.h>

extern int hial_mousecond;

void
hial_early_frame (void)
{
  static int initiator = 0;
  static int dir_initiator = 0;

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

  if (dir_initiator == 1 && IsKeyReleased (KEY_W))
    {
      hial_dir_release ();
      dir_initiator = 0;
    }

  if (dir_initiator == 2 && IsKeyReleased (KEY_S))
    {
      hial_dir_release ();
      dir_initiator = 0;
    }

  if (dir_initiator == 3 && IsKeyReleased (KEY_A))
    {
      hial_dir_release ();
      dir_initiator = 0;
    }

  if (dir_initiator == 4 && IsKeyReleased (KEY_D))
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

  if (dir_initiator == 5 && IsKeyReleased (KEY_UP))
    {
      hial_dir_release ();
      dir_initiator = 0;
    }

  if (dir_initiator == 6 && IsKeyReleased (KEY_DOWN))
    {
      hial_dir_release ();
      dir_initiator = 0;
    }

  if (dir_initiator == 7 && IsKeyReleased (KEY_LEFT))
    {
      hial_dir_release ();
      dir_initiator = 0;
    }

  if (dir_initiator == 8 && IsKeyReleased (KEY_RIGHT))
    {
      hial_dir_release ();
      dir_initiator = 0;
    }

  if (IsMouseButtonPressed (MOUSE_BUTTON_LEFT) && hial_pressed () != 4)
    {
      initiator = 1;
      hial_press ();
    }

  if (IsKeyPressed (KEY_SPACE) && hial_pressed () != 4)
    {
      initiator = 2;
      hial_press ();
    }

  if (IsKeyPressed (KEY_ENTER) && hial_pressed () != 4)
    {
      initiator = 3;
      hial_press ();
    }

  if (IsKeyPressed (KEY_KP_ADD) && hial_pressed () != 4)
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

  Vector2 delta = GetMouseDelta ();

  if (fabs (delta.x) > 0. && fabs (delta.y) > 0.)
    hial_mousecond = 1;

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

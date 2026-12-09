#include <config.h>

#include "hial.h"

#include <tmlib.h>
#include <math.h>

int hial_mousecond = 0;
extern void hial_early_frame (void);

static int S_pressed = 0;
static int S_dir_pressed = -1;

void
hial_frame (void)
{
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

  hial_mousecond = 0;

  loud_sendl ("hial cancel");
}

void
hial_dir_press (int dir)
{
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
  return hial_mousecond;
}

/* TODO: mouse independent of impl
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
*/

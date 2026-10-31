#include <config.h>

#include "geometry.h"

struct
{
  float M_x;
  float M_y;
  float M_width;
  float M_height;
  int M_transposed;
} S_space;

float M_x;
float M_y;
float M_width;
float M_height;

void
set_x (float v)
{
  M_x = v;
}

void
set_y (float v)
{
  M_y = v;
}

void
set_width (float v)
{
  M_width = v;
}

void
set_height (float v)
{
  M_height = v;
}



static float
moved_x (void)
{
  return (M_x - S_space.M_x);
}

static float
moved_y (void)
{
  return (M_y - S_space.M_y);
}

static float
moved_width (void)
{
  return M_width;
}

static float
moved_height (void)
{
  return M_height;
}

static void
moved_move_x (float v)
{
  S_space.M_x += v;
}

static void
moved_move_y (float v)
{
  S_space.M_y += v;
}



float
x (void)
{
  if (!S_space.M_transposed)
    return moved_x () / S_space.M_width;
  else
    return moved_y () / S_space.M_height;
}

float
y (void)
{
  if (!S_space.M_transposed)
    return moved_y () / S_space.M_height;
  else
    return moved_x () / S_space.M_width;
}

float
width (void)
{
  if (!S_space.M_transposed)
    return M_width / S_space.M_width;
  else
    return M_height / S_space.M_height;
}

float
height (void)
{
  if (!S_space.M_transposed)
    return M_height / S_space.M_height;
  else
    return M_width / S_space.M_width;
}

void
space_reset (void)
{
  S_space.M_x = 0.f;
  S_space.M_y = 0.f;
  S_space.M_width = 1.f;
  S_space.M_height = 1.f;
  S_space.M_transposed = 0;
}

void
space_move_x (float v)
{
  if (!S_space.M_transposed)
    moved_move_x (v * S_space.M_width);
  else
    moved_move_y (v * S_space.M_height);
}

void
space_move_y (float v)
{
  if (!S_space.M_transposed)
    moved_move_y (v * S_space.M_height);
  else
    moved_move_x (v * S_space.M_width);
}

void
space_move (float x, float y)
{
  space_move_x (x);
  space_move_y (y);
}

void
space_scale_x (float v)
{
  if (!S_space.M_transposed)
    S_space.M_width *= v;
  else
    S_space.M_height *= v;
}

void
space_scale_y (float v)
{
  if (!S_space.M_transposed)
    S_space.M_height *= v;
  else
    S_space.M_width *= v;
}

void
space_scale (float v)
{
  space_scale_x (v);
  space_scale_y (v);
}

void
space_transpose (void)
{
  S_space.M_transposed = !S_space.M_transposed;
}

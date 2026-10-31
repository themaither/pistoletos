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

float
x (void)
{
  if (!S_space.M_transposed)
    return (M_x - S_space.M_x) / S_space.M_width;
  else
    return (M_y - S_space.M_y) / S_space.M_height;
}

float
y (void)
{
  if (!S_space.M_transposed)
    return (M_y - S_space.M_y) / S_space.M_height;
  else
    return (M_x - S_space.M_x) / S_space.M_width;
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
space_move (float x, float y)
{
  S_space.M_x += x;
  S_space.M_y += y;
}

void
space_move_x (float x)
{
  if (!S_space.M_transposed)
    S_space.M_x += x * S_space.M_width;
  else
    S_space.M_y += x * S_space.M_height;
}

void
space_move_y (float y)
{
  if (!S_space.M_transposed)
    S_space.M_y += y * S_space.M_height;
  else
    S_space.M_x += y * S_space.M_width;
}

void
space_scale (float v)
{
  S_space.M_width *= v;
  S_space.M_height *= v;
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
space_transpose (void)
{
  S_space.M_transposed = !S_space.M_transposed;
}

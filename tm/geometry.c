#include <config.h>

#include "geometry.h"

struct
{
  float M_x;
  float M_y;
  float M_width;
  float M_height;
} S_space;

float
x (float v)
{
  return (v - S_space.M_x) / S_space.M_width;
}

float
y (float v)
{
  return (v - S_space.M_y) / S_space.M_height;
}

float
width (float v)
{
  return v / S_space.M_width;
}

float
height (float v)
{
  return v / S_space.M_height;
}

void
space_reset (void)
{
  S_space.M_x = 0.f;
  S_space.M_y = 0.f;
  S_space.M_width = 1.f;
  S_space.M_height = 1.f;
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
  S_space.M_x += x * S_space.M_width;
}

void
space_move_y (float y)
{
  S_space.M_y += y * S_space.M_height;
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
  S_space.M_width *= v;
}

void
space_scale_y (float v)
{
  S_space.M_height *= v;
}

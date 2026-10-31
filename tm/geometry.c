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
space_reset (void)
{
  S_space.M_x = 0.f;
  S_space.M_y = 0.f;
  S_space.M_width = 1.f;
  S_space.M_height = 1.f;
  S_space.M_transposed = 0;
}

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

#include "bits/geometry/moved_layer.h"
#include "bits/geometry/scaled_layer.h"
#include "bits/geometry/transposed_layer.h"

float
x (void)
{
  return transposed_x ();
}

float
y (void)
{
  return transposed_y ();
}

float
width (void)
{
  return transposed_width ();
}

float
height (void)
{
  return transposed_height ();
}

void
space_move_x (float v)
{
  transposed_move_x (v);
}

void
space_move_y (float v)
{
  transposed_move_y (v);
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
  transposed_scale_x (v);
}

void
space_scale_y (float v)
{
  transposed_scale_y (v);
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
  transposed_transpose ();
}

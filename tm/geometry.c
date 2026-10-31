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



static float
scaled_x (void)
{
  return moved_x () / S_space.M_width;
}

static float
scaled_y (void)
{
  return moved_y () / S_space.M_height;
}

static float
scaled_width (void)
{
  return M_width / S_space.M_width;
}

static float
scaled_height (void)
{
  return M_height / S_space.M_height;
}

static void
scaled_move_x (float v)
{
  moved_move_x (v * S_space.M_width);
}

static void
scaled_move_y (float v)
{
  moved_move_y (v * S_space.M_height);
}

static void
scaled_scale_x (float v)
{
  S_space.M_width *= v;
}

static void
scaled_scale_y (float v)
{
  S_space.M_height *= v;
}



static float
transposed_x (void)
{
  if (!S_space.M_transposed)
    return scaled_x ();
  else
    return scaled_y ();
}

static float
transposed_y (void)
{
  if (!S_space.M_transposed)
    return scaled_y ();
  else
    return scaled_x ();
}

static float
transposed_width (void)
{
  if (!S_space.M_transposed)
    return scaled_width ();
  else
    return scaled_height ();
}

static float
transposed_height (void)
{
  if (!S_space.M_transposed)
    return scaled_height ();
  else
    return scaled_width ();
}

static void
transposed_move_x (float v)
{
  if (!S_space.M_transposed)
    scaled_move_x (v);
  else
    scaled_move_y (v);
}

static void
transposed_move_y (float v)
{
  if (!S_space.M_transposed)
    scaled_move_y (v);
  else
    scaled_move_x (v);
}

static void
transposed_scale_x (float v)
{
  if (!S_space.M_transposed)
    scaled_scale_x (v);
  else
    scaled_scale_y (v);
}

static void
transposed_scale_y (float v)
{
  if (!S_space.M_transposed)
    scaled_scale_y (v);
  else
    scaled_scale_x (v);
}

static void
transposed_transpose (void)
{
  S_space.M_transposed = !S_space.M_transposed;
}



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

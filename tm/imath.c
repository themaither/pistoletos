#include <config.h>

int
min (int lhs, int rhs)
{
  return lhs < rhs ? lhs : rhs;
}

int
max (int lhs, int rhs)
{
  return lhs > rhs ? lhs : rhs;
}

int
clamp (int x, int low, int high)
{
  return min (max (x, low), high);
}

/* x --- Position of dynamic point;
   dx --- Difference between current position and position in next frame of
      dynamic point;
   xbar --- Position of static point.

   Returns modified 'dx', which ensures that 'x' does not move
   through 'xbar'. */
float
collision (float x, float dx, float xbar, int side)
{
  if (x == xbar && dx > 0 && side > 0)
    return dx;

  if (x == xbar && dx < 0 && side < 0)
    return dx;

  if (x <= xbar && xbar < (x + dx))
    {
      return xbar - x;
    }

  if (x >= xbar && xbar > (x + dx))
    {
      return xbar - x;
    }

  return dx;
}

/* Collision of point (x, y) with line (xbar, y_lo), (xbar, y_hi) */
float
collision_surface (float x, float dx, float xbar, int side,
                   float y, float y_hi, float y_lo)
{
  if (y > y_hi)
    return dx;

  if (y < y_lo)
    return dx;

  return collision (x, dx, xbar, side);
}

float
collision_2rects (float dyn_x, float dyn_y, float dyn_width, float dyn_height,
                  float sta_x, float sta_y, float sta_width, float sta_height,
                  float dx)
{
  dx = collision_surface (dyn_x + dyn_width / 2,
                          dx,
                          sta_x - sta_width / 2,
                          -1,
                          dyn_y + dyn_height / 2,
                          sta_y + sta_height / 2,
                          sta_y - sta_height / 2);

  dx = collision_surface (dyn_x + dyn_width / 2,
                          dx,
                          sta_x - sta_width / 2,
                          -1,
                          dyn_y - dyn_height / 2,
                          sta_y + sta_height / 2,
                          sta_y - sta_height / 2);

  dx = collision_surface (dyn_x - dyn_width / 2,
                          dx,
                          sta_x + sta_width / 2,
                          1,
                          dyn_y + dyn_height / 2,
                          sta_y + sta_height / 2,
                          sta_y - sta_height / 2);

  dx = collision_surface (dyn_x - dyn_width / 2,
                          dx,
                          sta_x + sta_width / 2,
                          1,
                          dyn_y - dyn_height / 2,
                          sta_y + sta_height / 2,
                          sta_y - sta_height / 2);

  return dx;
}

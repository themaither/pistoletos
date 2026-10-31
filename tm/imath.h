/* imath.h: max min and clamp over integers
Copyright (C) 2026 TheMaither <themaither@gmail.com> */

#ifndef TMLIB_IMATH_H_INCLUDED
#define TMLIB_IMATH_H_INCLUDED

#ifdef __cplusplus
extern "C"
{
#endif

int min   (int, int);
int max   (int, int);
int clamp (int, int lbound, int ubound);

/* x --- Position of dynamic point;
   dx --- Difference between current position and position in next frame of
      dynamic point;
   xbar --- Position of static point.

   Returns modified 'dx', which ensures that 'x' does not move
   through 'xbar'. */
float collision (float x, float dx, float xbar, int side);

/* Collision of point (x, y) with line (xbar, y_lo), (xbar, y_hi) */
float collision_surface (float x, float dx, float xbar, int side,
                         float y, float y_hi, float y_lo);


float collision_2rects (float dyn_x, float dyn_y, float dyn_width,
                        float dyn_height, float sta_x, float sta_y,
                        float sta_width, float sta_height, float dx);

#ifdef __cplusplus
}
#endif

#endif /* TMLIB_IMATH_H_INCLUDED */

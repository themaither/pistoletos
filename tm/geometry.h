/* geometry.h: Geometry?
Copyright (C) 2026 TheMaither <themaither@gmail.com> */

#ifndef TMLIB_GEOMETRY_H_INCLUDED
#define TMLIB_GEOMETRY_H_INCLUDED

#ifdef __cplusplus
extern "C"
{
#endif

float x (float);
float y (float);
float width  (float);
float height (float);

void space_reset (void);

void space_move   (float x, float y);
void space_move_x (float);
void space_move_y (float);

void space_scale (float);
void space_scale_x (float);
void space_scale_y (float);

#ifdef __cplusplus
}
#endif

#endif /* TMLIB_GEOMETRY_H_INCLUDED */

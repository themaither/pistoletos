/* level.hh:
Copyright (C) 2026 TheMaither <themaither@gmail.com> */

#ifndef LEVEL_HH_INCLUDED
#define LEVEL_HH_INCLUDED

#include <vector>
#include <raylib.h>

struct position
{
  float M_x = 320;
  float M_y = 200;
};

struct player
{
  float M_x = 320;
  float M_y = 200;
  float M_dx = 0;
  float M_dy = 0;

  float M_sx = 0;
  float M_sy = 0;

   /* TODO: what are those for */
  float M_width = 20;
  float M_height = 20;

  float M_speed = 130;
};

struct wall
{
  float M_x;
  float M_y;
  float M_width = 0;
  float M_height = 0;
  /* Does drag apply. */
  int M_slippery = 0;

  /* Removed if bullet hits it. */
  int M_breakable = 0;

  /* Wall does not exist. */
  int M_derelict = 0;

  /* What texture wall has. */
  int M_texture = 0;

  /* Disable bullet jumping. */
  int M_nobj = 0;

  /* Bullet flies through wall like nothing there. */
  int M_skipsbullet = 0;

  /* For moving walls. */
  float M_target_x = 0;
  float M_target_y = 0;
  float M_speed = 0;

  /* Zero means no id. */
  int M_id = 0;
  int M_button = 0;
  int M_target_id = 1;
};

struct bullet
{
  float M_x;
  float M_y;
  float M_sx = 0;
};

struct trigger
{
  float M_x;
  float M_y;
  float M_width = 0;
  float M_height = 0;
  int M_type;
};

enum
{
  TYPE_WALL,
  TYPE_WALL_BREAKABLE,
  TYPE_WALL_ICE,
  TYPE_WALL_GRID,
  TYPE_WALL_DOOR,
  TYPE_BUTTON,
  TYPE_PLAYER,
  TYPE_TRIGGER_NEXT,
  TYPE_TRIGGER_DEAD,
  TYPE_BONUS,
  TYPE_CAMERA_ENABLE,
  TYPE_CAMERA_TOP_BOUND,
  TYPE_CAMERA_LEFT_BOUND,
  TYPE_CAMERA_RIGHT_BOUND,
  TYPE_CAMERA_BOTTOM_BOUND,
  TYPE_DISABLE_BJ,
};

struct bonus
{
  int M_x;
  int M_y;
};

typedef struct
{
  player M_player;
  std::vector<wall> M_walls;
  std::vector<trigger> M_triggers;
  bonus M_bonus;
  int M_has_bonus;
  int M_enable_camera;
  int M_camera_bounds;
  int M_camera_top_bound;
  int M_camera_bottom_bound;
  int M_camera_left_bound;
  int M_camera_right_bound;
  int M_nobj;
} level_t;

extern level_t level;

#endif /* LEVEL_HH_INCLUDED */

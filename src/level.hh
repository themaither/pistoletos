/* level.hh:
Copyright (C) 2026 TheMaither <themaither@gmail.com> */

#ifndef LEVEL_HH_INCLUDED
#define LEVEL_HH_INCLUDED

#include <raylib.h>

struct player
{
  float M_x = 100;
  float M_y = 0;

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
  float M_x = 0;
  float M_y = 0;
  float M_width = 0;
  float M_height = 0;
  Color M_color = BLACK;
  int M_slippery = 0;
  int M_breakable = 0;
};

struct bullet
{
  float M_x = 0;
  float M_y = 0;
  float M_sx = 0;
};

enum
{
  TYPE_WALL,
  TYPE_WALL_BREAKABLE,
  TYPE_WALL_ICE,
  TYPE_PLAYER,
  TYPE_TRIGGER_NEXT,
  TYPE_TRIGGER_DEAD,
  TYPE_BONUS
};

struct trigger
{
  float M_x = 0;
  float M_y = 0;
  float M_width = 0;
  float M_height = 0;
  int M_type;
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
} level_t;

extern level_t level;

#endif /* LEVEL_HH_INCLUDED */

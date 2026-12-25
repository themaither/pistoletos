#include <config.h>

#include "level.hh"

#include <raylib.h>
#include <string.h>
#include <tmlib.h>
#include <vector>
#include <string>
#include <session.h>
#include <assert.h>

level_t level;
int level_nodefering = 0;

enum
{
  LEFT = 1,
  RIGHT = 2,
  TOP = 4,
  BOTTOM = 8
};

static float x;
static float y;
static float width;
static float height;
static int type;
static int id;

struct command
{
  // void *M_determ; <-- overloaded functions didn't allowed me. Why C++.
  std::string M_determ; // TODO: enum
  float M_number;
  int M_integer;
  std::string M_string;
};
std::vector<command> M_commands;

extern "C" void
level_x (float number)
{
  if (level_nodefering)
    return session_x (number);
  x = number;
  M_commands.push_back ({
    .M_determ = "x",
    .M_number = number
  });
}

extern "C" void
level_y (float number)
{
  if (level_nodefering)
    return session_y (number);
  y = number;
  M_commands.push_back ({
    .M_determ = "y",
    .M_number = number
  });
}

extern "C" void
level_width (float number)
{
  if (level_nodefering)
    return session_width (number);
  width = number;
  M_commands.push_back ({
    .M_determ = "width",
    .M_number = number
  });
}

extern "C" void
level_height (float number)
{
  if (level_nodefering)
    return session_height (number);
  height = number;
  M_commands.push_back ({
    .M_determ = "height",
    .M_number = number
  });
}

extern "C" void
level_id (int number)
{
  if (level_nodefering)
    return session_id (number);
  id = number;
  M_commands.push_back ({
    .M_determ = "id",
    .M_integer = number
  });
}

extern "C" int
level_tag (const char *field)
{
  if (level_nodefering)
    return session_tag (field);
  M_commands.push_back ({
    .M_determ = "tag",
    .M_string = field
  });

  if (strcmp (field, "wall") == 0)
    {
      type = TYPE_WALL;
    }
  else if (strcmp (field, "wall_breakable") == 0)
    {
      type = TYPE_WALL_BREAKABLE;
    }
  else if (strcmp (field, "wall_ice") == 0)
    {
      type = TYPE_WALL_ICE;
    }
  else if (strcmp (field, "wall_grid") == 0)
    {
      type = TYPE_WALL_GRID;
    }
  else if (strcmp (field, "wall_door") == 0)
    {
      type = TYPE_WALL_DOOR;
    }
  else if (strcmp (field, "button") == 0)
    {
      type = TYPE_BUTTON;
    }
  else if (strcmp (field, "player") == 0)
    {
      type = TYPE_PLAYER;
    }
  else if (strcmp (field, "trigger_next") == 0)
    {
      type = TYPE_TRIGGER_NEXT;
    }
  else if (strcmp (field, "trigger_dead") == 0)
    {
      type = TYPE_TRIGGER_DEAD;
    }
  else if (strcmp (field, "bonus") == 0)
    {
      type = TYPE_BONUS;
    }
  else if (strcmp (field, "camera_enable") == 0)
    {
      type = TYPE_CAMERA_ENABLE;
    }
  else if (strcmp (field, "camera_top_bound") == 0)
    {
      type = TYPE_CAMERA_TOP_BOUND;
    }
  else if (strcmp (field, "camera_left_bound") == 0)
    {
      type = TYPE_CAMERA_LEFT_BOUND;
    }
  else if (strcmp (field, "camera_right_bound") == 0)
    {
      type = TYPE_CAMERA_RIGHT_BOUND;
    }
  else if (strcmp (field, "camera_bottom_bound") == 0)
    {
      type = TYPE_CAMERA_BOTTOM_BOUND;
    }
  else if (strcmp (field, "disable_bj") == 0)
    {
      type = TYPE_DISABLE_BJ;
    }
  else
    {
      return 0;
    }

  return 1;
}

extern "C" void
level_mkrectangle (void)
{
  if (level_nodefering)
    return session_mkrectangle ();
  M_commands.push_back ({
    .M_determ = "mkrectangle"
  });

  switch (type)
    {
    case TYPE_WALL:
      level.M_walls.push_back ({
          .M_x = x,
          .M_y = y,
          .M_width = width,
          .M_height = height,
          .M_texture = 0,
          .M_target_x = x,
          .M_target_y = y,
          .M_speed = 0,
          .M_id = id,
      });
      break;
    case TYPE_WALL_BREAKABLE:
      level.M_walls.push_back ({
          .M_x = x,
          .M_y = y,
          .M_width = width,
          .M_height = height,
          .M_breakable = 1,
          .M_texture = 1,
          .M_target_x = x,
          .M_target_y = y,
          .M_speed = 0,
          .M_id = id,
      });
      break;
    case TYPE_BUTTON:
      level.M_walls.push_back ({
          .M_x = x,
          .M_y = y,
          .M_width = width,
          .M_height = height,
          .M_texture = 4,
          .M_target_x = x,
          .M_target_y = y,
          .M_speed = 0,
          .M_id = id,
          .M_button = 1,
          .M_target_id = 1,
      });
      break;
    case TYPE_WALL_GRID:
      level.M_walls.push_back ({
          .M_x = x,
          .M_y = y,
          .M_width = width,
          .M_height = height,
          .M_texture = 3,
          .M_skipsbullet = 1,
          .M_target_x = x,
          .M_target_y = y,
          .M_speed = 0,
          .M_id = id,
      });
      break;
    case TYPE_WALL_ICE:
      level.M_walls.push_back ({
          .M_x = x,
          .M_y = y,
          .M_width = width,
          .M_height = height,
          .M_slippery = 1,
          .M_texture = 2,
          .M_target_x = x,
          .M_target_y = y,
          .M_speed = 0,
          .M_id = id,
      });
      break;
    case TYPE_WALL_DOOR:
      level.M_walls.push_back ({
          .M_x = x,
          .M_y = y,
          .M_width = width,
          .M_height = height,
          .M_texture = 6,
          .M_target_x = x,
          .M_target_y = y - height,
          .M_speed = 0,
          .M_id = id,
      });
      break;
    case TYPE_PLAYER:
      level.M_player.M_x = x;
      level.M_player.M_y = y;
      break;
    case TYPE_TRIGGER_NEXT:
      level.M_triggers.push_back ({ .M_x = x,
                                    .M_y = y,
                                    .M_width = width,
                                    .M_height = height,
                                    .M_type = TYPE_TRIGGER_NEXT });
      break;
    case TYPE_TRIGGER_DEAD:
      level.M_triggers.push_back ({ .M_x = x,
                                    .M_y = y,
                                    .M_width = width,
                                    .M_height = height,
                                    .M_type = TYPE_TRIGGER_DEAD });
      break;
    case TYPE_CAMERA_ENABLE:
      level.M_enable_camera = 1;
      break;
    case TYPE_CAMERA_LEFT_BOUND:
      level.M_camera_bounds |= LEFT;
      level.M_camera_left_bound = x;
      break;
    case TYPE_CAMERA_RIGHT_BOUND:
      level.M_camera_bounds |= RIGHT;
      level.M_camera_right_bound = x;
      break;
    case TYPE_CAMERA_TOP_BOUND:
      level.M_camera_bounds |= TOP;
      level.M_camera_top_bound = y;
      break;
    case TYPE_CAMERA_BOTTOM_BOUND:
      level.M_camera_bounds |= BOTTOM;
      level.M_camera_bottom_bound = y;
      break;
    case TYPE_BONUS:
      level.M_has_bonus = 1;
      level.M_bonus.M_x = x;
      level.M_bonus.M_y = y;
      break;
    case TYPE_DISABLE_BJ:
      level.M_nobj = 1;
      break;
    }

  type = 0;
  level_id (0);
}

static void
run_command (auto &&cmd)
{
  if (cmd.M_determ == "x")
    return session_x (cmd.M_number);

  if (cmd.M_determ == "y")
    return session_y (cmd.M_number);

  if (cmd.M_determ == "width")
    return session_width (cmd.M_number);

  if (cmd.M_determ == "height")
    return session_height (cmd.M_number);

  if (cmd.M_determ == "tag")
    return void (session_tag (cmd.M_string.c_str ())); // TODO: runaway error :O

  if (cmd.M_determ == "id")
    return session_id (cmd.M_integer);

  if (cmd.M_determ == "mkrectangle")
    return session_mkrectangle ();

  assert (("You are cooked", 0));
}

extern "C" void
level2session (void)
{
  for (auto &&cmd : M_commands)
    {
      run_command (cmd);
    }
}

extern "C" void
level_reset (void)
{
  M_commands.clear ();

  level.M_player.M_x = 320;
  level.M_player.M_y = 200;

  level.M_walls.clear ();
  level.M_triggers.clear ();
  level.M_has_bonus = 0;

  level.M_enable_camera = 0;
  level.M_camera_bounds = 0;
  level.M_camera_top_bound = 0;
  level.M_camera_left_bound = 0;
  level.M_camera_right_bound = 0;
  level.M_camera_bottom_bound = 0;

  level.M_nobj = 0;
}

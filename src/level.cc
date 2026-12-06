#include <config.h>

#include <tmlib.h>
#include <vector>
#include <level.hh>
#include <string.h>
#include <raylib.h>

level_t level;

static float x;
static float y;
static float width;
static float height;
static int type;

extern "C" void
level_x (float number)
{
  x = number;
}

extern "C" void
level_y (float number)
{
  y = number;
}

extern "C" void
level_width (float number)
{
  width = number;
}

extern "C" void
level_height (float number)
{
  height = number;
}

extern "C" int
level_tag (const char *field)
{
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
  else
    {
      return 0;
    }

  return 1;
}

extern "C" void
level_mkrectangle ()
{
  switch (type)
    {
      case TYPE_WALL:
        level.M_walls.push_back({
          .M_x = x,
          .M_y = y,
          .M_width = width,
          .M_height = height,
          .M_color = BLACK,
        });
        break;
      case TYPE_WALL_BREAKABLE:
        level.M_walls.push_back({
          .M_x = x,
          .M_y = y,
          .M_width = width,
          .M_height = height,
          .M_color = BROWN,
          .M_breakable = 1,
        });
        break;
      case TYPE_WALL_ICE:
        level.M_walls.push_back({
          .M_x = x,
          .M_y = y,
          .M_width = width,
          .M_height = height,
          .M_color = BLUE,
          .M_slippery = 1,
        });
        break;
      case TYPE_PLAYER:
        level.M_player.M_x = x;
        level.M_player.M_y = y;
        break;
      case TYPE_TRIGGER_NEXT:
        level.M_triggers.push_back({
          .M_x = x,
          .M_y = y,
          .M_width = width,
          .M_height = height,
          .M_type = TYPE_TRIGGER_NEXT
        });
        break;
      case TYPE_TRIGGER_DEAD:
        level.M_triggers.push_back({
          .M_x = x,
          .M_y = y,
          .M_width = width,
          .M_height = height,
          .M_type = TYPE_TRIGGER_DEAD
        });
        break;
      case TYPE_BONUS:
        level.M_has_bonus = 1;
        level.M_bonus.M_x = x;
        level.M_bonus.M_y = y;
        break;
    }

  type = 0;
}

extern "C" void
level_reset (void)
{
  level.M_player.M_x = 320;
  level.M_player.M_y = 200;

  level.M_walls.clear ();
  level.M_triggers.clear ();
  level.M_has_bonus = 0;
}

static float x;
static float y;
static float width;
static float height;
static int type;
static int id;

extern "C" void
session_x (float number)
{
  DELME ("session_x");
  x = number;
}

extern "C" void
session_y (float number)
{
  DELME ("session_y");
  y = number;
}

extern "C" void
session_width (float number)
{
  DELME ("session_width");
  width = number;
}

extern "C" void
session_height (float number)
{
  DELME ("session_height");
  height = number;
}

extern "C" void
session_id (int number)
{
  DELME ("session_id");
  id = number;
}

extern "C" int
session_tag (const char *field)
{
  DELME ("session_tag");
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
session_mkrectangle ()
{
  //TODO:)
  DELME ("session_mkrectangle");
}

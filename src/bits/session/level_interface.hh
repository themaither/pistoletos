static float x;
static float y;
static float width;
static float height;
static int type;
static int id;

extern "C" void
session_x (float number)
{
  x = number;
}

extern "C" void
session_y (float number)
{
  y = number;
}

extern "C" void
session_width (float number)
{
  width = number;
}

extern "C" void
session_height (float number)
{
  height = number;
}

extern "C" void
session_id (int number)
{
  id = number;
}

extern "C" int
session_tag (const char *field)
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
  struct position pos;
  struct wall w;
  struct trigger t;
  entt::entity en;
  switch (type)
    {
    case TYPE_WALL:
      pos.M_x = x;
      pos.M_y = y;
      w.M_width = width;
      w.M_height = height;
      w.M_texture = 0;
      w.M_target_x = x;
      w.M_target_y = y;
      w.M_speed = 0;
      w.M_id = id;
      en = session_registry.create ();
      session_registry.emplace<struct position> (en, pos);
      session_registry.emplace<struct wall> (en, w);
      break;
    case TYPE_WALL_BREAKABLE:
      pos.M_x = x;
      pos.M_y = y;
      w.M_width = width;
      w.M_height = height;
      w.M_breakable = 1;
      w.M_texture = 1;
      w.M_target_x = x;
      w.M_target_y = y;
      w.M_speed = 0;
      w.M_id = id;
      en = session_registry.create ();
      session_registry.emplace<struct position> (en, pos);
      session_registry.emplace<struct wall> (en, w);
      break;
    case TYPE_BUTTON:
      pos.M_x = x;
      pos.M_y = y;
      w.M_width = width;
      w.M_height = height;
      w.M_texture = 4;
      w.M_target_x = x;
      w.M_target_y = y;
      w.M_speed = 0;
      w.M_id = id;
      w.M_button = 1;
      w.M_target_id = 1;
      en = session_registry.create ();
      session_registry.emplace<struct position> (en, pos);
      session_registry.emplace<struct wall> (en, w);
      break;
    case TYPE_WALL_GRID:
      pos.M_x = x;
      pos.M_y = y;
      w.M_width = width;
      w.M_height = height;
      w.M_texture = 3;
      w.M_skipsbullet = 1;
      w.M_target_x = x;
      w.M_target_y = y;
      w.M_speed = 0;
      w.M_id = id;
      en = session_registry.create ();
      session_registry.emplace<struct position> (en, pos);
      session_registry.emplace<struct wall> (en, w);
      break;
    case TYPE_WALL_ICE:
      pos.M_x = x;
      pos.M_y = y;
      w.M_width = width;
      w.M_height = height;
      w.M_slippery = 1;
      w.M_texture = 2;
      w.M_target_x = x;
      w.M_target_y = y;
      w.M_speed = 0;
      w.M_id = id;
      en = session_registry.create ();
      session_registry.emplace<struct position> (en, pos);
      session_registry.emplace<struct wall> (en, w);
      break;
    case TYPE_WALL_DOOR:
      pos.M_x = x;
      pos.M_y = y;
      w.M_width = width;
      w.M_height = height;
      w.M_texture = 6;
      w.M_target_x = x;
      w.M_target_y = y - height;
      w.M_speed = 0;
      w.M_id = id;
      en = session_registry.create ();
      session_registry.emplace<struct position> (en, pos);
      session_registry.emplace<struct wall> (en, w);
      break;
    case TYPE_PLAYER:
      session_player.M_x = x;
      session_player.M_y = y;
      break;
    case TYPE_TRIGGER_NEXT:
      pos.M_x = x;
      pos.M_y = y;
      t.M_width = width;
      t.M_height = height;
      t.M_type = TYPE_TRIGGER_NEXT;
      en = session_registry.create ();
      session_registry.emplace<struct position> (en, pos);
      session_registry.emplace<struct trigger> (en, t);
      break;
    case TYPE_TRIGGER_DEAD:
      pos.M_x = x;
      pos.M_y = y;
      t.M_width = width;
      t.M_height = height;
      t.M_type = TYPE_TRIGGER_DEAD;
      en = session_registry.create ();
      session_registry.emplace<struct position> (en, pos);
      session_registry.emplace<struct trigger> (en, t);
      break;
    case TYPE_CAMERA_ENABLE:
      session_enable_camera = 1;
      break;
    case TYPE_CAMERA_LEFT_BOUND:
      session_camera_bounds |= LEFT;
      session_camera_left_bound = x;
      break;
    case TYPE_CAMERA_RIGHT_BOUND:
      session_camera_bounds |= RIGHT;
      session_camera_right_bound = x;
      break;
    case TYPE_CAMERA_TOP_BOUND:
      session_camera_bounds |= TOP;
      session_camera_top_bound = y;
      break;
    case TYPE_CAMERA_BOTTOM_BOUND:
      session_camera_bounds |= BOTTOM;
      session_camera_bottom_bound = y;
      break;
    case TYPE_BONUS:
      session_has_bonus = 1;
      session_bonus.M_x = x;
      session_bonus.M_y = y;
      break;
    case TYPE_DISABLE_BJ:
      session_nobj = 1;
      break;
    }
}

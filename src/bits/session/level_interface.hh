static float x;
static float y;
static float width;
static float height;
static size_t type;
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

static size_t
hashh (const char *s)
{
  return std::hash<std::string_view>{} (s);
}

extern "C" int
session_tag (const char *field)
{
  type = hashh (field);
  return 1;
}

extern "C" void
session_mkrectangle ()
{
  struct position pos;
  struct size siz;
  struct wall w;
  struct trigger t;
  struct player_collision pc;
  struct bullet_collision bc;
  entt::entity en;
  if (type == hashh ("wall"))
    {
      pos.M_x = x;
      pos.M_y = y;
      siz.M_width = width;
      siz.M_height = height;
      w.M_texture = 0;
      w.M_target_x = x;
      w.M_target_y = y;
      w.M_speed = 0;
      w.M_id = id;
      en = session_registry.create ();
      session_registry.emplace<struct position> (en, pos);
      session_registry.emplace<struct size> (en, siz);
      session_registry.emplace<struct wall> (en, w);
      session_registry.emplace<struct player_collision> (en, pc);
      session_registry.emplace<struct bullet_collision> (en, bc);
      return;
    }
  if (type == hashh ("wall_breakable"))
    {
      pos.M_x = x;
      pos.M_y = y;
      siz.M_width = width;
      siz.M_height = height;
      bc.M_breakable = 1;
      w.M_texture = 1;
      w.M_target_x = x;
      w.M_target_y = y;
      w.M_speed = 0;
      w.M_id = id;
      en = session_registry.create ();
      session_registry.emplace<struct position> (en, pos);
      session_registry.emplace<struct size> (en, siz);
      session_registry.emplace<struct wall> (en, w);
      session_registry.emplace<struct player_collision> (en, pc);
      session_registry.emplace<struct bullet_collision> (en, bc);
    }
  if (type == hashh ("button"))
    {
      pos.M_x = x;
      pos.M_y = y;
      siz.M_width = width;
      siz.M_height = height;
      w.M_texture = 4;
      w.M_target_x = x;
      w.M_target_y = y;
      w.M_speed = 0;
      w.M_id = id;
      w.M_button = 1;
      w.M_target_id = 1;
      en = session_registry.create ();
      session_registry.emplace<struct position> (en, pos);
      session_registry.emplace<struct size> (en, siz);
      session_registry.emplace<struct wall> (en, w);
      session_registry.emplace<struct player_collision> (en, pc);
      session_registry.emplace<struct bullet_collision> (en, bc);
    }
  if (type == hashh ("wall_grid"))
    {
      pos.M_x = x;
      pos.M_y = y;
      siz.M_width = width;
      siz.M_height = height;
      w.M_texture = 3;
      w.M_target_x = x;
      w.M_target_y = y;
      w.M_speed = 0;
      w.M_id = id;
      en = session_registry.create ();
      session_registry.emplace<struct position> (en, pos);
      session_registry.emplace<struct size> (en, siz);
      session_registry.emplace<struct wall> (en, w);
      session_registry.emplace<struct player_collision> (en, pc);
    }
  if (type == hashh ("wall_ice"))
    {
      pos.M_x = x;
      pos.M_y = y;
      siz.M_width = width;
      siz.M_height = height;
      pc.M_slippery = 1;
      w.M_texture = 2;
      w.M_target_x = x;
      w.M_target_y = y;
      w.M_speed = 0;
      w.M_id = id;
      en = session_registry.create ();
      session_registry.emplace<struct position> (en, pos);
      session_registry.emplace<struct size> (en, siz);
      session_registry.emplace<struct wall> (en, w);
      session_registry.emplace<struct player_collision> (en, pc);
      session_registry.emplace<struct bullet_collision> (en, bc);
    }
  if (type == hashh ("wall_door"))
    {
      pos.M_x = x;
      pos.M_y = y;
      siz.M_width = width;
      siz.M_height = height;
      w.M_texture = 6;
      w.M_target_x = x;
      w.M_target_y = y - height;
      w.M_speed = 0;
      w.M_id = id;
      en = session_registry.create ();
      session_registry.emplace<struct position> (en, pos);
      session_registry.emplace<struct size> (en, siz);
      session_registry.emplace<struct wall> (en, w);
      session_registry.emplace<struct player_collision> (en, pc);
      session_registry.emplace<struct bullet_collision> (en, bc);
    }
  if (type == hashh ("player"))
    {
      session_player.M_x = x;
      session_player.M_y = y;
    }
  if (type == hashh ("trigger_next"))
    {
      pos.M_x = x;
      pos.M_y = y;
      siz.M_width = width;
      siz.M_height = height;
      t.M_type = TYPE_TRIGGER_NEXT;
      en = session_registry.create ();
      session_registry.emplace<struct position> (en, pos);
      session_registry.emplace<struct size> (en, siz);
      session_registry.emplace<struct trigger> (en, t);
    }
  if (type == hashh ("trigger_dead"))
    {
      pos.M_x = x;
      pos.M_y = y;
      siz.M_width = width;
      siz.M_height = height;
      t.M_type = TYPE_TRIGGER_DEAD;
      en = session_registry.create ();
      session_registry.emplace<struct position> (en, pos);
      session_registry.emplace<struct size> (en, siz);
      session_registry.emplace<struct trigger> (en, t);
    }
  if (type == hashh ("camera_enable"))
    {
      session_enable_camera = 1;
    }
  if (type == hashh ("camera_left_bound"))
    {
      session_camera_bounds |= LEFT;
      session_camera_left_bound = x;
    }
  if (type == hashh ("camera_right_bound"))
    {
      session_camera_bounds |= RIGHT;
      session_camera_right_bound = x;
    }
  if (type == hashh ("camera_top_bound"))
    {
      session_camera_bounds |= TOP;
      session_camera_top_bound = y;
    }
  if (type == hashh ("camera_bottom_bound"))
    {
      session_camera_bounds |= BOTTOM;
      session_camera_bottom_bound = y;
    }
  if (type == hashh ("bonus"))
    {
      session_has_bonus = 1;
      session_bonus.M_x = x;
      session_bonus.M_y = y;
    }
  if (type == hashh ("disable_bj"))
    {
      session_nobj = 1;
    }
}

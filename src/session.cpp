#include <config.h>

#include <ui8_II.h>
#include <raylib.h>
#include <math.h>
#include <imath.h>
#include <progmsg.h>
#include <vector>
#include <algorithm>
#include <clibus.h>
#include <dlf.h>
#include <string.h>
#include <screen_host.h>
#include <btn.h>
#include <assets/assets.h>
#include <sounds.h>
#include <level_select.h>

static float S_horizontal = 0;
static float S_vertical = 0;

static int S_grounded = 0;
static int S_drag = 0;

static int S_done = 0;

static int S_timer_enable = 0;
static float S_timer = 1.0f;
static int S_timer_cond = 0;

static int S_pause_ui;
static int S_note;

static Texture2D S_tile1_texture;
static Texture2D S_tile2_texture;
static Texture2D S_tile3_texture;
static Texture2D S_player_texture;

static Texture2D
LoadTextureFromMemory (unsigned char *data, int length)
{
  Image image = LoadImageFromMemory(".png", data, length);
  Texture2D texture = LoadTextureFromImage (image);
  UnloadImage (image);
  return texture;
}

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

static player S_player;

struct wall
{
  float M_x = 0;
  float M_y = 0;
  float M_width = 0;
  float M_height = 0;
  Color M_color = BLACK;
  int M_slippery = 0;
  int M_breakable = 0;
  /* hit: () => { ... } */
  /* id: object.data (int?) */
  /* action: () => { ... } */
};

static std::vector<wall> S_walls;

struct bullet
{
  float M_x = 0;
  float M_y = 0;
  float M_sx = 0;
};

static std::vector<bullet> S_bullets;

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

static std::vector<trigger> S_triggers;

struct bonus
{
  int M_x;
  int M_y;
};

static bonus S_bonus;
static int S_has_bonus;

static struct
{
  player M_player;
  std::vector<wall> M_walls;
  std::vector<trigger> M_triggers;
  bonus M_bonus;
  int M_has_bonus;
} S_level;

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
        S_level.M_walls.push_back({
          .M_x = x,
          .M_y = y,
          .M_width = width,
          .M_height = height,
          .M_color = BLACK,
        });
        break;
      case TYPE_WALL_BREAKABLE:
        S_level.M_walls.push_back({
          .M_x = x,
          .M_y = y,
          .M_width = width,
          .M_height = height,
          .M_color = BROWN,
          .M_breakable = 1,
        });
        break;
      case TYPE_WALL_ICE:
        S_level.M_walls.push_back({
          .M_x = x,
          .M_y = y,
          .M_width = width,
          .M_height = height,
          .M_color = BLUE,
          .M_slippery = 1,
        });
        break;
      case TYPE_PLAYER:
        S_level.M_player.M_x = x;
        S_level.M_player.M_y = y;
        break;
      case TYPE_TRIGGER_NEXT:
        S_level.M_triggers.push_back({
          .M_x = x,
          .M_y = y,
          .M_width = width,
          .M_height = height,
          .M_type = TYPE_TRIGGER_NEXT
        });
        break;
      case TYPE_TRIGGER_DEAD:
        S_level.M_triggers.push_back({
          .M_x = x,
          .M_y = y,
          .M_width = width,
          .M_height = height,
          .M_type = TYPE_TRIGGER_DEAD
        });
        break;
      case TYPE_BONUS:
        S_level.M_has_bonus = 1;
        S_level.M_bonus.M_x = x;
        S_level.M_bonus.M_y = y;
        break;
    }

  type = 0;
}

extern "C" void
level_reset (void)
{
  S_level.M_player.M_x = 320;
  S_level.M_player.M_y = 200;

  S_level.M_walls.clear ();
  S_level.M_triggers.clear ();
  S_level.M_has_bonus = 0;
}

extern "C" void
session_clear (void)
{
  S_player.M_x = 320;
  S_player.M_y = 200;
  S_player.M_sx = 0;
  S_player.M_sy = 0;

  S_walls.clear ();
  S_triggers.clear ();

  S_has_bonus = 0;
}

extern "C" void
session_start (void)
{
  session_clear ();
  S_player.M_x = S_level.M_player.M_x;
  S_player.M_y = S_level.M_player.M_y;
  S_player.M_sx = 0;
  S_player.M_sy = 0;

  S_walls = S_level.M_walls;
  S_triggers = S_level.M_triggers;

  S_has_bonus = S_level.M_has_bonus;
  S_bonus.M_x = S_level.M_bonus.M_x;
  S_bonus.M_y = S_level.M_bonus.M_y;
}

static void
cli ()
{
  const char *field;
  float number;

  field = dlgets ();
  if (!field)
    {
      dlf_errorf ("Expected more fields. Type 'level help' for more info.");
      return;
    }
  else if (strcmp (field, "help") == 0)
    {
      puts ("--- LEVEL VIRTUAL MACHINE HELP ---");
      puts ("level x <NUMBER> --- Set x to <NUMBER>");
      puts ("level y <NUMBER> --- Set y to <NUMBER>");
      puts ("level width <NUMBER> --- Set width to <NUMBER>");
      puts ("level height <NUMBER> --- Set height to <NUMBER>");
      puts ("level tag <STRING> --- Set a tag to <STRING>");
      puts ("level mkrectangle --- Create game object using previously set values");
      puts ("level reset --- Clear level information");
    }
  else if (strcmp (field, "x") == 0)
    {
      field = dlgets ();
      if (sscanf (field, "%f", &number) != 1)
        {
          dlf_errorf ("Expected 'strtof' style floating point number, got '%s'", field);
          return;
        }
      level_x (number);
      return;
    }
  else if (strcmp (field, "y") == 0)
    {
      field = dlgets ();
      if (sscanf (field, "%f", &number) != 1)
        {
          dlf_errorf ("Expected 'strtof' style floating point number, got '%s'", field);
          return;
        }
      level_y (number);
      return;
    }
  else if (strcmp (field, "width") == 0)
    {
      field = dlgets ();
      if (sscanf (field, "%f", &number) != 1)
        {
          dlf_errorf ("Expected 'strtof' style floating point number, got '%s'", field);
          return;
        }
      level_width (number);
      return;
    }
  else if (strcmp (field, "height") == 0)
    {
      field = dlgets ();
      if (sscanf (field, "%f", &number) != 1)
        {
          dlf_errorf ("Expected 'strtof' style floating point number, got '%s'", field);
          return;
        }
      level_height (number);
      return;
    }
  else if (strcmp (field, "tag") == 0)
    {
      field = dlgets ();
      if (!field)
        {
          dlf_errorf ("Expected more fields");
          return;
        }

      if (!level_tag (field))
        {
          dlf_errorf ("Tag '%s' unsupported", field);
          fprintf (stderr, "Possible tags:\n");
          fprintf (stderr, " wall --- An ordinary wall\n");
          fprintf (stderr, " wall_breakable --- wall which breaks on bullet hit\n");
          fprintf (stderr, " wall_ice --- wall which does not apply ground drag\n");
          fprintf (stderr, " player --- use rectangle x and y as player position\n");
          fprintf (stderr, " trigger_next --- trigger for completing the level\n");
          fprintf (stderr, " trigger_dead --- trigger for failing the level\n");
          return;
        }

      return;
    }
  else if (strcmp (field, "mkrectangle") == 0)
    {
      level_mkrectangle ();
      return;
    }
  else if (strcmp (field, "reset") == 0)
    {
      level_reset ();
      return;
    }
  else
    {
      dlf_errorf ("Unrecognized level directive '%s'. Type 'level help' for more info.",
                  field);
      return;
    }
}

static void
session_cli ()
{
  const char *field;
  float number;

  field = dlgets ();
  if (!field)
    {
      dlf_errorf ("Expected more fields. Type 'session help' for more info.");
      return;
    }
  else if (strcmp (field, "help") == 0)
    {
      puts ("-session-");
      puts ("session clear --- Remove all level info");
      puts ("session start --- Start a level");
    }
  else if (strcmp (field, "clear") == 0)
    {
      session_clear ();
      return;
    }
  else if (strcmp (field, "start") == 0)
    {
      session_start ();
      return;
    }
  else
    {
      dlf_errorf ("Unrecognized level directive '%s'. Type 'session help' for more info.",
                  field);
      return;
    }
}

extern "C" void
session_reset ()
{
  S_done = 0;
  S_walls.clear ();
  S_bullets.clear ();
  S_triggers.clear ();
}

static int
pause_menu_update (int)
{
  ui8_nav_reset ();
  ui8_select ();
  ui8_update (S_pause_ui, 0, 0, 640, 400);
  ui8_deselect ();
  if (IsKeyPressed (KEY_ESCAPE))
    {
      screen_host_kill (1);
    }
  return 0;
}

extern "C" void session_draw (int);

static void
pause_menu_draw (int)
{
  session_draw (0);
  DrawRectangle (0, 0, 640, 400, {0, 0, 0, 127});
  ui8_select ();
  ui8_draw (S_pause_ui, 0, 0, 640, 400);
  ui8_deselect ();
}

static void
pause_resume (void)
{
  screen_host_kill (1);
}

static void
pause_restart (void)
{
  session_start ();
  pause_resume ();
}

static void
pause_quit (void)
{
  screen_host_kill (1);
  session_reset ();
  screen_host_kill (1);
}

extern "C" void
session_init ()
{
  S_tile1_texture = LoadTextureFromMemory (assets_tile1, assets_tile1_len);
  S_tile2_texture = LoadTextureFromMemory (assets_tile2, assets_tile2_len);
  S_tile3_texture = LoadTextureFromMemory (assets_tile3, assets_tile3_len);
  S_player_texture = LoadTextureFromMemory (assets_player, assets_player_len);

  clibus_doc ("   Operate on current level");
  clibus_usage ("level [COMMAND]...");
  clibus_push ("level", cli);

  clibus_doc ("   Manage session");
  clibus_usage ("session [COMMAND]...");
  clibus_push ("session", session_cli);

        ui8_begin_stack ();
            ui8_text ("Resume");
          ui8_button (mkdelegate (pause_resume));
            ui8_text ("Restart");
          ui8_button (mkdelegate (pause_restart));

          ui8_text ("Sound: off");
          ui8_button (mkdelegate (sound_enable));

          ui8_text ("Sound: on");
          ui8_button (mkdelegate (sound_disable));

          ui8_replace_if (sound_enabled);

            ui8_text ("Quit");
          ui8_button (mkdelegate (pause_quit));

        ui8_stack ();
      ui8_accent (DARKBLUE);
      ui8_light (BLACK);
      ui8_dark (WHITE);
    ui8_border ();
    ui8_text ("Game paused");
    ui8_append_top ();
  ui8_border ();

  ui8_center ();
  S_pause_ui = ui8_hold ();
}

static void
DrawTextureTiled (Texture2D texture, int x, int y, int width, int height)
{
  for (int i = 0; i < width / texture.width; ++i)
    for (int j = 0; j < height / texture.height; ++j)
      {
        DrawTexture (texture, x + i * texture.width,
                     y + j * texture.height, WHITE);
      }
}

extern "C" void
session_draw (int)
{
  ClearBackground (SKYBLUE);

  DrawRectangle (S_player.M_x - 10,
                 S_player.M_y - 10, 20, 20, RED);
  static int S_last_horiz = 1;

  if (S_horizontal != 0)
    S_last_horiz = S_horizontal;

  if (S_last_horiz > 0)
    {
      if (!S_grounded)
        {
          DrawTexturePro(S_player_texture,
                        {0, 100, 20, 20}, {S_player.M_x - 10, S_player.M_y - 10, 20, 20},
                        {0, 0}, 0.f, WHITE);
        }
      else if (S_horizontal == 0)
        {
          DrawTexturePro(S_player_texture,
                        {0, 60, 20, 20}, {S_player.M_x - 10, S_player.M_y - 10, 20, 20},
                        {0, 0}, 0.f, WHITE);
        }
      else
        {
          if (fmod (GetTime (), .2f) < .1f)
            DrawTexturePro(S_player_texture,
                          {0, 140, 20, 20}, {S_player.M_x - 10, S_player.M_y - 10, 20, 20},
                          {0, 0}, 0.f, WHITE);
          else
            DrawTexturePro(S_player_texture,
                          {0, 60, 20, 20}, {S_player.M_x - 10, S_player.M_y - 10, 20, 20},
                          {0, 0}, 0.f, WHITE);
        }
    }
  else
    {
      if (!S_grounded)
        {
          DrawTexturePro(S_player_texture,
                        {0, 80, 20, 20}, {S_player.M_x - 10, S_player.M_y - 10, 20, 20},
                        {0, 0}, 0.f, WHITE);
        }
      else if (S_horizontal == 0)
        {
          DrawTexturePro(S_player_texture,
                        {0, 40, 20, 20}, {S_player.M_x - 10, S_player.M_y - 10, 20, 20},
                        {0, 0}, 0.f, WHITE);
        }
      else
        {
          if (fmod (GetTime (), .2f) < .1f)
            DrawTexturePro(S_player_texture,
                          {0, 120, 20, 20}, {S_player.M_x - 10, S_player.M_y - 10, 20, 20},
                          {0, 0}, 0.f, WHITE);
          else
            DrawTexturePro(S_player_texture,
                          {0, 40, 20, 20}, {S_player.M_x - 10, S_player.M_y - 10, 20, 20},
                          {0, 0}, 0.f, WHITE);
        }

    }

  for (size_t i = 0; i < S_walls.size (); ++i)
    {
      if (S_walls[i].M_breakable == 2)
        continue;

      if (S_walls[i].M_breakable)
        {
          DrawTextureTiled (S_tile2_texture,
                            S_walls[i].M_x - S_walls[i].M_width / 2.f,
                            S_walls[i].M_y - S_walls[i].M_height / 2.f,
                            S_walls[i].M_width, S_walls[i].M_height);
        }
      else if (S_walls[i].M_slippery)
        {
          DrawTextureTiled (S_tile3_texture,
                            S_walls[i].M_x - S_walls[i].M_width / 2.f,
                            S_walls[i].M_y - S_walls[i].M_height / 2.f,
                            S_walls[i].M_width, S_walls[i].M_height);
        }
      else
        {
          DrawTextureTiled (S_tile1_texture,
                            S_walls[i].M_x - S_walls[i].M_width / 2.f,
                            S_walls[i].M_y - S_walls[i].M_height / 2.f,
                            S_walls[i].M_width, S_walls[i].M_height);
        }
    }

  for (size_t i = 0; i < S_bullets.size (); ++i)
    {
      DrawRectangle (S_bullets[i].M_x - 2.5f,
                     S_bullets[i].M_y - 2.5f,
                     5.f, 5.f, YELLOW);
    }

  if (S_has_bonus)
    {
      DrawRectangle (S_bonus.M_x - 10.f,
                     S_bonus.M_y - 10.f,
                     20.f, 20.f, YELLOW);
    }
}

static Vector2
CheckCollisionRecsPro (Rectangle rec1, Rectangle rec2)
{
  Rectangle intersection = GetCollisionRec (rec1, rec2);

  Vector2 result;
  if (!CheckCollisionRecs (rec1, rec2))
    {
      result.x = 0;
      result.y = 0;
      return result;
    }

  Vector2 rec1_center = { rec1.x + rec1.width / 2, rec1.y + rec1.height / 2};
  Vector2 rec2_center = { rec2.x + rec2.width / 2, rec2.y + rec2.height / 2};

  if (intersection.width < intersection.height)
    {
      result.x = intersection.width;
      if (rec2_center.x - rec1_center.x < 0)
        result.x = -result.x;
      result.y = 0;
      return result;
    }
  else
    {
      result.x = 0;
      result.y = intersection.height;
      if (rec2_center.y - rec1_center.y < 0)
        result.y = -result.y;
      return result;
    }
}
static void
collision_system_ULTRA (float sta_x, float sta_y, float sta_width, float sta_height,
                        float dyn_x, float dyn_y, float dyn_width, float dyn_height,
                        float dyn_dx, float dyn_dy, float *xcols, float *ycols)
{
  Rectangle wall;
  Rectangle player;
  wall.x = sta_x - sta_width / 2;
  wall.y = sta_y - sta_height / 2;
  wall.width = sta_width;
  wall.height = sta_height;
  player.x = dyn_x - dyn_width / 2;
  player.y = dyn_y - dyn_height / 2;
  player.width = dyn_width;
  player.height = dyn_height;

  player.x += dyn_dx;
  Vector2 result_x = CheckCollisionRecsPro (wall, player);
  player.x -= dyn_dx;

  player.y += dyn_dy;
  Vector2 result_y = CheckCollisionRecsPro (wall, player);
  player.y -= dyn_dy;

  *xcols = 0.f;
  *ycols = 0.f;

  if (result_y.y != 0)
    {
      *ycols = result_y.y;
    }

  if (result_x.x != 0)
    {
      *xcols = result_x.x;
    }
}

extern "C" int
session_update (int)
{
  sound_play_music (NULL);

  if (S_timer_enable && S_timer <= 0)
    {
      if (S_timer_cond == 1)
        {
          session_start ();
        }
      else if (S_timer_cond == 2)
        {
          session_reset ();
          screen_host_kill (1);
        }
      S_timer_cond = 0;
      S_timer_enable = 0;
    }

  if (S_timer_enable)
    {
      S_timer -= GetFrameTime ();
    }

  if (IsEscapePressed ())
    {
      screen_host_push (0, pause_menu_update, pause_menu_draw, NULL);
    }

  S_vertical = 0;
  S_horizontal = 0;

  if (IsKeyDown (KEY_W))
    S_vertical = -1;
  if (IsKeyDown (KEY_S))
    S_vertical = 1;
  if (IsKeyDown (KEY_A))
    S_horizontal = -1;
  if (IsKeyDown (KEY_D))
    S_horizontal = 1;

  if (IsKeyPressed (KEY_SPACE))
    {
      if (S_grounded)
        {
          S_player.M_sy = -350.f;
          S_grounded = 0;
        }
    }

  S_player.M_dx = S_horizontal * S_player.M_speed * GetFrameTime ();
  S_player.M_dy = 0;

  if (IsKeyPressed (KEY_KP_ADD) || IsKeyPressed (KEY_BACKSLASH)
        || IsKeyPressed (KEY_E) || IsKeyPressed (KEY_ENTER)
        || IsMouseButtonPressed (MOUSE_BUTTON_LEFT))
    {
      if (S_horizontal != 0)
      {
        bullet b;

        b.M_x = S_player.M_x;
        b.M_y = S_player.M_y;
        b.M_sx = S_horizontal;

        S_bullets.push_back (b);
      }
    }

  S_grounded = 0;
  S_drag = 0;

  /* Checking if player is on the ground.  This is done by checking if any wall
     and area under player collides. */
  for (size_t i = 0; i < S_walls.size (); ++i)
    {
      Rectangle surf;
      Rectangle wall;

      surf.x = S_player.M_x - S_player.M_width / 2;
      surf.y = S_player.M_y + S_player.M_height;
      surf.width = S_player.M_width;
      surf.height = 4;

      wall.x = S_walls[i].M_x - S_walls[i].M_width / 2;
      wall.y = S_walls[i].M_y - S_walls[i].M_height / 2;
      wall.width = S_walls[i].M_width;
      wall.height = S_walls[i].M_height;

      if (CheckCollisionRecs (surf, wall))
        {
          if (!S_walls[i].M_slippery)
            S_drag = 1;
          S_grounded = true;
          break;
        }
    }

  if (S_grounded && S_drag)
    {
      S_player.M_sx /= powf (5000, GetFrameTime ());
    }

  for (size_t i = 0; i < S_triggers.size (); ++i)
    {
      Rectangle trigger;
      Rectangle player;

      trigger.x = S_triggers[i].M_x - S_triggers[i].M_width / 2;
      trigger.y = S_triggers[i].M_y - S_triggers[i].M_height / 2;
      trigger.width = S_triggers[i].M_width;
      trigger.height = S_triggers[i].M_height;

      player.x = S_player.M_x - 10;
      player.y = S_player.M_y - 10;
      player.width = 20;
      player.height = 20;

      if (CheckCollisionRecs (trigger, player))
        {
          switch (S_triggers[i].M_type)
            {
            case TYPE_TRIGGER_NEXT:
              if (S_timer_cond != 0)
                break;
              S_timer_cond = 2;
              sound_play_cue (sound_win_cue);
              S_timer = 0.3f;
              S_timer_enable = 1;
              break;
            case TYPE_TRIGGER_DEAD:
              if (S_timer_cond != 0)
                break;
              S_timer_cond = 1;
              sound_play_cue (sound_death_cue);
              S_timer = 0.3f;
              S_timer_enable = 1;
              break;
            }
        }
    }


  if (S_has_bonus)
  {
    Rectangle bonus;
    Rectangle player;

    player.x = S_player.M_x - 10;
    player.y = S_player.M_y - 10;
    player.width = 20;
    player.height = 20;

    bonus.x = S_bonus.M_x - 10;
    bonus.y = S_bonus.M_y - 10;
    bonus.width = 20;
    bonus.height = 20;

    if (CheckCollisionRecs (player, bonus))
    {
      S_has_bonus = 0;
      sound_play_cue (sound_secret_cue);
      level_select_secret |= S_note;
    }
  }

  for (size_t i = 0; i < S_bullets.size (); ++i)
    {
      S_bullets[i].M_x += S_bullets[i].M_sx * 500 * GetFrameTime ();

      int hit = 0;

      /* This loop performed quite well even in JS, so i don't care
         about it having O(n^2) time complexity or something. */
      for (size_t j = 0; j < S_walls.size (); ++j)
        {
          if (S_walls[j].M_breakable == 2)
            continue;

          Vector2 bullet;
          Rectangle wall;
          bullet.x = S_bullets[i].M_x;
          bullet.y = S_bullets[i].M_y;

          wall.x = S_walls[j].M_x - S_walls[j].M_width / 2;
          wall.y = S_walls[j].M_y - S_walls[j].M_height / 2;
          wall.width = S_walls[j].M_width;
          wall.height = S_walls[j].M_height;

          if (CheckCollisionPointRec (bullet, wall))
            {
              if (S_walls[j].M_breakable == 1)
                {
                  S_walls[j].M_breakable = 2;
                }

              if (!hit)
                {
                  /* Weird calculations for bullet jumping */
                  float x = S_player.M_x - S_bullets[i].M_x;
                  float y = S_player.M_y - S_bullets[i].M_y;
                  float distsqr = x * x + y * y;
                  float norm = (2750.f / (1.f + distsqr)) / 10.f;

                  if (x * x + y * y <= 2750.f)
                    {
                      if (S_bullets[i].M_x < S_player.M_x)
                        {
                          S_player.M_sx += 220.f * norm;
                        }
                      else if (S_bullets[i].M_x > S_player.M_x)
                        {
                          S_player.M_sx += -220.f * norm;
                        }
                    }
                  hit = 1;
                }

              std::iter_swap (S_bullets.begin () + i, S_bullets.end () - 1);
              S_bullets.resize (S_bullets.size () - 1);

              break;
            }
        }
    }

  /* Gravity. */
  S_player.M_sy += 600.f * GetFrameTime ();

  /* Applying speed */
  S_player.M_dx += S_player.M_sx * GetFrameTime ();

  S_player.M_dy += S_player.M_sy * GetFrameTime ();

  /* Checking if player and wall will intersect on the next frame.  This is
     the easiest collision system that i know, and also the jankiest. */
  for (size_t i = 0; i < S_walls.size (); ++i)
    {
      if (S_walls[i].M_breakable == 2)
      {
        continue;
      }

      float colx = 0.f;
      float coly = 0.f;

      collision_system_ULTRA (S_walls[i].M_x, S_walls[i].M_y, S_walls[i].M_width, S_walls[i].M_height,
                              S_player.M_x, S_player.M_y, 20, 20,
                              S_player.M_dx, S_player.M_dy, &colx, &coly);

      if (colx != 0.f)
        {
          S_player.M_x += colx;
          S_player.M_sx = 0;
        }

      if (coly != 0.f)
        {
          S_player.M_y += coly;
          S_player.M_sy = 0;
        }
    }

  /* Very cheesy, but seems to work._. */
  if (S_player.M_dy == 0)
    S_player.M_sy = 0;

  S_player.M_x += S_player.M_dx;
  S_player.M_dx = 0;

  S_player.M_y += S_player.M_dy;
  S_player.M_dy = 0;

  return 0;
}

extern "C" void
session_setnote (int note)
{
  S_note = note;
}

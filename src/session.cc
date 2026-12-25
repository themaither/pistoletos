#include <config.h>

#include "session.h"

#include <algorithm>
#include <gal.h>
#include <level.hh>
#include <level_select.h>
#include <math.h>
#include <raylib.h>
#include <raymath.h>
#include <smix.h>
#include <string.h>
#include <tmlib.h>
#include <tmuilib.h>
#include <ui8.h>
#include <vector>
#include <assert.h>
#include <entt/entt.hpp>

extern "C" void levels (int note);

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

extern "C" Texture2D bg_texture;
extern "C" Texture2D bg0_texture;
extern "C" Texture2D bg1_texture;
extern "C" Texture2D bg2_texture;
extern "C" Texture2D tile1_texture;
extern "C" Texture2D tile2_texture;
extern "C" Texture2D tile3_texture;
extern "C" Texture2D tile4_texture;
extern "C" Texture2D tile5_texture;
extern "C" Texture2D tile6_texture;
extern "C" Texture2D tile7_texture;
extern "C" Texture2D tile8_texture;
extern "C" Texture2D tile9_texture;
extern "C" Texture2D pickup_texture;
extern "C" Texture2D player_texture;
extern "C" int sound_win_sfx;
extern "C" int sound_death_sfx;
extern "C" int sound_secret_sfx;
extern "C" int sound_assignment;

int session_switch_to_next = 0;
int session_next_level = 0;
int session_levelno = 0;

float session_offset_x = 0;
float session_offset_y = 0;

float session_camera_offset_x = 0;
float session_camera_offset_y = 0;

int session_enable_camera = 0;
int session_nobj = 0;

extern "C" void l24_start (void);
extern "C" void l24_update (void);
extern "C" void l24_draw (void);

extern "C" void l25_start (void);
extern "C" void l25_update (void);
extern "C" void l25_draw (void);

/*
  '* any control *' ; body
  '* any control *' ; title
  'ui8_my_window'
*/
static void
ui8_my_window ()
{
  ui8_control_t title = ui8_pop ();

  ui8_accent (DARKBLUE);
  ui8_light (BLACK);
  ui8_dark (WHITE);
  ui8_border ();

  ui8_push (title);
  ui8_append_top ();

  ui8_border ();
}


static int
style ()
{
  if (session_levelno >= 16 && session_levelno < 21)
    return 1;

  if (session_levelno >= 21)
    return 2;

  return 0;
}

enum
{
  LEFT = 1,
  RIGHT = 2,
  TOP = 4,
  BOTTOM = 8
};

int session_camera_bounds = 0;
int session_camera_top_bound = 0;
int session_camera_bottom_bound = 0;
int session_camera_left_bound = 0;
int session_camera_right_bound = 0;

player session_player;

std::vector<wall> session_walls;
std::vector<bullet> session_bullets;
static std::vector<trigger> S_triggers;

entt::registry session_registry;

static bonus S_bonus;
static int S_has_bonus;

void
session_kill_player (void)
{
  if (S_timer_cond != 0)
    return;
  S_timer_cond = 1;
  smix_play_sfx (sound_death_sfx);
  S_timer = 0.3f;
  S_timer_enable = 1;
}

extern "C" void
session_clear (void)
{
  session_enable_camera = 0;
  session_camera_top_bound = 0;
  session_camera_left_bound = 0;
  session_camera_right_bound = 0;
  session_camera_bottom_bound = 0;
  session_camera_bounds = 0;
  session_offset_x = 0;
  session_offset_y = 0;

  session_player.M_x = 320;
  session_player.M_y = 200;
  session_player.M_sx = 0;
  session_player.M_sy = 0;

  session_walls.clear ();
  S_triggers.clear ();
  session_registry.clear ();

  S_has_bonus = 0;
}

static void
info (void)
{
  static int S_info;
  if (sit == SITINIT)
    {
      ui8_begin_stack ();
      ui8_text ("You wake up in this wacky facility without");
      ui8_text ("any memories of the past.  You don't feel");
      ui8_text ("like being here, so escape at any cost!");
      ui8_text ("");
      ui8_text (" == Controls == ");
      ui8_text ("A,D --- move");
      ui8_text ("Space --- jump");
      ui8_text ("E,Enter,Numpad+,Backslash,Mouse --- shoot");
      ui8_text ("Alt+F4 --- win");
      ui8_text ("Got it");
      ui8_button (mkdelegate (tmui_screen_host_pop));
      ui8_stack ();
      ui8_text ("Lore");
      ui8_my_window ();
      ui8_center ();
      S_info = ui8_hold ();
    }

  if (sit == SITUPDATE)
    smix_play (sound_assignment);

  if (sit == SITDRAW)
    DrawTexture (bg_texture, 0, 0, WHITE);

  ui8_begin_host ();
  ui8 (S_info, 0, 0, 640, 400);
  ui8_host ();
}

static void
info2 (void)
{
  static int S_info;
  if (sit == SITINIT)
    {
      ui8_begin_stack ();
      ui8_text ("  FROM: Very important person");
      ui8_text ("    TO: Some Guy");
      ui8_text ("A very naughty person somewhere in arctic");
      ui8_text ("stole all presents to fuel his gross rocket");
      ui8_text (", which is going to destroy universe");
      ui8_text ("if you not act fast.");
      ui8_text ("Got it");
      ui8_button (mkdelegate (tmui_screen_host_pop));
      ui8_stack ();
      ui8_text ("!!IMPORTANT");
      ui8_my_window ();
      ui8_center ();
      S_info = ui8_hold ();
    }

  if (sit == SITUPDATE)
    smix_play (sound_assignment);

  if (sit == SITDRAW)
    DrawTexture (bg_texture, 0, 0, WHITE);

  ui8_begin_host ();
  ui8 (S_info, 0, 0, 640, 400);
  ui8_host ();
}

static void
info3 (void)
{
  static int S_info;
  if (sit == SITINIT)
    {
      ui8_begin_stack ();
      ui8_text ("How dare you trespass my highly secret military base.");
      ui8_text ("I am very angry. So angry that i'am am going to fight");
      ui8_text ("you.");
      ui8_text ("Good luck");
      ui8_button (mkdelegate (tmui_screen_host_pop));
      ui8_stack ();
      ui8_text ("-- Greennose");
      ui8_my_window ();
      ui8_center ();
      S_info = ui8_hold ();
    }

  if (sit == SITUPDATE)
    smix_play (sound_assignment);

  if (sit == SITDRAW)
    DrawTexture (bg_texture, 0, 0, WHITE);

  ui8_begin_host ();
  ui8 (S_info, 0, 0, 640, 400);
  ui8_host ();
}

static int S_shownoinfo = 0;

extern "C" void
session_start (void)
{
  if (session_levelno == 1 && !S_shownoinfo)
    {
      tmui_screen_host_push (mkdelegate (info), mkdelegate (info));
    }

  if (session_levelno == 16 && !S_shownoinfo)
    {
      tmui_screen_host_push (mkdelegate (info2), mkdelegate (info2));
    }

  if (session_levelno == 25 && !S_shownoinfo)
    {
      tmui_screen_host_push (mkdelegate (info3), mkdelegate (info3));
    }

  session_clear ();
  session_player.M_x = level.M_player.M_x;
  session_player.M_y = level.M_player.M_y;
  session_player.M_sx = 0;
  session_player.M_sy = 0;

  /* Temporary mirroring */
  session_walls = level.M_walls;
  for (auto &&wall : level.M_walls)
    {
      auto entity = session_registry.create();
      session_registry.emplace<struct wall> (entity, wall);
    }

  S_triggers = level.M_triggers;
  for (auto &&trigger : level.M_triggers)
    {
      auto entity = session_registry.create();
      session_registry.emplace<struct trigger> (entity, trigger);
    }

  S_has_bonus = level.M_has_bonus;
  S_bonus.M_x = level.M_bonus.M_x;
  S_bonus.M_y = level.M_bonus.M_y;

  session_enable_camera = level.M_enable_camera;
  session_camera_top_bound = level.M_camera_top_bound;
  session_camera_left_bound = level.M_camera_left_bound;
  session_camera_right_bound = level.M_camera_right_bound;
  session_camera_bottom_bound = level.M_camera_bottom_bound;
  session_camera_bounds = level.M_camera_bounds;

  session_nobj = level.M_nobj;

  if (session_levelno == 24)
    l24_start ();

  if (session_levelno == 25)
    l25_start ();
}

/* TODO: difference between 'session_clear'? */
extern "C" void
session_reset ()
{
  S_done = 0;
  session_walls.clear ();
  session_bullets.clear ();
  S_triggers.clear ();
  session_registry.clear ();
  session_camera_offset_x = 0;
  session_camera_offset_y = 0;
}

extern "C" void session_draw (void);

static void
pause_menu (void)
{
  if (sit == SITDRAW)
    {
      session_draw ();
      DrawRectangle (0, 0, 640, 400, { 0, 0, 0, 127 });
    }

  ui8_begin_host ();
  ui8 (S_pause_ui, 0, 0, 640, 400);
  ui8_host ();

  if (sit == SITUPDATE && IsKeyPressed (KEY_ESCAPE))
    tmui_screen_host_pop ();
}

static void
pause_resume (void)
{
  tmui_screen_host_pop ();
}

static void
pause_restart (void)
{
  S_shownoinfo = 1;
  session_start ();
  S_shownoinfo = 0;
  pause_resume ();
}

static void
pause_quit (void)
{
  tmui_screen_host_pop ();
  session_reset ();
  tmui_screen_host_pop ();
}

extern "C" void session_cli (void);
extern "C" void level_cli (void);

extern "C" void
session_init ()
{
  info ();
  info2 ();
  info3 ();

  clibus_doc ("Current session commands");
  clibus_usage ("session (...)");
  clibus_push ("session", session_cli);

  clibus_doc ("Level commands");
  clibus_usage ("level (...)");
  clibus_push ("level", level_cli);

  ui8_begin_stack ();
  ui8_text ("Resume");
  ui8_button (mkdelegate (pause_resume));
  ui8_text ("Restart");
  ui8_button (mkdelegate (pause_restart));

  ui8_text ("Sound: off");
  ui8_button (mkdelegate (smix_enable));

  ui8_text ("Sound: on");
  ui8_button (mkdelegate (smix_disable));

  ui8_replace_if (smix_enabled);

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
  ui8_pop ();
}

static void
DrawTextureTiled (Texture2D texture, int x, int y, int width, int height)
{
  for (int i = 0; i < width / texture.width; ++i)
    for (int j = 0; j < height / texture.height; ++j)
      {
        DrawTexture (texture, x + i * texture.width, y + j * texture.height,
                     WHITE);
      }
}


extern "C" void
session_draw (void)
{
  if (session_enable_camera)
    {
      session_offset_x = -flerpf (-session_offset_x, (session_player.M_x - 320 + session_camera_offset_x), 0.35);
      session_offset_y = -flerpf (-session_offset_y, (session_player.M_y - 200 + session_camera_offset_y), 0.35);

      if (session_camera_bounds & LEFT)
        {
          session_offset_x
              = fminf (session_offset_x, -session_camera_left_bound);
        }
      if (session_camera_bounds & TOP)
        {
          session_offset_y
              = fminf (session_offset_y, -session_camera_top_bound);
        }
      if (session_camera_bounds & RIGHT)
        {
          session_offset_x
              = fmaxf (session_offset_x, -session_camera_right_bound + 640);
        }
      if (session_camera_bounds & BOTTOM)
        {
          session_offset_y
              = fmaxf (session_offset_y, -session_camera_bottom_bound + 400);
        }
    }

  if (session_levelno != 24 && session_levelno != 25)
    {
      if (style () == 1)
        {
          DrawTexture (bg1_texture, 0, 0, WHITE);
        }
      else if (style () == 2)
        {
          DrawTexture (bg2_texture, 0, 0, WHITE);
        }
      else
        {
          DrawTexture (bg0_texture, 0, 0, WHITE);
        }
    }

  if (session_levelno == 24)
    l24_draw ();

  if (session_levelno == 25)
    l25_draw ();

  static int S_last_horiz = 1;

  if (S_horizontal != 0)
    S_last_horiz = S_horizontal;

  if (S_last_horiz > 0)
    {
      if (!S_grounded)
        {
          DrawTexturePro (player_texture, { 0, 100, 20, 20 },
                          { session_player.M_x - 10 + session_offset_x,
                            session_player.M_y - 10 + session_offset_y, 20, 20 },
                          { 0, 0 }, 0.f, WHITE);
        }
      else if (S_horizontal == 0)
        {
          DrawTexturePro (player_texture, { 0, 60, 20, 20 },
                          { session_player.M_x - 10 + session_offset_x,
                            session_player.M_y - 10 + session_offset_y, 20, 20 },
                          { 0, 0 }, 0.f, WHITE);
        }
      else
        {
          if (fmod (GetTime (), .2f) < .1f)
            DrawTexturePro (player_texture, { 0, 140, 20, 20 },
                            { session_player.M_x - 10 + session_offset_x,
                              session_player.M_y - 10 + session_offset_y, 20, 20 },
                            { 0, 0 }, 0.f, WHITE);
          else
            DrawTexturePro (player_texture, { 0, 60, 20, 20 },
                            { session_player.M_x - 10 + session_offset_x,
                              session_player.M_y - 10 + session_offset_y, 20, 20 },
                            { 0, 0 }, 0.f, WHITE);
        }
    }
  else
    {
      if (!S_grounded)
        {
          DrawTexturePro (player_texture, { 0, 80, 20, 20 },
                          { session_player.M_x + session_offset_x - 10,
                            session_player.M_y + session_offset_y - 10, 20, 20 },
                          { 0, 0 }, 0.f, WHITE);
        }
      else if (S_horizontal == 0)
        {
          DrawTexturePro (player_texture, { 0, 40, 20, 20 },
                          { session_player.M_x + session_offset_x - 10,
                            session_player.M_y + session_offset_y - 10, 20, 20 },
                          { 0, 0 }, 0.f, WHITE);
        }
      else
        {
          if (fmod (GetTime (), .2f) < .1f)
            DrawTexturePro (player_texture, { 0, 120, 20, 20 },
                            { session_player.M_x + session_offset_x - 10,
                              session_player.M_y + session_offset_y - 10, 20, 20 },
                            { 0, 0 }, 0.f, WHITE);
          else
            DrawTexturePro (player_texture, { 0, 40, 20, 20 },
                            { session_player.M_x + session_offset_x - 10,
                              session_player.M_y + session_offset_y - 10, 20, 20 },
                            { 0, 0 }, 0.f, WHITE);
        }
    }

  for (size_t i = 0; i < session_walls.size (); ++i)
    {
      if (session_walls[i].M_derelict)
        continue;

      Texture2D texture;
      switch (session_walls[i].M_texture)
        {
        case 0:
          if (style () == 1)
            {
              texture = tile8_texture;
            }
          else if (style () == 2)
            {
              texture = tile9_texture;
            }
          else
            {
              texture = tile1_texture;
            }
          break;
        case 1:
          texture = tile2_texture;
          break;
        case 2:
          texture = tile3_texture;
          break;
        case 3:
          texture = tile4_texture;
          break;
        case 4:
          texture = tile5_texture;
          break;
        case 5:
          texture = tile6_texture;
          break;
        case 6:
          texture = tile7_texture;
          break;
        }

      DrawTextureTiled (
          texture,
          session_walls[i].M_x + session_offset_x - session_walls[i].M_width / 2.f,
          session_walls[i].M_y + session_offset_y - session_walls[i].M_height / 2.f,
          session_walls[i].M_width, session_walls[i].M_height);
    }

  for (size_t i = 0; i < session_bullets.size (); ++i)
    {
      DrawRectangle (session_bullets[i].M_x + session_offset_x - 2.5f,
                     session_bullets[i].M_y + session_offset_y - 2.5f, 5.f, 5.f,
                     YELLOW);
    }

  if (S_has_bonus)
    {
      DrawTexture (pickup_texture,
                   S_bonus.M_x + session_offset_x - 10.f,
                   S_bonus.M_y + session_offset_y - 10.f, WHITE);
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

  Vector2 rec1_center = { rec1.x + rec1.width / 2, rec1.y + rec1.height / 2 };
  Vector2 rec2_center = { rec2.x + rec2.width / 2, rec2.y + rec2.height / 2 };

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
collision_system_ULTRA (float sta_x, float sta_y, float sta_width,
                        float sta_height, float dyn_x, float dyn_y,
                        float dyn_width, float dyn_height, float dyn_dx,
                        float dyn_dy, float *xcols, float *ycols)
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

extern "C" void
session_destroy_wall (int id)
{
  for (size_t i = 0; i < session_walls.size (); ++i)
    if (session_walls[i].M_id == id)
      {
        session_walls[i].M_derelict = 1;
        return;
      }
  return;
}

extern "C" void
session_move_wall (int id, int x, int y, int speed)
{
  for (size_t i = 0; i < session_walls.size (); ++i)
    if (session_walls[i].M_id == id)
      {
        session_walls[i].M_target_x = x;
        session_walls[i].M_target_y = y;
        session_walls[i].M_speed = speed;
        return;
      }
  return;
}

extern "C" void
session_move_wall_rel (int id, int x, int y, int speed)
{
  for (size_t i = 0; i < session_walls.size (); ++i)
    if (session_walls[i].M_id == id)
      {
        session_walls[i].M_target_x += x;
        session_walls[i].M_target_y += y;
        session_walls[i].M_speed = speed;
        return;
      }
  return;
}

extern "C" void
session_speed_wall (int id, int speed)
{
  for (size_t i = 0; i < session_walls.size (); ++i)
    {
      if (session_walls[i].M_id == id)
        {
          session_walls[i].M_speed = speed;
          return;
        }
    }
  return;
}

extern "C" int
session_get_wall_idx (int id)
{
  for (size_t i = 0; i < session_walls.size (); ++i)
    {
      if (session_walls[i].M_id == id)
        {
          return i;
        }
    }
  assert (("no such wall", 0));
  return 0;
}

extern "C" void
session_update (void)
{
  if (session_levelno == 24)
    l24_update ();

  if (session_levelno == 25)
    l25_update ();

  if (session_levelno != 24 && session_levelno != 25)
    smix_stop ();

  for (size_t i = 0; i < session_walls.size (); ++i)
    {
      if (fabs (session_walls[i].M_x - session_walls[i].M_target_x) < 2.f)
        session_walls[i].M_x = session_walls[i].M_target_x;

      if (fabs (session_walls[i].M_y - session_walls[i].M_target_y) < 2.f)
        session_walls[i].M_y = session_walls[i].M_target_y;

      Vector2 curpos{ session_walls[i].M_x, session_walls[i].M_y };
      Vector2 desrpos{ session_walls[i].M_target_x, session_walls[i].M_target_y };
      Vector2 delta = Vector2Subtract (desrpos, curpos);
      if (delta.x != 0.f || delta.y != 0.f)
        {
          delta = Vector2Normalize (delta);
          delta = Vector2Scale (delta, session_walls[i].M_speed);
          delta.x *= GetFrameTime ();
          delta.y *= GetFrameTime ();
          delta.x = fmin (fabs (delta.x), fabs (session_walls[i].M_target_x - session_walls[i].M_x));
          delta.y = fmin (fabs (delta.y), fabs (session_walls[i].M_target_y - session_walls[i].M_y));
          if (delta.x > 0)
            delta.x *= -1;
          if (delta.y > 0)
            delta.y *= -1;
          session_walls[i].M_x += delta.x;
          session_walls[i].M_y += delta.y;
        }
    }

  if (S_timer_enable && S_timer <= 0)
    {
      if (S_timer_cond == 1)
        {
          S_shownoinfo = 1;
          /* If we died */
          session_start ();
          S_shownoinfo = 0;
        }
      else if (S_timer_cond == 2)
        {
          /* If we won */
          session_reset ();
          if (session_switch_to_next)
            {
              levels (session_next_level);
              session_start ();
            }
          else
            {
              tmui_screen_host_pop ();
            }
        }
      S_timer_cond = 0;
      S_timer_enable = 0;
    }

  if (S_timer_enable)
    {
      S_timer -= GetFrameTime ();
    }

  if (IsKeyPressed (KEY_ESCAPE))
    {
      tmui_screen_host_push (mkdelegate (pause_menu),
                             mkdelegate (pause_menu));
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
          session_player.M_sy = -350.f;
          S_grounded = 0;
        }
    }

  session_player.M_dx = S_horizontal * session_player.M_speed * GetFrameTime ();
  session_player.M_dy = 0;

  if (IsKeyPressed (KEY_KP_ADD) || IsKeyPressed (KEY_BACKSLASH)
      || IsKeyPressed (KEY_E) || IsKeyPressed (KEY_ENTER)
      || IsMouseButtonPressed (MOUSE_BUTTON_LEFT))
    {
      if (S_horizontal != 0)
        {
          bullet b;

          b.M_x = session_player.M_x;
          b.M_y = session_player.M_y;
          b.M_sx = S_horizontal;

          session_bullets.push_back (b);
        }
    }

  S_grounded = 0;
  S_drag = 0;

  /* Checking if player is on the ground.  This is done by checking if any wall
     and area under player collides. */
  for (size_t i = 0; i < session_walls.size (); ++i)
    {
      Rectangle surf;
      Rectangle wall;

      surf.x = session_player.M_x - session_player.M_width / 2;
      surf.y = session_player.M_y + session_player.M_height;
      surf.width = session_player.M_width;
      surf.height = 4;

      wall.x = session_walls[i].M_x - session_walls[i].M_width / 2;
      wall.y = session_walls[i].M_y - session_walls[i].M_height / 2;
      wall.width = session_walls[i].M_width;
      wall.height = session_walls[i].M_height;

      if (CheckCollisionRecs (surf, wall))
        {
          if (!session_walls[i].M_slippery && !session_walls[i].M_derelict)
            S_drag = 1;
          S_grounded = true;
          break;
        }
    }

  if (S_grounded && S_drag)
    {
      session_player.M_sx /= powf (5000, GetFrameTime ());
    }

  for (size_t i = 0; i < S_triggers.size (); ++i)
    {
      Rectangle trigger;
      Rectangle player;

      trigger.x = S_triggers[i].M_x - S_triggers[i].M_width / 2;
      trigger.y = S_triggers[i].M_y - S_triggers[i].M_height / 2;
      trigger.width = S_triggers[i].M_width;
      trigger.height = S_triggers[i].M_height;

      player.x = session_player.M_x - 10;
      player.y = session_player.M_y - 10;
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
              smix_play_sfx (sound_win_sfx);
              S_timer = 0.3f;
              S_timer_enable = 1;
              break;
            case TYPE_TRIGGER_DEAD:
              session_kill_player ();
              break;
            }
        }
    }

  if (S_has_bonus)
    {
      Rectangle bonus;
      Rectangle player;

      player.x = session_player.M_x - 10;
      player.y = session_player.M_y - 10;
      player.width = 20;
      player.height = 20;

      bonus.x = S_bonus.M_x - 10;
      bonus.y = S_bonus.M_y - 10;
      bonus.width = 20;
      bonus.height = 20;

      if (CheckCollisionRecs (player, bonus))
        {
          S_has_bonus = 0;
          smix_play_sfx (sound_secret_sfx);
          level_select_secret |= S_note;
        }
    }

  for (size_t i = 0; i < session_bullets.size (); ++i)
    {
      session_bullets[i].M_x += session_bullets[i].M_sx * 500 * GetFrameTime ();

      int hit = 0;

      /* This loop performed quite well even in JS, so i don't care
         about it having O(n^2) time complexity or something. */
      for (size_t j = 0; j < session_walls.size (); ++j)
        {
          if (session_walls[j].M_derelict)
            continue;

          Vector2 bullet;
          Rectangle wall;
          bullet.x = session_bullets[i].M_x;
          bullet.y = session_bullets[i].M_y;

          wall.x = session_walls[j].M_x - session_walls[j].M_width / 2;
          wall.y = session_walls[j].M_y - session_walls[j].M_height / 2;
          wall.width = session_walls[j].M_width;
          wall.height = session_walls[j].M_height;

          if (!session_walls[j].M_skipsbullet && CheckCollisionPointRec (bullet, wall))
            {
              if (session_walls[j].M_breakable == 1)
                {
                  session_walls[j].M_derelict = 1;
                }

              if (!hit && session_walls[j].M_button)
                {
                  session_speed_wall (1, 400);
                  session_walls[j].M_texture = 5;
                }

              if (!hit && !session_walls[j].M_nobj && !session_nobj)
                {
                  /* Weird calculations for bullet jumping */
                  float x = session_player.M_x - session_bullets[i].M_x;
                  float y = session_player.M_y - session_bullets[i].M_y;
                  float distsqr = x * x + y * y;
                  float norm = (2750.f / (1.f + distsqr)) / 10.f;

                  if (x * x + y * y <= 2750.f)
                    {
                      if (session_bullets[i].M_x < session_player.M_x)
                        {
                          session_player.M_sx += 220.f * norm;
                        }
                      else if (session_bullets[i].M_x > session_player.M_x)
                        {
                          session_player.M_sx += -220.f * norm;
                        }
                    }
                  hit = 1;
                }

              std::iter_swap (session_bullets.begin () + i, session_bullets.end () - 1);
              session_bullets.resize (session_bullets.size () - 1);

              break;
            }
        }
    }

  /* Gravity. */
  session_player.M_sy += 600.f * GetFrameTime ();

  /* Applying speed */
  session_player.M_dx += session_player.M_sx * GetFrameTime ();

  session_player.M_dy += session_player.M_sy * GetFrameTime ();

  /* Checking if player and wall will intersect on the next frame.  This is
     the easiest collision system that i know, and also the jankiest. */
  for (size_t i = 0; i < session_walls.size (); ++i)
    {
      if (session_walls[i].M_derelict)
        {
          continue;
        }

      float colx = 0.f;
      float coly = 0.f;

      collision_system_ULTRA (session_walls[i].M_x, session_walls[i].M_y,
                              session_walls[i].M_width, session_walls[i].M_height,
                              session_player.M_x, session_player.M_y, 20, 20,
                              session_player.M_dx, session_player.M_dy, &colx, &coly);

      if (colx != 0.f)
        {
          session_player.M_x += colx;
          session_player.M_sx = 0;
        }

      if (coly != 0.f)
        {
          session_player.M_y += coly;
          session_player.M_sy = 0;
        }
    }

  /* Very cheesy, but seems to work._. */
  if (session_player.M_dy == 0)
    session_player.M_sy = 0;

  session_player.M_x += session_player.M_dx;
  session_player.M_dx = 0;

  session_player.M_y += session_player.M_dy;
  session_player.M_dy = 0;


}

extern "C" void
session_setnote (int note)
{
  S_note = note;
}

extern "C" void
session (void)
{
  switch (sit)
    {
    case SITINIT:
      return session_init ();
    case SITUPDATE:
      return session_update ();
    case SITDRAW:
      return session_draw ();
    }
}

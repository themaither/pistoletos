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

extern "C" Texture2D bg0_texture;
extern "C" Texture2D bg1_texture;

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

static int S_win_sfx;
static int S_death_sfx;
static int S_secret_sfx;

extern unsigned char assets_tile1_png[];
extern int assets_tile1_png_len;
extern unsigned char assets_tile2_png[];
extern int assets_tile2_png_len;
extern unsigned char assets_tile3_png[];
extern int assets_tile3_png_len;
extern unsigned char assets_tile4_png[];
extern int assets_tile4_png_len;
extern unsigned char assets_tile5_png[];
extern int assets_tile5_png_len;
extern unsigned char assets_tile6_png[];
extern int assets_tile6_png_len;
extern unsigned char assets_tile7_png[];
extern int assets_tile7_png_len;
extern unsigned char assets_tile8_png[];
extern int assets_tile8_png_len;
extern unsigned char assets_player_png[];
extern int assets_player_png_len;
extern unsigned char assets_pickup_png[];
extern int assets_pickup_png_len;

static Texture2D S_tile1_texture;
static Texture2D S_tile2_texture;
static Texture2D S_tile3_texture;
static Texture2D S_tile4_texture;
static Texture2D S_tile5_texture;
static Texture2D S_tile6_texture;
static Texture2D S_tile7_texture;
static Texture2D S_tile8_texture;
static Texture2D S_pickup_texture;
static Texture2D S_player_texture;

int session_switch_to_next = 0;
int session_next_level = 0;
int session_levelno = 0;

float session_offset_x = 0;
float session_offset_y = 0;
int session_enable_camera = 0;
int session_nobj = 0;

static int
style ()
{
  if (session_levelno >= 16 && session_levelno < 21)
    return 1;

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

static Texture2D
LoadTextureFromMemory (unsigned char *data, int length)
{
  Image image = LoadImageFromMemory (".png", data, length);
  Texture2D texture = LoadTextureFromImage (image);
  UnloadImage (image);
  return texture;
}

static player S_player;

static std::vector<wall> S_walls;
static std::vector<bullet> S_bullets;
static std::vector<trigger> S_triggers;

static bonus S_bonus;
static int S_has_bonus;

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
  S_player.M_x = level.M_player.M_x;
  S_player.M_y = level.M_player.M_y;
  S_player.M_sx = 0;
  S_player.M_sy = 0;

  S_walls = level.M_walls;
  S_triggers = level.M_triggers;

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
}

extern "C" void
session_reset ()
{
  S_done = 0;
  S_walls.clear ();
  S_bullets.clear ();
  S_triggers.clear ();
}

static void
pause_menu_update (void)
{
  ui8_begin_host ();
  ui8_update (S_pause_ui, 0, 0, 640, 400);
  ui8_host ();
  if (IsKeyPressed (KEY_ESCAPE))
    {
      tmui_screen_host_pop ();
    }
}

extern "C" void session_draw (void);

static void
pause_menu_draw (void)
{
  session_draw ();
  DrawRectangle (0, 0, 640, 400, { 0, 0, 0, 127 });
  ui8_begin_host ();
  ui8_draw (S_pause_ui, 0, 0, 640, 400);
  ui8_host ();
}

static void
pause_resume (void)
{
  tmui_screen_host_pop ();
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
  tmui_screen_host_pop ();
  session_reset ();
  tmui_screen_host_pop ();
}

extern unsigned char assets_win_cue_wav[];
extern int assets_win_cue_wav_len;
extern unsigned char assets_death_cue_wav[];
extern int assets_death_cue_wav_len;
extern unsigned char assets_secret_cue_wav[];
extern int assets_secret_cue_wav_len;

extern "C" void session_cli (void);
extern "C" void level_cli (void);

extern "C" void
session_init ()
{
  clibus_doc ("Current session commands");
  clibus_usage ("session (...)");
  clibus_push ("session", session_cli);

  clibus_doc ("Level commands");
  clibus_usage ("level (...)");
  clibus_push ("level", level_cli);

  S_win_sfx = smix_open_wav (assets_win_cue_wav, assets_win_cue_wav_len);
  S_death_sfx = smix_open_wav (assets_death_cue_wav, assets_death_cue_wav_len);
  S_secret_sfx
      = smix_open_wav (assets_secret_cue_wav, assets_secret_cue_wav_len);

  S_tile1_texture
      = LoadTextureFromMemory (assets_tile1_png, assets_tile1_png_len);
  S_tile2_texture
      = LoadTextureFromMemory (assets_tile2_png, assets_tile2_png_len);
  S_tile3_texture
      = LoadTextureFromMemory (assets_tile3_png, assets_tile3_png_len);
  S_tile4_texture
      = LoadTextureFromMemory (assets_tile4_png, assets_tile4_png_len);
  S_tile5_texture
      = LoadTextureFromMemory (assets_tile5_png, assets_tile5_png_len);
  S_tile6_texture
      = LoadTextureFromMemory (assets_tile6_png, assets_tile6_png_len);
  S_tile7_texture
      = LoadTextureFromMemory (assets_tile7_png, assets_tile7_png_len);
  S_tile8_texture
      = LoadTextureFromMemory (assets_tile8_png, assets_tile8_png_len);
  S_player_texture
      = LoadTextureFromMemory (assets_player_png, assets_player_png_len);
  S_pickup_texture
      = LoadTextureFromMemory (assets_pickup_png, assets_pickup_png_len);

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
      session_offset_x = -flerpf (-session_offset_x, S_player.M_x - 320, 0.85);
      session_offset_y = -flerpf (-session_offset_y, S_player.M_y - 200, 0.85);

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

  if (style () == 1)
    {
      DrawTexture (bg1_texture, 0, 0, WHITE);
    }
  else
    {
      DrawTexture (bg0_texture, 0, 0, WHITE);
    }

  static int S_last_horiz = 1;

  if (S_horizontal != 0)
    S_last_horiz = S_horizontal;

  if (S_last_horiz > 0)
    {
      if (!S_grounded)
        {
          DrawTexturePro (S_player_texture, { 0, 100, 20, 20 },
                          { S_player.M_x - 10 + session_offset_x,
                            S_player.M_y - 10 + session_offset_y, 20, 20 },
                          { 0, 0 }, 0.f, WHITE);
        }
      else if (S_horizontal == 0)
        {
          DrawTexturePro (S_player_texture, { 0, 60, 20, 20 },
                          { S_player.M_x - 10 + session_offset_x,
                            S_player.M_y - 10 + session_offset_y, 20, 20 },
                          { 0, 0 }, 0.f, WHITE);
        }
      else
        {
          if (fmod (GetTime (), .2f) < .1f)
            DrawTexturePro (S_player_texture, { 0, 140, 20, 20 },
                            { S_player.M_x - 10 + session_offset_x,
                              S_player.M_y - 10 + session_offset_y, 20, 20 },
                            { 0, 0 }, 0.f, WHITE);
          else
            DrawTexturePro (S_player_texture, { 0, 60, 20, 20 },
                            { S_player.M_x - 10 + session_offset_x,
                              S_player.M_y - 10 + session_offset_y, 20, 20 },
                            { 0, 0 }, 0.f, WHITE);
        }
    }
  else
    {
      if (!S_grounded)
        {
          DrawTexturePro (S_player_texture, { 0, 80, 20, 20 },
                          { S_player.M_x + session_offset_x - 10,
                            S_player.M_y + session_offset_y - 10, 20, 20 },
                          { 0, 0 }, 0.f, WHITE);
        }
      else if (S_horizontal == 0)
        {
          DrawTexturePro (S_player_texture, { 0, 40, 20, 20 },
                          { S_player.M_x + session_offset_x - 10,
                            S_player.M_y + session_offset_y - 10, 20, 20 },
                          { 0, 0 }, 0.f, WHITE);
        }
      else
        {
          if (fmod (GetTime (), .2f) < .1f)
            DrawTexturePro (S_player_texture, { 0, 120, 20, 20 },
                            { S_player.M_x + session_offset_x - 10,
                              S_player.M_y + session_offset_y - 10, 20, 20 },
                            { 0, 0 }, 0.f, WHITE);
          else
            DrawTexturePro (S_player_texture, { 0, 40, 20, 20 },
                            { S_player.M_x + session_offset_x - 10,
                              S_player.M_y + session_offset_y - 10, 20, 20 },
                            { 0, 0 }, 0.f, WHITE);
        }
    }

  for (size_t i = 0; i < S_walls.size (); ++i)
    {
      if (S_walls[i].M_derelict)
        continue;

      Texture2D texture;
      switch (S_walls[i].M_texture)
        {
        case 0:
          if (style () == 1)
            {
              texture = S_tile8_texture;
            }
          else
            {
              texture = S_tile1_texture;
            }
          break;
        case 1:
          texture = S_tile2_texture;
          break;
        case 2:
          texture = S_tile3_texture;
          break;
        case 3:
          texture = S_tile4_texture;
          break;
        case 4:
          texture = S_tile5_texture;
          break;
        case 5:
          texture = S_tile6_texture;
          break;
        case 6:
          texture = S_tile7_texture;
          break;
        }

      DrawTextureTiled (
          texture,
          S_walls[i].M_x + session_offset_x - S_walls[i].M_width / 2.f,
          S_walls[i].M_y + session_offset_y - S_walls[i].M_height / 2.f,
          S_walls[i].M_width, S_walls[i].M_height);
    }

  for (size_t i = 0; i < S_bullets.size (); ++i)
    {
      DrawRectangle (S_bullets[i].M_x + session_offset_x - 2.5f,
                     S_bullets[i].M_y + session_offset_y - 2.5f, 5.f, 5.f,
                     YELLOW);
    }

  if (S_has_bonus)
    {
      DrawTexture (S_pickup_texture,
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
  for (size_t i = 0; i < S_walls.size (); ++i)
    if (S_walls[i].M_id == id)
      {
        S_walls[i].M_derelict = 1;
        return;
      }
  return;
}

extern "C" void
session_move_wall (int id, int x, int y, int speed)
{
  for (size_t i = 0; i < S_walls.size (); ++i)
    if (S_walls[i].M_id == id)
      {
        S_walls[i].M_target_x = x;
        S_walls[i].M_target_y = y;
        S_walls[i].M_speed = speed;
        return;
      }
  return;
}

extern "C" void
session_speed_wall (int id, int speed)
{
  for (size_t i = 0; i < S_walls.size (); ++i)
    {
      if (S_walls[i].M_id == id)
        {
          S_walls[i].M_speed = speed;
          return;
        }
    }
  return;
}

extern "C" void
session_update (void)
{
  smix_stop ();

  for (size_t i = 0; i < S_walls.size (); ++i)
    {
      if (fabs (S_walls[i].M_x - S_walls[i].M_target_x) < 2.f)
        S_walls[i].M_x = S_walls[i].M_target_x;

      if (fabs (S_walls[i].M_y - S_walls[i].M_target_y) < 2.f)
        S_walls[i].M_y = S_walls[i].M_target_y;

      Vector2 curpos{ S_walls[i].M_x, S_walls[i].M_y };
      Vector2 desrpos{ S_walls[i].M_target_x, S_walls[i].M_target_y };
      Vector2 delta = Vector2Subtract (desrpos, curpos);
      if (delta.x != 0.f || delta.y != 0.f)
        {
          delta = Vector2Normalize (delta);
          delta = Vector2Scale (delta, S_walls[i].M_speed);
          delta.x = fmin (fabs (delta.x), fabs (S_walls[i].M_target_x - S_walls[i].M_x));
          delta.y = fmin (fabs (delta.y), fabs (S_walls[i].M_target_y - S_walls[i].M_y));
          if (delta.x > 0)
            delta.x *= -1;
          if (delta.y > 0)
            delta.y *= -1;
          S_walls[i].M_x += delta.x * GetFrameTime ();
          S_walls[i].M_y += delta.y * GetFrameTime ();
        }
    }

  if (S_timer_enable && S_timer <= 0)
    {
      if (S_timer_cond == 1)
        {
          /* If we died */
          session_start ();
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
      tmui_screen_host_push (mkdelegate (pause_menu_update),
                             mkdelegate (pause_menu_draw));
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
          if (!S_walls[i].M_slippery && !S_walls[i].M_derelict)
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
              smix_play_sfx (S_win_sfx);
              S_timer = 0.3f;
              S_timer_enable = 1;
              break;
            case TYPE_TRIGGER_DEAD:
              if (S_timer_cond != 0)
                break;
              S_timer_cond = 1;
              smix_play_sfx (S_death_sfx);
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
          smix_play_sfx (S_secret_sfx);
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
          if (S_walls[j].M_derelict)
            continue;

          Vector2 bullet;
          Rectangle wall;
          bullet.x = S_bullets[i].M_x;
          bullet.y = S_bullets[i].M_y;

          wall.x = S_walls[j].M_x - S_walls[j].M_width / 2;
          wall.y = S_walls[j].M_y - S_walls[j].M_height / 2;
          wall.width = S_walls[j].M_width;
          wall.height = S_walls[j].M_height;

          if (!S_walls[j].M_skipsbullet && CheckCollisionPointRec (bullet, wall))
            {
              if (S_walls[j].M_breakable == 1)
                {
                  S_walls[j].M_derelict = 1;
                }

              if (!hit && S_walls[j].M_button)
                {
                  session_speed_wall (1, 400);
                  S_walls[j].M_texture = 5;
                }

              if (!hit && !S_walls[j].M_nobj && !session_nobj)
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
      if (S_walls[i].M_derelict)
        {
          continue;
        }

      float colx = 0.f;
      float coly = 0.f;

      collision_system_ULTRA (S_walls[i].M_x, S_walls[i].M_y,
                              S_walls[i].M_width, S_walls[i].M_height,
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
}

extern "C" void
session_setnote (int note)
{
  S_note = note;
}

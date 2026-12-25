#include <config.h>

#include "session.h"

#include <tmlib.h>
#include <level.hh>
#include <raylib.h>
#include <math.h>
#include <smix.h>
#include <ui8.h>
#include <tmuilib.h>
#include <entt/entt.hpp>

/* TODO: fix this shit */
/* TODO: fix this shit */
/* TODO: fix this shit */
/* TODO: fix this shit */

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

extern "C" int session_get_wall_idx (int id);
extern "C" Texture2D greennose_texture;
extern "C" Texture2D greennose2_texture;
extern "C" Texture2D bg5_texture;
extern "C" Texture2D tree_texture;
extern "C" Texture2D contraption_texture;
extern "C" Texture2D contraption2_texture;
extern "C" Texture2D explosion1_texture;
extern "C" Texture2D explosion2_texture;
extern "C" Texture2D fire_texture;
extern "C" Texture2D lights1_texture;
extern "C" Texture2D lights2_texture;
extern "C" int sound_explosion;
extern "C" int sound_roll;
extern "C" int sound_launch;

extern player session_player;
extern int sound_greennose_theme;

static int S_bossx = 0;
static int S_bossy = 0;
static int S_n0 = 0;
static int S_n1 = 0;
static int S_gamecond = 0;

static void
info (void)
{
  static int S_info;
  if (sit == SITINIT)
    {
      ui8_begin_stack ();
      ui8_text ("Greennose was defeated!");
      ui8_text ("We are grateful for your service.");
      ui8_text ("You may wander around and then quit from pause menu.");
      ui8_text ("Yea");
      ui8_button (mkdelegate (tmui_screen_host_pop));
      ui8_stack ();
      ui8_text ("Good news!");
      ui8_my_window ();
      ui8_center ();
      S_info = ui8_hold ();
    }

  if (sit == SITUPDATE)
    smix_play (sound_roll);

  if (sit == SITDRAW)
    session ();

  ui8_begin_host ();
  ui8 (S_info, 0, 0, 640, 400);
  ui8_host ();
}

struct snowball {
  float M_x = 0.f;
  float M_y = 0.f;
  float M_sx = 0.f;
  float M_sy = 0.f;
  int M_active = 0;
};

static int S_sta = 0;
static float S_timer = 0.f;
static int S_sco = 0;
static int S_ax_sta = 0;

static const int S_maxbosshp = 50;
static int S_bosshp = 0;
static float S_animtime = 0.f;
static float S_animtime2 = 0.f;
static float S_animtime3 = 0.f;
static float S_animtime4 = 0.f;
static float S_time2death = 80.f;
static float S_time2win = 10.f;

enum {
  SNOWBALLS_COUNT = 60
};

static snowball S_snowballs[SNOWBALLS_COUNT];

static Rectangle
rect2Rect (float x1, float y1, float width1, float height1)
{
  Rectangle trigger;

  trigger.x = x1 - width1 / 2.f;
  trigger.y = y1 - height1 / 2.f;
  trigger.width = width1;
  trigger.height = height1;

  return trigger;
}

static void
drawbg (void)
{
  Texture2D contrt;
  Color c;
  if (sit == SITDRAW)
    {
      if (fmod (GetTime (), 2) < 1.f)
        {
          contrt = contraption_texture;
        }
      else
        {
          contrt = contraption2_texture;
        }
      DrawTexture (bg5_texture, 0, 0, WHITE);
      c = WHITE;
      c.r = 80;
      c.g = 80;
      c.b = 80;
    }

  if (S_animtime * 3 < 90)
    {
      if (sit == SITUPDATE)
        S_animtime += GetFrameTime ();

      if (sit == SITDRAW)
        {
          DrawTexturePro (contrt, {0, 0, 98, 101}, {308, 258, 98, 101}, {-5, 136}, -S_animtime * 3 + 90, WHITE);
          DrawTexturePro (tree_texture, {0, 0, 51, 102}, {308, 258, 51, 102}, {25, 142}, -S_animtime * 3 + 90, WHITE);
        }
    }
  else
    {
      if (S_animtime2 < 10.f)
        {
          if (sit == SITUPDATE)
            S_animtime2 += GetFrameTime ();
        }
      else
        {
          if (sit == SITDRAW)
            {
              // TODO: sucks
              char *t = strdupf ("%d", (int)(S_time2death));
              DrawText (t, 194, 125, 30, RED);
              free (t);
            }
        }

      if (sit == SITDRAW)
        {
          DrawTexturePro (contrt, {0, 0, 98, 101}, {308 + S_animtime2 * 6, 258, 98, 101}, {-5, 136}, 0, WHITE);
          DrawTexturePro (tree_texture, {0, 0, 51, 102}, {308, 258, 51, 102}, {25, 142}, 0, WHITE);
        }
    }

  if (sit == SITDRAW)
    DrawRectangle (0, 215, 640, 400, c);
}

static void
drawbg_dead (void)
{
  if (sit == SITUPDATE)
    S_animtime4 += GetFrameTime ();

  if (sit == SITUPDATE && S_animtime4 > 5.f)
    session_kill_player ();

  if (sit == SITDRAW)
    {
      DrawTexture (bg5_texture, 0, 0, WHITE);
      Color c;
      c = WHITE;
      c.r = 80;
      c.g = 80;
      c.b = 80;
      DrawTexturePro (contraption_texture, {0, 0, 98, 101}, {308 + 60, 258, 98, 101}, {-5, 136}, 0, WHITE);
      DrawTexturePro (tree_texture, {0, 0, 51, 102}, {308, 258 - S_animtime4 * 120, 51, 102}, {25, 142}, 0, WHITE);
      DrawTexture (fire_texture, 308 - 58, 258 - S_animtime4 * 120 - 40, WHITE);
      DrawRectangle (0, 215, 640, 400, c);
    }
}

static void
drawbg_win (void)
{
  if (sit == SITDRAW)
    {
      DrawTexture (bg5_texture, 0, 0, WHITE);
    }

  if (sit == SITUPDATE)
    S_time2win -= GetFrameTime ();

  if (sit == SITDRAW)
    {
      if (S_time2win > 0.f)
        {
          // TODO: sucks
          char *t = strdupf ("%d", (int)(S_time2win));
          DrawText (t, 194, 125, 30, RED);
          free (t);
        }
    }

  if (sit == SITDRAW)
    {
      DrawTexturePro (contraption_texture, { 0, 0, 98, 101 },
                      { 308 + 60, 258, 98, 101 }, { -5, 136 }, 0,
                      WHITE);
      DrawTexturePro (tree_texture, { 0, 0, 51, 102 }, { 308, 258, 51, 102 },
                      { 25, 142 }, 0, WHITE);
    }

  if (sit == SITDRAW)
    {
      Color c;
      c = WHITE;
      c.r = 80;
      c.g = 80;
      c.b = 80;
      DrawRectangle (0, 215, 640, 400, c);

      if (-S_time2win > 1.f)
        {
          Texture2D lights;
          if (fmod (GetTime (), 2) < 1.f)
            {
              lights = lights1_texture;
            }
          else
            {
              lights = lights2_texture;
            }
          DrawTexture (lights, 0, 0, WHITE);
        }

      if (-S_time2win > 1.f && -S_time2win < 3.f)
        {
          Color c = WHITE;
          c.a = 255 - (255 * (-(S_time2win + 1.f) / 2.f) - 1.f);
          DrawRectangle (0, 0, 640, 400, c);
        }
    }

  static int S_sow;
  if (sit == SITINIT)
    S_sow = 0;

  if (sit == SITUPDATE)
    {
      if (-S_time2win > 5.f)
        {
          smix_play (sound_roll);
        }

      if (-S_time2win > 12.5f && !S_sow)
        {
          tmui_screen_host_push (mkdelegate (info), mkdelegate (info));
          S_sow = 1;
        }
    }
}

static float S_vel = 250.f;

static void
shoot3 (int i, int x, int y)
{
  S_snowballs[i + 0].M_x = x;
  S_snowballs[i + 0].M_y = y;
  S_snowballs[i + 0].M_sx = 0.f;
  S_snowballs[i + 0].M_sy = S_vel;
  S_snowballs[i + 0].M_active = 1;

  S_snowballs[i + 1].M_x = x + 20;
  S_snowballs[i + 1].M_y = y;
  S_snowballs[i + 1].M_sx = 40.f;
  S_snowballs[i + 1].M_sy = S_vel;
  S_snowballs[i + 1].M_active = 1;

  S_snowballs[i + 2].M_x = x - 20;
  S_snowballs[i + 2].M_y = y;
  S_snowballs[i + 2].M_sx = -40.f;
  S_snowballs[i + 2].M_sy = S_vel;
  S_snowballs[i + 2].M_active = 1;
}

static void
shoot5 (int i, int x, int y)
{
  shoot3 (i, x, y);

  S_snowballs[i + 3].M_x = x - 40;
  S_snowballs[i + 3].M_y = y;
  S_snowballs[i + 3].M_sx = -80.f;
  S_snowballs[i + 3].M_sy = S_vel;
  S_snowballs[i + 3].M_active = 1;

  S_snowballs[i + 4].M_x = x + 40;
  S_snowballs[i + 4].M_y = y;
  S_snowballs[i + 4].M_sx = 80.f;
  S_snowballs[i + 4].M_sy = S_vel;
  S_snowballs[i + 4].M_active = 1;
}


static void
shoot4 (int i, int x, int y)
{
  S_snowballs[i + 0].M_x = x + 10;
  S_snowballs[i + 0].M_y = y;
  S_snowballs[i + 0].M_sx = 20.f;
  S_snowballs[i + 0].M_sy = S_vel;
  S_snowballs[i + 0].M_active = 1;

  S_snowballs[i + 1].M_x = x - 10;
  S_snowballs[i + 1].M_y = y;
  S_snowballs[i + 1].M_sx = -20.f;
  S_snowballs[i + 1].M_sy = S_vel;
  S_snowballs[i + 1].M_active = 1;

  S_snowballs[i + 2].M_x = x + 30;
  S_snowballs[i + 2].M_y = y;
  S_snowballs[i + 2].M_sx = 60.f;
  S_snowballs[i + 2].M_sy = S_vel;
  S_snowballs[i + 2].M_active = 1;

  S_snowballs[i + 3].M_x = x - 30;
  S_snowballs[i + 3].M_y = y;
  S_snowballs[i + 3].M_sx = -60.f;
  S_snowballs[i + 3].M_sy = S_vel;
  S_snowballs[i + 3].M_active = 1;
}

static void
shoot54_pro (int i, int x, int y)
{
  shoot5 (i, x, y);
  S_vel = 190.f;
  shoot4 (i + 5, x, y);
  S_vel = 250.f;
}

static void
shoothp (int i, int x, int y)
{
  if (S_bosshp > 40)
    return shoot3 (i, x, y);

  if (S_bosshp > 20)
    return shoot5 (i, x, y);

  if (S_bosshp > 0)
    return shoot54_pro (i, x, y);
}

static void
shoothp2 (int i, int x, int y)
{
  if (S_bosshp > 40)
    return;

  if (S_bosshp > 20)
    return shoot3 (i, x, y);

  if (S_bosshp > 0)
    return shoot54_pro (i, x, y);
}


extern entt::registry session_registry;
decltype (session_registry.view<bullet, position> ().each ()) session_bullets (void);

static void
sled_update (float x, float y, float width, float height)
{
  Rectangle player = rect2Rect (session_player.M_x,
                                session_player.M_y,
                                20, 20);

  Rectangle sled = Rectangle{ x, y, width, height };

  if (CheckCollisionRecs (player, sled))
    {
      session_kill_player ();
    }

  for (auto &&[bullet_entity, bullet, bulletpos] : session_bullets ())
    {
      Rectangle bullet_rect = rect2Rect (bulletpos.M_x,
                                         bulletpos.M_y,
                                         10, 10);

      if (CheckCollisionRecs (bullet_rect, sled))
        {
          session_registry.erase<struct bullet> (bullet_entity);
          --S_bosshp;
        }
    }
}

#include "bits/l25l/snowball_attack.hh"
#include "bits/l25l/land.hh"

extern "C"
{

void
l25_start (void)
{
  S_ax_sta = 0;
  S_sta = 0;
  S_sco = 0;
  S_timer = 0.f;
  S_bosshp = S_maxbosshp;
  S_gamecond = 0;
  S_animtime = 0.f;
  S_animtime2 = 0.f;
  S_animtime3 = 0.f;
  S_animtime4 = 0.f;
  S_time2death = 80.f;
  S_time2win = 10.f;
  S_n0 = 0;
  S_n1 = 0;
  int bsit = sit;
  sit = SITINIT;
  info ();
  sit = bsit;
  for (size_t i = 0; i < SNOWBALLS_COUNT; ++i)
    {
      S_snowballs[i].M_active = 0;
    }
}

static void
l25_fight (void)
{
  if (S_time2death > 0)
  S_time2death -= GetFrameTime ();

  if (S_time2death <= 10 && !S_n1)
    {
      S_n1 = 1;
      smix_play_sfx (sound_launch);
    }

  if (S_time2death <= 0)
    S_gamecond = 2;
  smix_play (sound_greennose_theme);
  for (size_t i = 0; i < SNOWBALLS_COUNT; ++i)
    {
      if (S_snowballs[i].M_active)
        {
          S_snowballs[i].M_x += S_snowballs[i].M_sx * GetFrameTime ();
          S_snowballs[i].M_y += S_snowballs[i].M_sy * GetFrameTime ();

          Rectangle player = rect2Rect (session_player.M_x,
                                        session_player.M_y,
                                        14, 14);

          Rectangle snowball = rect2Rect (S_snowballs[i].M_x,
                                          S_snowballs[i].M_y,
                                          9, 9);

          if (CheckCollisionRecs (player, snowball))
            {
              session_kill_player ();
            }

          if (S_snowballs[i].M_y > 500)
            S_snowballs[i].M_active = 0;
        }
    }

  S_timer += GetFrameTime ();

  if (S_sta == 0)
    {
      if (S_timer >= 1.f)
        {
          S_timer = 0;
          ++S_sta;
        }
    }

  if (S_sta == 1)
    {
      snowball_attack_rl_update ();
    }

  if (S_sta == 2)
    {
      sled_land_right_update ();
    }

  if (S_sta == 3)
    {
      snowball_attack_lr_update ();
    }

  if (S_sta == 4)
    {
      sled_land_left_update ();
    }

  if (S_sta == 5)
    S_sta = 1;
}

void
l25_update (void)
{
  if (S_gamecond == 0)
    drawbg ();

  if (S_gamecond == 1)
    drawbg_win ();

  if (S_gamecond == 2)
    drawbg_dead ();

  if (S_bosshp > 0 && S_time2death > 0)
    {
      l25_fight ();
      return;
    }

  if (-S_time2win < 5.f)
  smix_stop ();
  if (S_bosshp > 0)
    {

    }
  else
    {
      S_gamecond = 1;
      S_animtime3 += GetFrameTime ();
    }
}

void
l25_draw (void)
{
  if (S_gamecond == 0)
    drawbg ();

  if (S_gamecond == 1)
    drawbg_win ();

  if (S_gamecond == 2)
    drawbg_dead ();

  if (S_bosshp > 0 && S_time2death > 0)
    {
      for (size_t i = 0; i < SNOWBALLS_COUNT; ++i)
        {
          if (S_snowballs[i].M_active)
            {
              DrawRectangle (S_snowballs[i].M_x - 10, S_snowballs[i].M_y - 10, 20, 20, WHITE);
            }
        }

      if (S_sta == 1)
        {
          snowball_attack_rl_draw ();
        }

      if (S_sta == 2)
        {
          sled_land_right_draw ();
        }

      if (S_sta == 3)
        {
          snowball_attack_lr_draw ();
        }

      if (S_sta == 4)
        {
          sled_land_left_draw ();
        }

      DrawText ("Boss:", 10, 10, 30, WHITE);
      DrawRectangle (100, 10, (640 - 120) * S_bosshp / S_maxbosshp, 30, RED);
    }
  else if (S_time2death > 0)
    {
      if (S_n0 == 0)
        {
          smix_play_sfx (sound_explosion);
          ++S_n0;
        }
      if (S_animtime3 <= 0.5f)
        {
          Texture2D ext;
          if (fmod (GetTime (), 0.2f) < 0.1f)
            ext = explosion1_texture;
          else
            ext = explosion2_texture;

          DrawTexture (ext, S_bossx, S_bossy, WHITE);
        }
    }

}

} /* extern "C" */

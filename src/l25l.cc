#include <config.h>

#include "session.h"

#include <tmlib.h>
#include <level.hh>
#include <raylib.h>

static Rectangle
rect2Rect (int x1, int y1, int width1, int height1)
{
  Rectangle trigger;

  trigger.x = x1 - width1 / 2;
  trigger.y = y1 - height1 / 2;
  trigger.width = width1;
  trigger.height = height1;

  return trigger;
}

extern player session_player;
extern std::vector<wall> session_walls;

static int S_sta = 0;
static float S_timer = 0.f;
static int S_sco = 0;

extern "C" int session_get_wall_idx (int id);

struct snowball {
  float M_x = 0.f;
  float M_y = 0.f;
  float M_sx = 0.f;
  float M_sy = 0.f;
  int M_active = 0;
};

static snowball S_snowballs[50];

extern "C"
{

void
l25_start (void)
{
  S_sco = 0;
  S_sta = 0;
  S_timer = 0.f;
  for (size_t i = 0; i < 50; ++i)
    {
      S_snowballs[i].M_active = 0;
    }
}

static void
shoot3 (int i, int x, int y)
{
  S_snowballs[i + 0].M_x = x;
  S_snowballs[i + 0].M_y = y;
  S_snowballs[i + 0].M_sx = 0.f;
  S_snowballs[i + 0].M_sy = 250.f;
  S_snowballs[i + 0].M_active = 1;

  S_snowballs[i + 1].M_x = x + 20;
  S_snowballs[i + 1].M_y = y;
  S_snowballs[i + 1].M_sx = 40.f;
  S_snowballs[i + 1].M_sy = 250.f;
  S_snowballs[i + 1].M_active = 1;

  S_snowballs[i + 2].M_x = x - 20;
  S_snowballs[i + 2].M_y = y;
  S_snowballs[i + 2].M_sx = -40.f;
  S_snowballs[i + 2].M_sy = 250.f;
  S_snowballs[i + 2].M_active = 1;
}

void
snowball_attack_pre_right_update (void)
{
  S_timer += GetFrameTime ();
  if (S_timer >= 2.f)
    {
      S_timer = 0;
      ++S_sta;
    }
}

void
snowball_attack_pre_right_draw (void)
{
  DrawRectangle (-80 + S_timer * 400, 20 + S_timer * 10, 60, 20, BLACK);
}

void
snowball_attack_right_update (void)
{
  S_timer += GetFrameTime ();
  if (S_sco == 0 && S_timer > 0.5f)
    {
      ++S_sco;
      shoot3 (0, 500, 80);
    }

  if (S_sco == 1 && S_timer > 1.0f)
    {
      ++S_sco;
      shoot3 (3, 320, 120);
    }

  if (S_timer > 2.5f)
    {
      S_timer = 0;
      S_sco = 0;
      ++S_sta;
    }
}

void
snowball_attack_right_draw (void)
{
  DrawRectangle (640 - S_timer * 400, 20 + S_timer * 10, 300, 80, BLACK);
}

void
snowball_attack_left_update (void)
{
  S_timer += GetFrameTime ();
  if (S_sco == 0 && S_timer > 0.5f)
    {
      ++S_sco;
      shoot3 (0, 140, 80);
    }

  if (S_sco == 1 && S_timer > 1.0f)
    {
      ++S_sco;
      shoot3 (3, 320, 120);
    }

  if (S_timer > 2.5f)
    {
      S_timer = 0;
      S_sco = 0;
      ++S_sta;
    }
}

void
snowball_attack_left_draw (void)
{
  DrawRectangle (-300 + S_timer * 400, 20 + S_timer * 10, 300, 80, BLACK);
}

void
l25_update (void)
{
  for (size_t i = 0; i < 50; ++i)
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
                                          10, 10);

          if (CheckCollisionRecs (player, snowball))
            {
              session_kill_player ();
            }

          if (S_snowballs[i].M_y > 500)
            S_snowballs[i].M_active = 0;
        }
    }

  if (S_sta == 0)
    {
      S_timer += GetFrameTime ();
      if (S_timer >= 1.f)
        {
          S_timer = 0;
          ++S_sta;
        }
    }

  if (S_sta == 1)
    {
      snowball_attack_pre_right_update ();
    }

  if (S_sta == 2)
    {
      snowball_attack_right_update ();
    }

  if (S_sta == 3)
    {
      snowball_attack_left_update ();
    }
}

void
l25_draw (void)
{
  ClearBackground (DARKBLUE);

  for (size_t i = 0; i < 50; ++i)
    {
      if (S_snowballs[i].M_active)
        {
          DrawRectangle (S_snowballs[i].M_x - 10, S_snowballs[i].M_y - 10, 20, 20, WHITE);
        }
    }

  if (S_sta == 1)
    {
      snowball_attack_pre_right_draw ();
    }

  if (S_sta == 2)
    {
      snowball_attack_right_draw ();
    }

  if (S_sta == 3)
    {
      snowball_attack_left_draw ();
    }
}

} /* extern "C" */

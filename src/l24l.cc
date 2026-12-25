#include <config.h>

#include "session.h"

#include <tmlib.h>
#include <level.hh>
#include <raylib.h>
#include <smix.h>

/* TODO: fix this shit */
/* TODO: fix this shit */
/* TODO: fix this shit */
/* TODO: fix this shit */

extern player session_player;
extern struct wall &session_get_wall_direct (int vidx);

extern float session_offset_x;
extern float session_offset_y;

extern Texture2D bg3_texture;
extern Texture2D bg4_texture;

static int S_sta = 0;
static float S_timer = 0.f;
static int S_mwall = 0;
static int S_sentinel1 = 0;
static int S_sentinel2 = 0;
static int S_sentinel3 = 0;
static int S_sentinel4 = 0;

extern int sound_suspense;

extern "C" int session_get_wall_idx (int id);

extern "C"
{

void
l24_start (void)
{
  session_camera_offset_y = -100;
  S_sta = 0;
  S_mwall = session_get_wall_idx (1);
  S_sentinel1 = session_get_wall_idx (4);
  S_sentinel2 = session_get_wall_idx (5);
  S_sentinel3 = session_get_wall_idx (6);
  S_sentinel4 = session_get_wall_idx (7);
}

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

void
l24_update (void)
{
  auto &&wall = session_get_wall_direct (S_mwall);
  auto &&walls1 = session_get_wall_direct (S_sentinel1);
  auto &&walls2 = session_get_wall_direct (S_sentinel2);
  auto &&walls3 = session_get_wall_direct (S_sentinel3);
  Rectangle player = rect2Rect (session_player.M_x,
                                session_player.M_y,
                                20, 20);

  Rectangle trigger = rect2Rect (wall.M_x + 5,
                                 wall.M_y + 5,
                                 wall.M_width - 10,
                                 wall.M_height - 10);

  if (CheckCollisionRecs (trigger, player))
    {
      session_kill_player ();
    }

  if (S_sta == 0)
    {
      smix_stop ();
    }

  if (S_sta == 0 && session_player.M_x >= 400)
    {
      ++S_sta;
      session_move_wall_rel (3, 0, -60, 200);
    }

  if (S_sta == 1 && session_player.M_x <= 300)
    {
      ++S_sta;
      session_move_wall_rel (2, 0, -60, 200);
      S_timer = 1.f;
    }

  if (S_sta == 2)
    {
      S_timer -= GetFrameTime ();
      if (S_timer <= 0.f)
        ++S_sta;
    }

  if (S_sta == 3)
    {
      smix_play (sound_suspense);
      if (wall.M_y <= walls1.M_y)
        ++S_sta;

      session_move_wall_rel (1, 0, -10, 100);
    }

  if (S_sta == 4)
    {
      if (wall.M_y <= walls2.M_y)
        ++S_sta;

      session_move_wall_rel (1, 0, -10, 30);
    }

  if (S_sta == 5)
    {
      if (wall.M_y <= walls3.M_y)
        ++S_sta;

      session_move_wall_rel (1, 0, -10, 400);
    }

  if (S_sta == 6)
    {
      session_move_wall_rel (1, 0, -10, 500);
      S_timer = 1.3f;

      session_camera_offset_y += 500 * GetFrameTime ();
    }
}

void
l24_draw (void)
{
  DrawTexture (bg3_texture, 0, session_offset_y / 4, WHITE);
  DrawTexture (bg3_texture, 0, session_offset_y / 4 - 400, WHITE);
  DrawTexture (bg3_texture, 0, session_offset_y / 4 - 400 * 2, WHITE);
  DrawTexture (bg3_texture, 0, session_offset_y / 4 - 400 * 3, WHITE);
  DrawTexture (bg4_texture, 0, session_offset_y / 4 - 400 * 4, WHITE);
}

}

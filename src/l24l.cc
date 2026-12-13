#include <config.h>

#include "session.h"

#include <tmlib.h>
#include <level.hh>
#include <raylib.h>

extern player session_player;
extern std::vector<wall> session_walls;

extern float session_offset_x;
extern float session_offset_y;

static int S_sta = 0;
static float S_timer = 0.f;
static int S_mwall = 0;

extern "C" int session_get_wall_idx (int id);

extern "C"
{

void
l24_start (void)
{
  S_sta = 0;
  S_mwall = session_get_wall_idx (1);
}

Rectangle trigger;

void
l24_update (void)
{
  Rectangle player;

  trigger.x = session_walls[S_mwall].M_x - session_walls[S_mwall].M_width / 2;
  trigger.y = session_walls[S_mwall].M_y - session_walls[S_mwall].M_height / 2 + 5.f;
  trigger.width = session_walls[S_mwall].M_width;
  trigger.height = session_walls[S_mwall].M_height;

  player.x = session_player.M_x - 10;
  player.y = session_player.M_y - 10;
  player.width = 20;
  player.height = 20;

  if (CheckCollisionRecs (trigger, player))
    {
      session_kill_player ();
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
      session_move_wall_rel (1, 0, -200, 100);
    }
}

void
l24_draw (void)
{
  DrawRectangle (trigger.x + session_offset_x, trigger.y + session_offset_y, trigger.width, trigger.height, RED);
}

}

#include <config.h>

#include "session.h"

#include <tmlib.h>
#include <level.hh>

extern player session_player;

static int S_sta = 0;

extern "C"
{

void
l24_start (void)
{
  S_sta = 0;
}

void
l24_update (void)
{
  if (S_sta == 0 && session_player.M_x >= 400)
    {
      ++S_sta;
      session_move_wall_rel (3, 0, -60, 200);
    }

  if (S_sta == 1 && session_player.M_x <= 300)
    {
      ++S_sta;
      session_move_wall_rel (2, 0, -60, 200);
    }
}

void
l24_draw (void)
{
}

}

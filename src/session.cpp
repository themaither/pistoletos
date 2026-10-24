#include <config.h>

#include "session.hpp"

#include <ui8_II.hpp>
#include <raylib.h>
#include <progmsg.h>

static float S_horizontal = 0;
static float S_vertical = 0;

static struct
{
  float M_x = 0;
  float M_y = 0;

  float M_dx = 0;
  float M_dy = 0;

  float M_sx = 0;
  float M_sy = 0;

   /* TODO: what are those for */
  float M_width = 20;
  float M_height = 20;

  float M_speed = 130;

} S_player;

session::session ()
{
}

void
session::draw (int x, int y, int width, int height)
{
  ClearBackground (SKYBLUE);

  DrawRectangle (S_player.M_x, S_player.M_y, 20, 20, RED);
}

void
session::update (int x, int y, int width, int height)
{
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

  S_player.M_dx = S_horizontal * S_player.M_speed * GetFrameTime ();
  S_player.M_dy = 0;

  /* Gravity. */
  S_player.M_sy += 600.f * GetFrameTime ();

  /* Applying speed */
  S_player.M_dx += S_player.M_sx * GetFrameTime ();

  S_player.M_dy += S_player.M_sy * GetFrameTime ();

  /* TODO: Checking collisions with walls */

  S_player.M_x += S_player.M_dx;
  S_player.M_dx = 0;

  S_player.M_y += S_player.M_dy;
  S_player.M_dy = 0;
}

void
session::min_request (int *req_width, int *req_height)
{
  *req_width = 640;
  *req_height = 400;
}

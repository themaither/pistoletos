#include <config.h>

#include "session.hpp"

#include <ui8_II.hpp>
#include <raylib.h>

struct {
  float M_x = 0;
  float M_y = 0;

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
}

void
session::min_request (int *req_width, int *req_height)
{
  *req_width = 640;
  *req_height = 400;
}

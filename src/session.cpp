#include <config.h>

#include "session.hpp"

#include <ui8_II.hpp>
#include <raylib.h>

session::session ()
{
}

void
session::draw (int x, int y, int width, int height)
{
  ClearBackground (SKYBLUE);

  DrawText ("Woohoo!", 0, 0, 20, WHITE);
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

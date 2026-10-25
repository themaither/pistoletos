#include <config.h>
#include "level_select.hpp"
#include <raylib.h>
#include <progmsg.h>
#include <stddef.h>

static void (*S_selected)(int);

level_select::level_select (void (*selected)(int))
  : M_selected{ selected }
  , M_level_1{ "1", [](){ S_selected (1); } }
{
}

void
level_select::draw (int x, int y, int width, int height)
{
  DrawText ("Level Select", 0, 0, 20, WHITE);
  ui8::selected = 1;
  S_selected = M_selected;
  M_level_1.draw (0, 50, 48, 48);
  ui8::selected = 0;
}

void
level_select::update (int x, int y, int width, int height)
{
  ui8::selected = 1;
  S_selected = M_selected;
  M_level_1.update (0, 50, 48, 48);
  ui8::selected = 0;
}

void
level_select::min_request (int *req_width, int *req_height)
{
  *req_width = 640;
  *req_height = 400;
}

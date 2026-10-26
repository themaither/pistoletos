#include <config.h>
#include "title.hpp"
#include <raylib.h>
#include <progmsg.h>
#include <stddef.h>

title::title (void (*play)(void))
  : M_play_button{ "Play", play }
  , M_text{ "Pistoletos" }
  , M_border{ M_text }
  , M_center{ M_border }
{
  M_border.accent_color (RED);
  M_border.dark_color (BLACK);
  M_border.light_color (WHITE);
}

void
title::draw (int x, int y, int width, int height)
{
  M_center.draw (0, 0, 200, 40);
  ui8::selected = 1;
  M_play_button.draw (0, 40, 200, 50);
  ui8::selected = 0;
}

void
title::update (int x, int y, int width, int height)
{
  M_center.update (0, 0, 200, 40);
  ui8::selected = 1;
  M_play_button.update (0, 40, 200, 50);
  ui8::selected = 0;
}

void
title::min_request (int *req_width, int *req_height)
{
  *req_width = 640;
  *req_height = 400;
}

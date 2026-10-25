#include <config.h>
#include "title.hpp"
#include <raylib.h>
#include <progmsg.h>
#include <stddef.h>

title::title (void (*play)(void))
  : M_play_button{ "Play", play }
{
}

void
title::draw (int x, int y, int width, int height)
{
  DrawText ("Pistoletos", 0, 0, 20, WHITE);

  ui8::selected = 1;
  M_play_button.draw (0, 40, 100, 50);
  ui8::selected = 0;
}

void
title::update (int x, int y, int width, int height)
{
  ui8::selected = 1;
  M_play_button.update (0, 40, 100, 50);
  ui8::selected = 0;
}

void
title::min_request (int *req_width, int *req_height)
{
  *req_width = 640;
  *req_height = 400;
}

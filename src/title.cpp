#include <config.h>
#include "title.hpp"
#include <raylib.h>
#include <ui8_II.h>
#include <progmsg.h>
#include <stddef.h>

static int S_control;
static int S_play_button;
static int S_playing = 0;

title::title ()
{
    ui8_begin_stack ();
      ui8_text ("Pistoletos");
        ui8_text ("Play");
      ui8_button ();
      S_play_button = ui8_hold ();
        ui8_text ("Quit");
      ui8_button ();
    ui8_stack ();
  ui8_center ();
  S_control = ui8_hold ();
}

void
title::draw (int x, int y, int width, int height)
{
  ui8::selected = 1;
  ui8_draw (S_control, x, y, width, height);
  ui8::selected = 0;
}

void
title::update (int x, int y, int width, int height)
{
  ui8::selected = 1;
  ui8_update (S_control, x, y, width, height);
  if (ui8_pressed (S_play_button))
    {
      S_playing = 1;
    }
  ui8::selected = 0;
}

void
title::min_request (int *req_width, int *req_height)
{
  *req_width = 640;
  *req_height = 400;
}

int
title::playing ()
{
  return S_playing;
}

int
title::quitting ()
{
  return 0;
}

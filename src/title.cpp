#include <config.h>
#include "title.hpp"
#include <raylib.h>
#include <ui8_II.h>
#include <progmsg.h>
#include <stddef.h>

static int S_control;
static int S_button;
static int S_button2;

title::title ()
{
    ui8_begin_stack ();
      ui8_text ("Hi");
        ui8_button ();
        S_button = ui8_hold ();
      ui8_text ("Bye");
        ui8_button ();
        S_button2 = ui8_hold ();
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
  if (ui8_pressed (S_button))
    {
      progmsg ("ere");
    }
  if (ui8_pressed (S_button2))
    {
      progmsg ("ava");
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
  return 0;
}

int
title::quitting ()
{
  return 0;
}

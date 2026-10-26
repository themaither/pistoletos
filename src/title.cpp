#include <config.h>
#include "title.hpp"
#include <raylib.h>
#include <progmsg.h>
#include <stddef.h>

title::title ()
{
  M_play_button.set_text ("Play");
  M_quit_button.set_text ("Quit");
  M_text.set_text ("Pistoletos");

  M_border.M_control = &M_text;
  M_border.accent_color (RED);
  M_border.dark_color (BLACK);
  M_border.light_color (WHITE);

  M_stack.push_nosel (M_border);
  M_stack.push (M_play_button);
  M_stack.push (M_quit_button);

  M_center.M_control = &M_stack;
}

void
title::draw (int x, int y, int width, int height)
{
  ui8::selected = 1;
  M_center.draw (0, 0, 640, 400);
  ui8::selected = 0;
}

void
title::update (int x, int y, int width, int height)
{
  ui8::selected = 1;
  M_center.update (0, 0, 640, 400);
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
  return M_play_button.pressed ();
}

int
title::quitting ()
{
  return M_quit_button.pressed ();
}

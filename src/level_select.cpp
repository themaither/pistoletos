#include <config.h>
#include "level_select.hpp"
#include <session.hpp>
#include <raylib.h>
#include <ui8_II.h>
#include <progmsg.h>
#include <stddef.h>

static int S_level_1;
static int S_level_2;
static int S_no;
static int S_top;
static int S_selected = -1;

level_select::level_select ()
{
    ui8_begin_stack ();
      ui8_text ("Select level");
        ui8_text ("Do not load level");
      ui8_button ();
      S_no = ui8_hold ();
        ui8_text ("Level 1");
      ui8_button ();
      S_level_1 = ui8_hold ();
        ui8_text ("Level 2");
      ui8_button ();
      S_level_2 = ui8_hold ();
    ui8_stack ();
  ui8_center ();
  S_top = ui8_hold ();
}

void
level_select::draw (int x, int y, int width, int height)
{
  ui8_draw (S_top, 0, 0, 640, 400);
}

void
level_select::update (int x, int y, int width, int height)
{
  ui8_update (S_top, 0, 50, 48, 48);
  if (ui8_pressed (S_no))
    {
      S_selected = 1;
    }
  if (ui8_pressed (S_level_1))
    {
#include <test.lvl.h>
      S_selected = 1;
    }
  else if (ui8_pressed (S_level_2))
    {
#include <hard_1.lvl.h>
      S_selected = 1;
    }
}

void
level_select::min_request (int *req_width, int *req_height)
{
  *req_width = 640;
  *req_height = 400;
}

int
level_select::selected ()
{
  return S_selected;
}

void
level_select::reset ()
{
  S_selected = -1;
}

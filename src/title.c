#include <config.h>
#include <raylib.h>
#include <ui8_II.h>
#include <progmsg.h>
#include <stddef.h>
#include <level_select.h>
#include <screen_host.h>

static int S_control;
static int S_play_button;
static int S_playing = 0;

void
title_init ()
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
title_draw (int)
{
  ui8_draw (S_control, 0, 0, 640, 400);
}

int
title_update (int)
{
  ui8_update (S_control, 0, 0, 640, 400);
  if (ui8_pressed (S_play_button))
    {
      screen_host_push (0, level_select_update, level_select_draw, NULL);
    }
  return 0;
}

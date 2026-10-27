#include <config.h>
#include <raylib.h>
#include <ui8_II.h>
#include <progmsg.h>
#include <stddef.h>
#include <level_select.h>
#include <screen_host.h>

static int S_control;
static int S_playing = 0;

static int S_autodep_load_counter = 0;

static void
play (int)
{
  screen_host_push (0, level_select_update, level_select_draw, NULL);
}

static void
quit (int)
{
  CloseWindow ();
}

void
title_init (void)
{
      ui8_begin_stack ();
        ui8_text (PACKAGE_STRING);
            ui8_begin_stack ();
                ui8_text ("Play");
                ui8_action (play, 0);
              ui8_button ();
#ifndef PROFILE_WEB
                ui8_text ("Quit");
                ui8_action (quit, 0);
              ui8_button ();
#endif
            ui8_stack ();
          ui8_accent (DARKBLUE);
          ui8_light (BLACK);
          ui8_dark (WHITE);
        ui8_border ();
      ui8_stack ();
    ui8_border ();
  ui8_center ();
  S_control = ui8_hold ();
}

void
autodep_title_init (void)
{
  autodep_level_select_init ();

  if (S_autodep_load_counter == 0)
    title_init ();

  ++S_autodep_load_counter;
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
  return 0;
}

#include <config.h>
#include <raylib.h>
#include <ui8.h>
#include <tmlib.h>
#include <tmuilib.h>
#include <gal.h>
#include <hial.h>
#include <smix.h>
#include <stddef.h>
#include <level_select.h>
#include <string.h>

static int S_control;
static int S_playing = 0;
static int S_title;
extern int sound_title;

static void
play (void)
{

  tmui_screen_host_push (mkdelegate (level_select_update),
                         mkdelegate (level_select_draw));
}

static void
quit (void)
{
  tmui_close ();
}

static void
darkblue (void)
{
  gal_raylib_color (DARKBLUE);
}

void
title_init (void)
{
  ui8_begin_stack ();

  ui8_text ("Play");
  ui8_button (mkdelegate (play));

  ui8_text ("Sound: off");
  ui8_button (mkdelegate (smix_enable));

  ui8_text ("Sound: on");
  ui8_button (mkdelegate (smix_disable));

  ui8_replace_if (smix_enabled);

#ifndef PROFILE_WEB
  ui8_text ("Quit");
  ui8_button (mkdelegate (quit));
#endif

  ui8_stack ();

  ui8_accent (darkblue);
  ui8_light (gal_black);
  ui8_dark (gal_white);
  ui8_border ();

  ui8_text (PACKAGE_STRING);
  ui8_append_top ();

  ui8_border ();
  ui8_center ();

  S_control = ui8_hold ();
}

void
title_draw (void)
{
  ui8_select ();
  ui8_draw (S_control, 0, 0, 640, 400);
  ui8_deselect ();
}

void
title_update (void)
{
  smix_play (sound_title);
  ui8_nav_reset ();
  ui8_select ();
  ui8_update (S_control, 0, 0, 640, 400);
  ui8_deselect ();
}

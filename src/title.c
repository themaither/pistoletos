#include <config.h>

#include "title.h"

#include <gal.h>
#include <hial.h>
#include <level_select.h>
#include <raylib.h>
#include <smix.h>
#include <stddef.h>
#include <string.h>
#include <tmlib.h>
#include <tmuilib.h>
#include <ui8.h>

static int S_control;
extern int sound_title;
extern Texture2D bg_texture;

static void
play (void)
{
  tmui_screen_host_push (mkdelegate (level_select),
                         mkdelegate (level_select));
}

static void
quit (void)
{
  tmui_close ();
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

  ui8_accent (DARKBLUE);
  ui8_light (BLACK);
  ui8_dark (WHITE);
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
  DrawTexture (bg_texture, 0, 0, WHITE);
  ui8_begin_host ();
  ui8_draw (S_control, 0, 0, 640, 400);
  ui8_host ();
}

void
title_update (void)
{
  smix_play (sound_title);
  ui8_begin_host ();
  ui8_update (S_control, 0, 0, 640, 400);
  ui8_host ();
}

void
title (void)
{
  switch (sit)
    {
    case SITINIT:
      return title_init ();
    case SITUPDATE:
      return title_update ();
    case SITDRAW:
      return title_draw ();
    }
}

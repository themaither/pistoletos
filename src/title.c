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
title (void)
{
  if (sit == SITUPDATE)
    smix_play (sound_title);

  if (sit == SITDRAW)
    DrawTexture (bg_texture, 0, 0, WHITE);

  if (sit == SITINIT)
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

  ui8_begin_host ();
  if (sit == SITUPDATE)
    ui8_update (S_control, 0, 0, 640, 400);

  if (sit == SITDRAW)
    ui8_draw (S_control, 0, 0, 640, 400);
  ui8_host ();
}

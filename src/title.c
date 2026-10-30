#include <config.h>
#include <raylib.h>
#include <ui8_II.h>
#include <progmsg.h>
#include <stddef.h>
#include <level_select.h>
#include <screen_host.h>
#include <clibus.h>
#include <dlf.h>
#include <string.h>
#include <game.h>
#include <sounds.h>
#include <imath.h>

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
  game_close ();
}

static void
cli ()
{
  const char *field;
  float number;

  field = dlgets ();
  if (!field)
    {
      dlf_errorf ("Expected more fields. Type 'title help' for more info.");
      return;
    }
  else if (strcmp (field, "help") == 0)
    {
      puts (".. Title screen commands ..");
      puts ("  [NOTE] Next instructions only work inside title screen.");
      puts ("  Using them outside may result in unexpected behaviour.");
      puts ("title play --- Press 'Play' button");
      puts ("title quit --- Press 'Quit' button");
    }
  else if (strcmp (field, "play") == 0)
    {
      play (0);
      return;
    }
  else if (strcmp (field, "quit") == 0)
    {
      quit (0);
      return;
    }
  else
    {
      dlf_errorf ("Unrecognized title directive '%s'. Type 'level help' for more info.",
                  field);
      return;
    }
}

static void
sound_enable_i (int)
{
  sound_enable ();
}

static void
sound_disable_i (int)
{
  sound_disable ();
}

void
title_init (void)
{
  ui8_begin_stack ();

  ui8_text ("Play");
  ui8_button (mkdelegate_note (play, 0));

  ui8_text ("Sound: off");
  ui8_button (mkdelegate_note (sound_enable_i, 0));

  ui8_text ("Sound: on");
  ui8_button (mkdelegate_note (sound_disable_i, 0));

  ui8_replace_if (sound_enabled);

#ifndef PROFILE_WEB
  ui8_text ("Quit");
  ui8_button (mkdelegate_note (quit, 0));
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

  clibus_doc ("   Title screen functionality");
  clibus_usage ("title [COMMAND]...");
  clibus_push ("title", cli);
}

void
autodep_title_init (void)
{
  autodep_level_select_init ();
  autodep_dlf_init ();

  if (S_autodep_load_counter == 0)
    title_init ();

  ++S_autodep_load_counter;
}


void
title_draw (int)
{
  ui8_select ();
  ui8_draw (S_control, 0, 0, 640, 400);
  ui8_deselect ();
}

int
title_update (int)
{
  sound_play_music (&sound_title);
  ui8_nav_reset ();
  ui8_select ();
  ui8_update (S_control, 0, 0, 640, 400);
  ui8_deselect ();
  return 0;
}

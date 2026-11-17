#include <config.h>
#include <session.h>
#include <raylib.h>
#include <ui8_II.h>
#include <progmsg.h>
#include <stddef.h>
#include <session.h>
#include <screen_host.h>
#include <sounds.h>
#include <stdint.h>

static int S_autodep_load_counter = 0;

static int S_top;
static int S_info;
static int S_page2_ui;

uint16_t level_select_secret;

static void
level (int note)
{
  level_reset ();
  switch (note)
    {
    case 0:
      break;
    case 1:
#include <l1.lvl.h>
      break;
    case 2:
#include <l2.lvl.h>
      break;
    case 3:
#include <l3.lvl.h>
      break;
    case 4:
#include <l4.lvl.h>
      break;
    case 5:
#include <l5.lvl.h>
      break;
    case 6:
      session_setnote (1);
#include <l6.lvl.h>
      break;
    case 7:
#include <l7.lvl.h>
      break;
    case 8:
#include <l8.lvl.h>
      break;
    case 9:
      session_setnote (2);
#include <l9.lvl.h>
      break;
    case 10:
#include <l10.lvl.h>
      break;
    case 11:
#include <l11.lvl.h>
      break;
    case 12:
#include <l12.lvl.h>
      break;
    case 13:
#include <l13.lvl.h>
      break;
    case 14:
#include <l14.lvl.h>
      break;
    case 15:
#include <l15.lvl.h>
      break;
    }
  screen_host_push (0, session_update, session_draw, NULL);
  session_clear ();
  session_start ();
}

static void
back (void)
{
  screen_host_kill (1);
}

/*
  '* any control *' ; body
  '* any control *' ; title
  'ui8_my_window'
*/
static void
ui8_my_window ()
{
  ui8_control_t title = ui8_pop ();

  ui8_accent (DARKBLUE);
  ui8_light (BLACK);
  ui8_dark (WHITE);
  ui8_border ();

  ui8_push (title);
  ui8_append_top ();

  ui8_border ();
}

static void
info_close (void)
{
  screen_host_kill (1);
}

static int
info_update (int)
{
  sound_play_music (&sound_assignment);
  ui8_nav_reset ();
  ui8_select ();
  ui8_update (S_info, 0, 0, 640, 400);
  ui8_deselect ();
  return 0;
}

static void
info_draw (int)
{
  ui8_select ();
  ui8_draw (S_info, 0, 0, 640, 400);
  ui8_deselect ();
}

static void
info_open (void)
{
  screen_host_push (0, info_update, info_draw, NULL);
}

static int
secret_cond (void)
{
  return 1;
  return level_select_secret == 3;
}

static void
goto_secret (void)
{
  ui8_push_screen (S_page2_ui);
}

void
level_select_init (void)
{
    ui8_begin_stack ();

        ui8_text ("<-- Go back");
      ui8_button (mkdelegate (back));
      ui8_begin_stack ();
          ui8_text ("<-- Go back");
        ui8_button (mkdelegate (back));
          ui8_text ("?? Page 2 ??");
          ui8_neutral (BROWN);
        ui8_button (mkdelegate (goto_secret));
      ui8_stack ();
      ui8_replace_if (secret_cond);

        ui8_begin_stack ();
            ui8_text ("Info");
          ui8_button (mkdelegate (info_open));
            ui8_text ("Level 1");
          ui8_button (mkdelegate_note (level, 1));
            ui8_text ("Level 2");
          ui8_button (mkdelegate_note (level, 2));
            ui8_text ("Level 3");
          ui8_button (mkdelegate_note (level, 3));
            ui8_text ("Level 4");
          ui8_button (mkdelegate_note (level, 4));
            ui8_text ("Level 5");
          ui8_button (mkdelegate_note (level, 5));
        ui8_stack ();
        ui8_text ("Entrance");
      ui8_my_window ();

        ui8_begin_stack ();
            ui8_text ("Level 1");
          ui8_button (mkdelegate_note (level, 6));
            ui8_text ("Level 2");
          ui8_button (mkdelegate_note (level, 7));
            ui8_text ("Level 3");
          ui8_button (mkdelegate_note (level, 8));
            ui8_text ("Level 4");
          ui8_button (mkdelegate_note (level, 9));
        ui8_stack ();
        ui8_text ("Death pit");
      ui8_my_window ();

        ui8_begin_stack ();
            ui8_text ("Level 1");
          ui8_button (mkdelegate_note (level, 10));
            ui8_text ("Level 2");
          ui8_button (mkdelegate_note (level, 11));
            ui8_text ("Level 3");
          ui8_button (mkdelegate_note (level, 12));
        ui8_stack ();
        ui8_text ("Frozen room");
      ui8_my_window ();

    ui8_hstack ();
  ui8_text ("Level select");
  ui8_append_top ();

  ui8_center ();
  S_top = ui8_hold ();

  ui8_begin_stack ();
  ui8_text ("You wake up in this wacky facility without");
  ui8_text ("any memories of the past.  You don't feel");
  ui8_text ("like being here, so escape at any cost!");
  ui8_text ("Got it");
  ui8_button (mkdelegate (info_close));
  ui8_stack ();
  ui8_text ("Lore");
  ui8_my_window ();
  ui8_center ();
  S_info = ui8_hold ();

  ui8_begin_stack ();

  ui8_text ("Go back");
  ui8_button (mkdelegate (info_close)); /* Doing same thing */

  ui8_begin_stack ();
  ui8_text ("Level 1");
  ui8_button (mkdelegate_note (level, 13));
  ui8_text ("Level 2");
  ui8_button (mkdelegate_note (level, 14));
  ui8_text ("Level 3");
  ui8_button (mkdelegate_note (level, 15));
  ui8_stack ();

  ui8_text ("Hard levels");
  ui8_my_window ();

  ui8_hstack ();

  ui8_text ("[PAGE 2] Level select [PAGE 2]");
  ui8_append_top ();

  ui8_center ();
  S_page2_ui = ui8_hold ();
}

void
level_select_draw (int)
{
  ui8_select ();
  ui8_draw (S_top, 0, 0, 640, 400);
  ui8_deselect ();
}

int
level_select_update (int)
{
  sound_play_music (&sound_title);

  ui8_nav_reset ();
  ui8_select ();
  ui8_update (S_top, 0, 0, 640, 400);
  ui8_deselect ();

  return 0;
}

#include <config.h>
#include <session.h>
#include <raylib.h>
#include <ui8_II.h>
#include <progmsg.h>
#include <stddef.h>
#include <session.h>
#include <screen_host.h>
#include <sounds.h>

static int S_autodep_load_counter = 0;

static int S_top;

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
#include <l6.lvl.h>
      break;
    case 7:
#include <l7.lvl.h>
      break;
    case 8:
#include <l8.lvl.h>
      break;
    case 9:
#include <l9.lvl.h>
      break;
    case 10:
#include <l10.lvl.h>
      break;
    case 11:
#include <l11.lvl.h>
      break;
    case 101:
#include <h1.lvl.h>
      break;
    case 102:
#include <h2.lvl.h>
      break;
    case 103:
#include <h3.lvl.h>
      break;
    case 104:
#include <h4.lvl.h>
      break;
    case 105:
#include <h5.lvl.h>
      break;
    }
  screen_host_push (0, session_update, session_draw, NULL);
  session_clear ();
  session_start ();
}

static void
back (int)
{
  screen_host_kill (1);
}

void
level_select_init (void)
{
    ui8_begin_stack ();

      ui8_begin_stack ();
        ui8_text ("Select level");

          ui8_text ("Do not load level");
          ui8_action (level, 0);
        ui8_button ();

          ui8_text ("Level 1");
          ui8_action (level, 1);
        ui8_button ();

          ui8_text ("Level 2");
          ui8_action (level, 2);
        ui8_button ();

          ui8_text ("Level 3");
          ui8_action (level, 3);
        ui8_button ();

          ui8_text ("Level 4");
          ui8_action (level, 4);
        ui8_button ();

          ui8_text ("Level 5");
          ui8_action (level, 5);
        ui8_button ();

          ui8_text ("Level 6");
          ui8_action (level, 6);
        ui8_button ();

          ui8_text ("Level 7");
          ui8_action (level, 7);
        ui8_button ();
      ui8_stack ();

      ui8_begin_stack ();
          ui8_text ("Level 8");
          ui8_action (level, 8);
        ui8_button ();

          ui8_text ("Level 9");
          ui8_action (level, 9);
        ui8_button ();

          ui8_text ("Level 10");
          ui8_action (level, 10);
        ui8_button ();

          ui8_text ("Level 11");
          ui8_action (level, 11);
        ui8_button ();

          ui8_text ("Hard 1");
          ui8_action (level, 101);
        ui8_button ();

          ui8_text ("Hard 2");
          ui8_action (level, 102);
        ui8_button ();

          ui8_text ("Hard 3");
          ui8_action (level, 103);
        ui8_button ();
      ui8_stack ();

      ui8_begin_stack ();
          ui8_text ("Hard 4");
          ui8_action (level, 104);
        ui8_button ();

          ui8_text ("Hard 5");
          ui8_action (level, 105);
        ui8_button ();

          ui8_text ("<-- Go Back");
          ui8_action (back, 0);
        ui8_button ();
      ui8_stack ();

    ui8_hstack ();
  ui8_center ();
  S_top = ui8_hold ();
}

void
autodep_level_select_init (void)
{
  autodep_session_init ();

  if (S_autodep_load_counter == 0)
    level_select_init ();

  ++S_autodep_load_counter;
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


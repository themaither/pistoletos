#include <config.h>
#include <session.h>
#include <raylib.h>
#include <ui8_II.h>
#include <progmsg.h>
#include <stddef.h>
#include <session.h>
#include <screen_host.h>

static int S_autodep_load_counter = 0;

static int S_top;

static void
level (int note)
{
  switch (note)
    {
    case 0:
      break;
    case 1:
#include <test.lvl.h>
      break;
    case 2:
#include <hard_1.lvl.h>
      break;
    }
  screen_host_push (0, session_update, session_draw, NULL);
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

        ui8_text ("<-- Go Back");
        ui8_action (back, 0);
      ui8_button ();

    ui8_stack ();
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
  ui8_draw (S_top, 0, 0, 640, 400);
}

int
level_select_update (int)
{
  ui8_update (S_top, 0, 0, 640, 400);

  return 0;
}


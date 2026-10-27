#include <config.h>
#include <session.h>
#include <raylib.h>
#include <ui8_II.h>
#include <progmsg.h>
#include <stddef.h>
#include <session.h>
#include <screen_host.h>

static int S_top;

static void
no_level (void)
{
  screen_host_push (0, session_update, session_draw, NULL);
}

static void
back (void)
{
  screen_host_pop ();
}

static void
level_1 (void)
{
#include <test.lvl.h>
  screen_host_push (0, session_update, session_draw, NULL);
}

static void
level_2 (void)
{
#include <hard_1.lvl.h>
  screen_host_push (0, session_update, session_draw, NULL);
}

void
level_select_init (void)
{
    ui8_begin_stack ();

      ui8_text ("Select level");

        ui8_text ("Do not load level");
        ui8_action (no_level);
      ui8_button ();

        ui8_text ("Level 1");
        ui8_action (level_1);
      ui8_button ();

        ui8_text ("Level 2");
        ui8_action (level_2);
      ui8_button ();

        ui8_text ("<-- Go Back");
        ui8_action (back);
      ui8_button ();

    ui8_stack ();
  ui8_center ();
  S_top = ui8_hold ();
}

void
level_select_draw (int)
{
  ui8_draw (S_top, 0, 0, 640, 400);
}

int
level_select_update (int)
{
  ui8_update (S_top, 0, 50, 48, 48);

  return 0;
}


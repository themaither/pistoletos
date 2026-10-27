#include <config.h>
#include <session.h>
#include <raylib.h>
#include <ui8_II.h>
#include <progmsg.h>
#include <stddef.h>
#include <session.h>
#include <screen_host.h>

static int S_level_1;
static int S_level_2;
static int S_no;
static int S_top;

void
level_select_init (void)
{
    ui8_begin_stack ();
      ui8_text ("Select level");
        ui8_text ("Do not load level");
      ui8_button ();
      S_no = ui8_hold ();
        ui8_text ("Level 1");
      ui8_button ();
      S_level_1 = ui8_hold ();
        ui8_text ("Level 2");
      ui8_button ();
      S_level_2 = ui8_hold ();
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
  if (ui8_pressed (S_no))
    {
      screen_host_push (0, session_update, session_draw, NULL);
    }
  if (ui8_pressed (S_level_1))
    {
#include <test.lvl.h>
      screen_host_push (0, session_update, session_draw, NULL);
    }
  else if (ui8_pressed (S_level_2))
    {
#include <hard_1.lvl.h>
      screen_host_push (0, session_update, session_draw, NULL);
    }

  return 0;
}


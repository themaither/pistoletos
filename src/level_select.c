#include <config.h>

#include <tmlib.h>
#include <tmuilib.h>
#include <ui8.h>
#include <hial.h>
#include <gal.h>
#include <smix.h>
#include <session.h>
#include <raylib.h>
#include <stddef.h>
#include <session.h>
#include <stdint.h>

static int S_autodep_load_counter = 0;

static int S_top;
static int S_info;

static int S_title;
static int S_assignment;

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

  tmui_screen_host_push (mkdelegate (session_update), mkdelegate (session_draw));
  session_clear ();
  session_start ();
}

static void
back (void)
{
  tmui_screen_host_pop ();
}

static void
darkblue (void)
{
  gal_raylib_color (DARKBLUE);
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

  ui8_accent (darkblue);
  ui8_light (gal_black);
  ui8_dark (gal_white);
  ui8_border ();

  ui8_push (title);
  ui8_append_top ();

  ui8_border ();
}

static void
info_close (void)
{
  tmui_screen_host_pop ();
}

static void
info_update (void)
{
  smix_play (S_assignment);
  ui8_nav_reset ();
  ui8_select ();
  ui8_update (S_info, 0, 0, 640, 400);
  ui8_deselect ();
}

static void
info_draw (void)
{
  ui8_select ();
  ui8_draw (S_info, 0, 0, 640, 400);
  ui8_deselect ();
}

static void
info_open (void)
{
  tmui_screen_host_push (mkdelegate (info_update), mkdelegate (info_draw));
}

static int
secret_cond (void)
{
  return level_select_secret == 3;
}

static void
brown (void)
{
  gal_raylib_color (BROWN);
}

static void
darkgray (void)
{
  gal_raylib_color (DARKGRAY);
}

extern unsigned char assets_assignment_wav[];
extern int assets_assignment_wav_len;

extern int sound_title;

void
level_select_init (void)
{
  S_assignment = smix_open_wav (assets_assignment_wav, assets_assignment_wav_len);

  ui8_begin_stack ();
            ui8_text ("Info");
          ui8_button (mkdelegate (info_open));
  ui8_begin_stack ();
            ui8_text ("1");
          ui8_button (mkdelegate_note (level, 1));
            ui8_text ("2");
          ui8_button (mkdelegate_note (level, 2));
            ui8_text ("3");
          ui8_button (mkdelegate_note (level, 3));
            ui8_text ("4");
          ui8_button (mkdelegate_note (level, 4));
            ui8_text ("5");
          ui8_button (mkdelegate_note (level, 5));
            ui8_text ("6");
          ui8_button (mkdelegate_note (level, 6));
            ui8_text ("7");
          ui8_button (mkdelegate_note (level, 7));
            ui8_text ("8");
          ui8_button (mkdelegate_note (level, 8));
            ui8_text ("9");
          ui8_button (mkdelegate_note (level, 9));
            ui8_text ("10");
          ui8_button (mkdelegate_note (level, 10));
            ui8_text ("11");
          ui8_button (mkdelegate_note (level, 11));
            ui8_text ("12");
          ui8_button (mkdelegate_note (level, 12));
  ui8_hstack ();
  ui8_text ("Facility Zero");
  ui8_append_top ();

  ui8_text ("???");
  ui8_accent (darkgray);
  ui8_border ();

  ui8_begin_stack ();
  ui8_text ("1");
  ui8_button (mkdelegate_note (level, 13));
  ui8_text ("2");
  ui8_button (mkdelegate_note (level, 14));
  ui8_text ("3");
  ui8_button (mkdelegate_note (level, 15));
  ui8_hstack ();
  ui8_text ("Bonus levels");
  ui8_append_top ();

  ui8_replace_if (secret_cond);

  ui8_stack ();
  ui8_accent (brown);
  ui8_light (gal_white);
  ui8_dark (gal_black);
  ui8_border ();
  ui8_text ("<-- Back");
  ui8_button (mkdelegate (back));
  ui8_append_top ();
  ui8_center ();
  ui8_text ("=== Level Select ===");
  ui8_append_top ();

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
}

void
level_select_draw (void)
{
  ui8_select ();
  ui8_draw (S_top, 0, 0, 640, 400);
  ui8_deselect ();
}

void
level_select_update (void)
{
  smix_play (sound_title);

  ui8_nav_reset ();
  ui8_select ();
  ui8_update (S_top, 0, 0, 640, 400);
  ui8_deselect ();
}

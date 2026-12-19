#include <config.h>

#include "level_select.h"

#include <gal.h>
#include <hial.h>
#include <raylib.h>
#include <session.h>
#include <smix.h>
#include <stddef.h>
#include <stdint.h>
#include <tmlib.h>
#include <tmuilib.h>
#include <ui8.h>

static int S_top;
static int S_info;

uint16_t level_select_secret;

extern void levels (int note);
extern Texture2D bg_texture;

extern int sound_title;
extern int sound_assignment;

static void
start_level (int id)
{
  levels (id);
  tmui_screen_host_push (mkdelegate (session),
                         mkdelegate (session));
  session_clear ();
  session_start ();
}

static void
back (void)
{
  tmui_screen_host_pop ();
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
  tmui_screen_host_pop ();
}

static void
info (void)
{
  if (sit == SITUPDATE)
    smix_play (sound_assignment);

  if (sit == SITDRAW)
    DrawTexture (bg_texture, 0, 0, WHITE);

  ui8_begin_host ();
  if (sit == SITUPDATE)
    ui8_update (S_info, 0, 0, 640, 400);
  else if (sit == SITDRAW)
    ui8_draw (S_info, 0, 0, 640, 400);
  ui8_host ();
}

static void
info_open (void)
{
  tmui_screen_host_push (mkdelegate (info), mkdelegate (info));
}

static int
secret_cond (void)
{
  return level_select_secret == 3;
}

void
level_select (void)
{
  if (sit == SITUPDATE)
    smix_play (sound_title);

  if (sit == SITDRAW)
    DrawTexture (bg_texture, 0, 0, WHITE);

  if (sit == SITINIT)
    {
      ui8_begin_stack ();
      ui8_text ("Info");
      ui8_button (mkdelegate (info_open));
      ui8_begin_stack ();
      ui8_text ("1");
      ui8_button (mkdelegate_note (start_level, 1));
      ui8_text ("2");
      ui8_button (mkdelegate_note (start_level, 2));
      ui8_text ("3");
      ui8_button (mkdelegate_note (start_level, 3));
      ui8_text ("4");
      ui8_button (mkdelegate_note (start_level, 4));
      ui8_text ("5");
      ui8_button (mkdelegate_note (start_level, 5));
      ui8_text ("6");
      ui8_button (mkdelegate_note (start_level, 6));
      ui8_text ("7");
      ui8_button (mkdelegate_note (start_level, 7));
      ui8_text ("8");
      ui8_button (mkdelegate_note (start_level, 8));
      ui8_text ("9");
      ui8_button (mkdelegate_note (start_level, 9));
      ui8_text ("10");
      ui8_button (mkdelegate_note (start_level, 10));
      ui8_text ("11");
      ui8_button (mkdelegate_note (start_level, 11));
      ui8_text ("12");
      ui8_button (mkdelegate_note (start_level, 12));
      ui8_hstack ();
      ui8_text ("Facility Zero");
      ui8_append_top ();

      ui8_text ("???");
      ui8_accent (DARKGRAY);
      ui8_border ();

      ui8_begin_stack ();
      ui8_text ("1");
      ui8_button (mkdelegate_note (start_level, 13));
      ui8_text ("2");
      ui8_button (mkdelegate_note (start_level, 14));
      ui8_text ("3");
      ui8_button (mkdelegate_note (start_level, 15));
      ui8_hstack ();
      ui8_text ("Bonus levels");
      ui8_append_top ();

      ui8_replace_if (secret_cond);

      ui8_begin_stack ();
      ui8_text ("1");
      ui8_button (mkdelegate_note (start_level, 16));
      ui8_text ("2");
      ui8_button (mkdelegate_note (start_level, 17));
      ui8_text ("3");
      ui8_button (mkdelegate_note (start_level, 18));
      ui8_text ("4");
      ui8_button (mkdelegate_note (start_level, 19));
      ui8_text ("5");
      ui8_button (mkdelegate_note (start_level, 20));
      ui8_text ("6");
      ui8_button (mkdelegate_note (start_level, 21));
      ui8_text ("7");
      ui8_button (mkdelegate_note (start_level, 23));
      ui8_text ("8");
      ui8_button (mkdelegate_note (start_level, 22));
      ui8_text ("9");
      ui8_button (mkdelegate_note (start_level, 24));
      ui8_text ("10");
      ui8_button (mkdelegate_note (start_level, 25));
      ui8_hstack ();
      ui8_text ("Arctic Base");
      ui8_append_top ();

      ui8_stack ();
      ui8_accent (BROWN);
      ui8_light (WHITE);
      ui8_dark (BLACK);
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

  ui8_begin_host ();
  if (sit == SITDRAW)
    ui8_draw (S_top, 0, 0, 640, 400);

  if (sit == SITUPDATE)
    ui8_update (S_top, 0, 0, 640, 400);
  ui8_host ();
}

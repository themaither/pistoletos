#include <config.h>

#include <tmlib.h>
#include <tmuilib.h>
#include <gal.h>
#include <hial.h>
#include <stdio.h>
#include <string.h>
#include <raylib.h>
#include <ui8.h>
#include <smix.h>

static int S_my_ui;
static int S_my_other_ui;

static void
show_dialog (void)
{
  ui8_push_screen (S_my_other_ui);
}

static void
cancel (void)
{
  screen_host_pop ();
}

static void
close (void)
{
  screen_host_pop ();
  screen_host_pop ();
}

int
main (int argc, char **argv)
{
  tm_init (argc, argv);
  set_programname (argv[0]);
  iosync_timeout (0);
  tmui_preinit ();

  optbus_parse ();

  tmui_init ();

            ui8_text ("Body");
            ui8_border ();
            ui8_text ("Header");
            ui8_border ();
            ui8_text ("  X  ");
            ui8_accent (gal_red);
            ui8_button (mkdelegate (show_dialog));
            ui8_append_right ();
            ui8_append_top ();
  S_my_ui = ui8_hold ();

                  ui8_text ("Are you sure you want to quit?");
                  ui8_border ();
                  ui8_begin_stack ();
                  ui8_text ("No");
                  ui8_button (mkdelegate (cancel));
                  ui8_text ("Yes");
                  ui8_button (mkdelegate (close));
                  ui8_hstack ();
                  ui8_append_bottom ();
                  ui8_center ();
  S_my_other_ui = ui8_hold ();

  ui8_push_screen (S_my_ui);

  while (!tmui_done ())
    {
      if (iosync ())
        while (recvl ())
          ;
      tmui_update ();
      loud_sendl ("yield");
    }

  ui8_drop (S_my_other_ui);
  ui8_drop (S_my_ui);

  tmui_unload ();
  tm_unload ();
}

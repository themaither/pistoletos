#include <config.h>
#include <level_select.h>
#include <raylib.h>
#include <session.h>
#include <smix.h>
#include <stdio.h>
#include <string.h>
#include <title.h>
#include <tmlib.h>
#include <tmuilib.h>
#include <progname.h>
#include <ui8.h>

extern "C" void load_textures (void);
extern "C" void load_sounds (void);
extern "C" void test_site (void);

int
main (int argc, char **argv)
{
  tm_init (argc, argv);
  set_program_name (argv[0]);
  iosync_timeout (0);
  tmui_preinit ();

  optbus_parse ();

  tmui_init ();

  BeginDrawing ();
  ClearBackground (BLACK);
  DrawText ("Loading textures ...", 0, 0, 30, WHITE);
  EndDrawing ();

  load_textures ();

  BeginDrawing ();
  ClearBackground (BLACK);
  DrawText ("Loading sounds ...", 0, 0, 30, WHITE);
  EndDrawing ();

  load_sounds ();

  sit = 0;
  session ();
  level_select ();
  title ();
  test_site ();

  if (false)
    {
      ui8_text ("Test site");
      ui8_button (mkdelegate ([] {
        tmui_screen_host_push (mkdelegate (test_site), mkdelegate (test_site));
      }));

      ui8_stack_push (title_elements);
    }

  tmui_screen_host_push (mkdelegate (title), mkdelegate (title));

  while (!tmui_done ())
    {
      if (iosync ())
        {
          const char *line;
          while ( (line = recvl ()) )
            {
              strfields (line);

              if (!strf (0))
                continue;

              if (strcmp (strf (0), "help") == 0)
                {
                  clibus_help ();
                  continue;
                }

              if (clibus_eval (strf (0)))
                continue;

              progmsg ("%s: unrecognized command '%s'", recvinfo (), strf (0));
              progmsg ("%s: type 'help' for more info", recvinfo ());
            }

          if (feof (stdin))
            {
              break;
            }
        }

      tmui_update ();
    }

  tmui_unload ();
  tm_unload ();
}

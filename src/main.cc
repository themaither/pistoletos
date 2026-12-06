#include <config.h>

#include <tmlib.h>
#include <tmuilib.h>
#include <smix.h>

#include <title.h>
#include <level_select.h>
#include <session.h>

#include <string.h>
#include <stdio.h>

extern unsigned char assets_title_wav[];
extern int assets_title_wav_len;

int sound_title;

int
main (int argc, char **argv)
{
  tm_init (argc, argv);
  set_programname (argv[0]);
  iosync_timeout (0);
  tmui_preinit ();

  optbus_parse ();

  tmui_init ();

  sound_title = smix_open_wav (assets_title_wav, assets_title_wav_len);

  session_init ();
  level_select_init ();
  title_init ();

  tmui_screen_host_push (mkdelegate (title_update), mkdelegate (title_draw));

  while (!tmui_done ())
    {
      if (iosync ())
        {
          const char *line;
          while (line = recvl ())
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

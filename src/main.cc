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

int sound_title;

static Texture2D
LoadTextureFromMemory (unsigned char *data, int length)
{
  Image image = LoadImageFromMemory (".png", data, length);
  Texture2D texture = LoadTextureFromImage (image);
  UnloadImage (image);
  return texture;
}

extern unsigned char assets_bg_png[];
extern int assets_bg_png_len;
extern unsigned char assets_bg0_png[];
extern int assets_bg0_png_len;
extern unsigned char assets_bg1_png[];
extern int assets_bg1_png_len;
extern unsigned char assets_title_ogg[];
extern int assets_title_ogg_len;

Texture2D bg_texture;
Texture2D bg0_texture;
Texture2D bg1_texture;

int
main (int argc, char **argv)
{
  tm_init (argc, argv);
  set_programname (argv[0]);
  iosync_timeout (0);
  tmui_preinit ();

  optbus_parse ();

  tmui_init ();

  sound_title = smix_open_ogg (assets_title_ogg, assets_title_ogg_len);

  session_init ();
  level_select_init ();
  title_init ();

  bg_texture = LoadTextureFromMemory (assets_bg_png, assets_bg_png_len);
  bg0_texture = LoadTextureFromMemory (assets_bg0_png, assets_bg0_png_len);
  bg1_texture = LoadTextureFromMemory (assets_bg1_png, assets_bg1_png_len);

  tmui_screen_host_push (mkdelegate (title_update), mkdelegate (title_draw));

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

#include <config.h>

#include <tmuiprogram.h>
#include <raylib.h>
#include <ui8_II.hpp>
#include <screen_host.h>
#include <assets/assets.h>
#include <title.h>

static Texture2D bg_texture;

static Texture2D
LoadTextureFromMemory (unsigned char *data, int length)
{
  Image image = LoadImageFromMemory(".png", data, length);
  Texture2D texture = LoadTextureFromImage (image);
  UnloadImage (image);
  return texture;
}

static void
update ()
{
  ui8::handled = 0;
  ui8::selected = 1;
  screen_host_update ();
  ui8::selected = 0;
}

static void
draw ()
{
  DrawTexture (bg_texture, 0, 0, WHITE);

  ui8::selected = 1;
  screen_host_draw ();
  ui8::selected = 0;
}

int
main (int argc, char **argv)
{
  tmuilib_program_init (argc, argv);

  bg_texture = LoadTextureFromMemory (assets_bg, assets_bg_len);

  autodep_title_init ();
  screen_host_push (0, title_update, title_draw, NULL);

  tmuilib_loop (update, draw);

  CloseWindow ();
}


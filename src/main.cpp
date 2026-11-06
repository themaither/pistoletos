#include <config.h>

#include <game.h>
#include <raylib.h>
#include <screen_host.h>
#include <assets/assets.h>
#include <title.h>
#include <level_select.h>
#include <session.h>
#include <ui8_II.h>
#include <sounds.h>
#include <delegate.h>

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
update (void)
{
  sound_update ();
  screen_host_update ();
}

static void
draw (void)
{
  DrawTexture (bg_texture, 0, 0, WHITE);

  screen_host_draw ();
}

int
main (int argc, char **argv)
{
  puts ("1");
  game_init (argc, argv);

  sound_init ();
  puts ("2");

  bg_texture = LoadTextureFromMemory (assets_bg, assets_bg_len);

  game_setdraw (draw);
  game_setupdate (update);

  puts ("3");
  session_init ();
  puts ("4");
  level_select_init ();
  puts ("5");
  title_init ();

  puts ("6");
  screen_host_push (0, title_update, title_draw, NULL);

  puts ("7");
  game_loop ();

  puts ("8");
  game_close ();
}

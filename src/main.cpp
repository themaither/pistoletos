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
#include <progmsg.h>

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
  game_init (argc, argv);
  sound_init ();

  bg_texture = LoadTextureFromMemory (assets_bg, assets_bg_len);

  game_setdraw (draw);
  game_setupdate (update);

  session_init ();
  level_select_init ();
  title_init ();

  screen_host_push (0, title_update, title_draw, NULL);

  game_loop ();

  game_close ();
}

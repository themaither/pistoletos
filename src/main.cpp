#include <config.h>

#include <game.h>
#include <raylib.h>
#include <screen_host.h>
#include <assets/assets.h>
#include <title.h>
#include <ui8_II.h>

static Texture2D bg_texture;

static Texture2D
LoadTextureFromMemory (unsigned char *data, int length)
{
  Image image = LoadImageFromMemory(".png", data, length);
  Texture2D texture = LoadTextureFromImage (image);
  UnloadImage (image);
  return texture;
}

static int S_control;

static void
update (void)
{
  ui8_select ();
  ui8_update (S_control, 0, 0, 640, 400);
  ui8_deselect ();

  screen_host_update ();
}

static void
draw (void)
{
  DrawTexture (bg_texture, 0, 0, WHITE);

  ui8_select ();
  ui8_draw (S_control, 0, 0, 640, 400);
  ui8_deselect ();

  screen_host_draw ();
}

int
main (int argc, char **argv)
{
  game_init (argc, argv);

  ui8_text ("Hello world");
  ui8_button ();
  ui8_center ();
  ui8_border ();
  S_control = ui8_hold ();

  game_setdraw (draw);
  game_setupdate (update);

  bg_texture = LoadTextureFromMemory (assets_bg, assets_bg_len);

  game_loop ();

  game_close ();
}


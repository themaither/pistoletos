#include <config.h>

#include <game.h>
#include <raylib.h>
#include <screen_host.h>
#include <assets/assets.h>
#include <title.h>
#include <ui8_II.h>
#include <sounds.h>
#include <delegate.h>
#include <geometry.h>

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
draw_rectangle (int _x, int _y, int _width, int _height)
{
  set_x (_x);
  set_y (_y);
  int x0 = x ();
  int y0 = y ();

  set_x (_x + _width);
  set_y (_y + _height);
  int x1 = x ();
  int y1 = y ();

  DrawRectangle (x0, y0, x1 - x0, y1 - y0, RED);
}

static void
draw_image (void)
{
  draw_rectangle (0, 0, 16, 16);

  draw_rectangle (16, 16, 16, 16);
}

static void
draw (void)
{
  space_reset ();

  DrawTexture (bg_texture, 0, 0, WHITE);

  draw_image ();

  // screen_host_draw ();
}

int
main (int argc, char **argv)
{
  game_init (argc, argv);

  sound_init ();

  bg_texture = LoadTextureFromMemory (assets_bg, assets_bg_len);

  game_setdraw (draw);
  game_setupdate (update);

  autodep_title_init ();

  screen_host_push (0, title_update, title_draw, NULL);

  game_loop ();

  game_close ();
}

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
draw_image (void)
{
  set_x (0);
  set_y (0);
  set_width (16);
  set_height (16);
  DrawRectangle (x (), y (), width (), height (), RED);

  set_x (16);
  set_y (0);
  set_width (16);
  set_height (16);
  DrawRectangle (x (), y (), width (), height (), GREEN);
}

static void
draw (void)
{
  space_reset ();

  DrawTexture (bg_texture, 0, 0, WHITE);

  space_move_x (-8);
  space_move_y (-16);
  space_scale_x (0.5);
  space_move_y (-2);
  space_transpose ();
  space_move_x (-12);
  space_scale_x (0.5);
  space_scale_y (0.25);
  space_transpose ();
  space_move_x (64);
  space_move_y (64);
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

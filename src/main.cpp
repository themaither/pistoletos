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
  DrawRectangle (x (-1), y (-1), width (1), height (1), RED);
  DrawRectangle (x (0), y (0), width (1), height (1), GREEN);
}

static void
draw (void)
{
  space_reset ();

  DrawTexture (bg_texture, 0, 0, WHITE);

  space_move_x (-1);
  space_move_y (-1);

  space_scale_x (1.f / 320.f);
  space_scale_y (1.f / 200.f);

  space_move_x (-16);
  space_move_y (-16);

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

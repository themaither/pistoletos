#include <config.h>

#include "gal.h"

#include <raylib.h>
#include <array>
#include <assert.h>
#include <tmlib.hh>

static Texture2D
LoadTextureFromMemory (unsigned char *data, int length)
{
  Image image = LoadImageFromMemory(".png", data, length);
  Texture2D texture = LoadTextureFromImage (image);
  UnloadImage (image);
  return texture;
}

static tmlib::linear_handle_allocator<32> S_halloc;
static Texture2D S_textures[32];

int
gal_open_png (uint8_t *data, size_t len)
{
  int i = S_halloc.open ();
  assert (("Assigning handle failed", i != -1));

  S_textures[i] = LoadTextureFromMemory (data, len);
  return i;
}

void
gal_close_png (int i)
{
  UnloadTexture (S_textures[i]);
  S_halloc.close (i);
}

void
gal_png (int i, int x, int y)
{
  DrawTexture (S_textures[i], x, y, WHITE);
}

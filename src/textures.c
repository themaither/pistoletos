#include <config.h>

#include <raylib.h>

static Texture2D
LoadTextureFromMemory (unsigned char *data, int length)
{
  Image image = LoadImageFromMemory (".png", data, length);
  Texture2D texture = LoadTextureFromImage (image);
  UnloadImage (image);
  return texture;
}

extern unsigned char assets_tile1_png[];
extern int assets_tile1_png_len;
extern unsigned char assets_tile2_png[];
extern int assets_tile2_png_len;
extern unsigned char assets_tile3_png[];
extern int assets_tile3_png_len;
extern unsigned char assets_tile4_png[];
extern int assets_tile4_png_len;
extern unsigned char assets_tile5_png[];
extern int assets_tile5_png_len;
extern unsigned char assets_tile6_png[];
extern int assets_tile6_png_len;
extern unsigned char assets_tile7_png[];
extern int assets_tile7_png_len;
extern unsigned char assets_tile8_png[];
extern int assets_tile8_png_len;
extern unsigned char assets_tile9_png[];
extern int assets_tile9_png_len;
extern unsigned char assets_player_png[];
extern int assets_player_png_len;
extern unsigned char assets_pickup_png[];
extern int assets_pickup_png_len;
extern unsigned char assets_bg_png[];
extern int assets_bg_png_len;
extern unsigned char assets_bg0_png[];
extern int assets_bg0_png_len;
extern unsigned char assets_bg1_png[];
extern int assets_bg1_png_len;
extern unsigned char assets_bg2_png[];
extern int assets_bg2_png_len;
extern unsigned char assets_bg3_png[];
extern int assets_bg3_png_len;
extern unsigned char assets_bg4_png[];
extern int assets_bg4_png_len;
extern unsigned char assets_greennose_png[];
extern int assets_greennose_png_len;
extern unsigned char assets_greennose2_png[];
extern int assets_greennose2_png_len;
extern unsigned char assets_bg5_png[];
extern int assets_bg5_png_len;
extern unsigned char assets_tree_png[];
extern int assets_tree_png_len;
extern unsigned char assets_contraption_png[];
extern int assets_contraption_png_len;
extern unsigned char assets_contraption2_png[];
extern int assets_contraption2_png_len;
extern unsigned char assets_explosion1_png[];
extern int assets_explosion1_png_len;
extern unsigned char assets_explosion2_png[];
extern int assets_explosion2_png_len;
extern unsigned char assets_fire_png[];
extern int assets_fire_png_len;
extern unsigned char assets_lights1_png[];
extern int assets_lights1_png_len;
extern unsigned char assets_lights2_png[];
extern int assets_lights2_png_len;

Texture2D bg_texture;
Texture2D bg0_texture;
Texture2D bg1_texture;
Texture2D bg2_texture;
Texture2D bg3_texture;
Texture2D bg4_texture;
Texture2D bg5_texture;
Texture2D tile1_texture;
Texture2D tile2_texture;
Texture2D tile3_texture;
Texture2D tile4_texture;
Texture2D tile5_texture;
Texture2D tile6_texture;
Texture2D tile7_texture;
Texture2D tile8_texture;
Texture2D tile9_texture;
Texture2D explosion1_texture;
Texture2D explosion2_texture;
Texture2D pickup_texture;
Texture2D player_texture;
Texture2D greennose_texture;
Texture2D greennose2_texture;
Texture2D tree_texture;
Texture2D contraption_texture;
Texture2D contraption2_texture;
Texture2D fire_texture;
Texture2D lights1_texture;
Texture2D lights2_texture;

void
load_textures (void)
{
  bg_texture = LoadTextureFromMemory (assets_bg_png, assets_bg_png_len);
  bg0_texture = LoadTextureFromMemory (assets_bg0_png, assets_bg0_png_len);
  bg1_texture = LoadTextureFromMemory (assets_bg1_png, assets_bg1_png_len);
  bg2_texture = LoadTextureFromMemory (assets_bg2_png, assets_bg2_png_len);
  bg3_texture = LoadTextureFromMemory (assets_bg3_png, assets_bg3_png_len);
  bg4_texture = LoadTextureFromMemory (assets_bg4_png, assets_bg4_png_len);
  bg5_texture = LoadTextureFromMemory (assets_bg5_png, assets_bg5_png_len);
  tree_texture = LoadTextureFromMemory (assets_tree_png, assets_tree_png_len);
  contraption_texture = LoadTextureFromMemory (assets_contraption_png, assets_contraption_png_len);
  contraption2_texture = LoadTextureFromMemory (assets_contraption2_png, assets_contraption2_png_len);
  tile1_texture
      = LoadTextureFromMemory (assets_tile1_png, assets_tile1_png_len);
  tile2_texture
      = LoadTextureFromMemory (assets_tile2_png, assets_tile2_png_len);
  tile3_texture
      = LoadTextureFromMemory (assets_tile3_png, assets_tile3_png_len);
  tile4_texture
      = LoadTextureFromMemory (assets_tile4_png, assets_tile4_png_len);
  tile5_texture
      = LoadTextureFromMemory (assets_tile5_png, assets_tile5_png_len);
  tile6_texture
      = LoadTextureFromMemory (assets_tile6_png, assets_tile6_png_len);
  tile7_texture
      = LoadTextureFromMemory (assets_tile7_png, assets_tile7_png_len);
  tile8_texture
      = LoadTextureFromMemory (assets_tile8_png, assets_tile8_png_len);
  tile9_texture
      = LoadTextureFromMemory (assets_tile9_png, assets_tile9_png_len);
  player_texture
      = LoadTextureFromMemory (assets_player_png, assets_player_png_len);
  pickup_texture
      = LoadTextureFromMemory (assets_pickup_png, assets_pickup_png_len);
  explosion1_texture
      = LoadTextureFromMemory (assets_explosion1_png, assets_explosion1_png_len);
  explosion2_texture
      = LoadTextureFromMemory (assets_explosion2_png, assets_explosion2_png_len);
  greennose_texture
      = LoadTextureFromMemory (assets_greennose_png, assets_greennose_png_len);
  greennose2_texture
      = LoadTextureFromMemory (assets_greennose2_png, assets_greennose2_png_len);
  fire_texture
      = LoadTextureFromMemory (assets_fire_png, assets_fire_png_len);
  lights1_texture = LoadTextureFromMemory (assets_lights1_png, assets_lights1_png_len);
  lights2_texture = LoadTextureFromMemory (assets_lights2_png, assets_lights2_png_len);
}

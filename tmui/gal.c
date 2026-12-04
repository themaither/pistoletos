#include <config.h>

#include "gal.h"

#include <raylib.h>

static Color S_color = BLACK;

void
gal_clear (void)
{
  ClearBackground (WHITE);
}

void
gal_fill (void)
{
  ClearBackground (S_color);
}

void
gal_rectangle (int x, int y, int width, int height)
{
  DrawRectangle (x, y, width, height, S_color);
}

void
gal_text (const char *text, int x, int y)
{
  DrawText (text, x, y, 20, S_color);
}

int
gal_text_width (const char *text)
{
  return MeasureText (text, 20);
}

int
gal_text_height (const char *text)
{
  return 20;
}

void
gal_black (void)
{
  S_color = BLACK;
}

void
gal_white (void)
{
  S_color = WHITE;
}

void
gal_rgb888 (int r, int g, int b)
{
  Color c;
  c.r = r;
  c.g = g;
  c.b = b;
  c.a = 255;

  S_color = c;
}

void
gal_raylib_color (Color color)
{
  S_color = color;
}

void
gal_red (void)
{
  gal_rgb888 (255, 0, 0);
}

void
gal_green (void)
{
  gal_rgb888 (0, 255, 0);
}

void
gal_blue (void)
{
  gal_rgb888 (0, 0, 255);
}

void
gal_gray (void)
{
  gal_rgb888 (127, 127, 127);
}

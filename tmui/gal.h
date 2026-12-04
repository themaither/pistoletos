#ifndef TMUILIB_GAL_H_INCLUDED
#define TMUILIB_GAL_H_INCLUDED

#include <stdint.h>
#include <stddef.h>
#include <raylib.h>

#ifdef __cplusplus
extern "C"
{
#endif

void gal_clear     (void);
void gal_fill      (void);
void gal_rectangle (int x, int y, int width, int height);

void gal_text (const char *, int x, int y);
int  gal_text_width  (const char *);
int  gal_text_height (const char *);

void gal_black (void);
void gal_white (void);

void gal_red (void);
void gal_green (void);
void gal_blue (void);
void gal_gray (void);
void gal_rgb888 (int r, int g, int b);

void gal_raylib_color (Color color);

int gal_open_png (uint8_t *data, size_t len);
void gal_close_png (int);
void gal_png (int, int x, int y);

#ifdef __cplusplus
}
#endif

#endif /* TMUILIB_GAL_H_INCLUDED */


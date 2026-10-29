/* ui8_II.h: c
Copyright (C) 2026 TheMaither <themaither@gmail.com> */

#ifndef UI8_H_INCLUDED
#define UI8_H_INCLUDED

#include <raylib.h>

#ifdef __cplusplus
extern "C"
{
#endif

/* Controls. */
void ui8_text (const char *text);
void ui8_button (void);
void ui8_center (void);
void ui8_border (void);
void ui8_begin_stack (void);
void ui8_stack (void);
void ui8_hstack (void);
void ui8_create (int desc);

/* Parameters */
void ui8_action (void (*)(int), int note);
void ui8_accent (Color);
void ui8_neutral (Color);
void ui8_light  (Color);
void ui8_dark   (Color);

/* Custom controls parameters */
void ui8_update_fn (void (*)(int d, int x, int y, int width, int height));
void ui8_draw_fn (void (*)(int d, int x, int y, int width, int height));
void ui8_interactive (void);
void ui8_noninteractive (void);
void ui8_min_request_fn (void (*)(int d, int *min_width, int *min_height));

/* Loops */
int ui8_hold (void);
void ui8_update (int d, int x, int y, int width, int height);
void ui8_draw (int d, int x, int y, int width, int height);
void ui8_min_request (int d, int *min_width, int *min_height);
void ui8_select (void);
void ui8_deselect (void);

/* Queries */
int ui8_pressed (int d);

/* Custom */

#ifdef __cplusplus
}
#endif

#endif /* UI8_H_INCLUDED */

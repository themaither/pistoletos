/* ui8_II.h: UI components
Copyright (C) 2026 TheMaither <themaither@gmail.com> */

#ifndef TMUILIB_UI8_H_INCLUDED
#define TMUILIB_UI8_H_INCLUDED

#include <raylib.h>
#include <stdio.h>
#include <tmlib.h>

#ifdef __cplusplus
extern "C"
{
#endif

typedef Color color_t;

/* Default controls. */

/*
   'ui8_text'
*/
void ui8_text (const char *text);

/*
   '* any ui8 control *'
   ( 'ui8_accent' | 'ui8_neutral' )*
   'ui8_button'
*/
void ui8_button (delegate_t action);

/*
   '* any ui8 control *'
   'ui8_center'
*/
void ui8_center (void);

/*
   '* any ui8 control *'
   ( 'ui8_accent' | 'ui8_dark' | 'ui8_light' )*
   'ui8_border'
*/
void ui8_border (void);

void ui8_begin_stack (void);

/*
   'ui8_begin_stack'
   ('* any ui8 control *')+
   'ui8_stack'
*/
void ui8_stack (void);

/*
   'ui8_begin_stack'
   ('* any ui8 control *')+
   'ui8_hstack'
*/
void ui8_hstack (void);

/*
   '* any ui8 control *' ; Primary control
   '* any ui8 control *' ; Appended control which going to be rendered with
                           minimal height
   'ui8_append_top'
*/
void ui8_append_top (void);

/*
   '* any ui8 control *' ; Primary control
   '* any ui8 control *' ; Appended control which going to be rendered with
                           minimal height
   'ui8_append_left'
*/
void ui8_append_left (void);

/*
   '* any ui8 control *' ; Primary control
   '* any ui8 control *' ; Appended control which going to be rendered with
                           minimal height
   'ui8_append_right'
*/
void ui8_append_right (void);

/*
   '* any ui8 control *' ; Primary control
   '* any ui8 control *' ; Appended control which going to be rendered with
                           minimal height
   'ui8_append_bottom'
*/
void ui8_append_bottom (void);


/*
   '* any ui8 control *' ; When condition evaluates to false
   '* any ui8 control *' ; When condition evaluates to true
   'ui8_replace_if'
*/
void ui8_replace_if (int (*condition)(void));

/* Custom controls parameters */
void ui8_update_fn (void (*)(int d, int x, int y, int width, int height));
void ui8_draw_fn (void (*)(int d, int x, int y, int width, int height));
void ui8_interactive (void);
void ui8_noninteractive (void);
void ui8_min_request_fn (void (*)(int d, int *min_width, int *min_height));

/* Custom control implementation interface */
typedef struct {
  int M_descriptor;
  int M_interactive;
  void (*M_update)(int, int, int, int, int);
  void (*M_draw)(int, int, int, int, int);
  void (*M_min_request)(int, int *, int *);
} ui8_control_t;

ui8_control_t ui8_top  (void);
ui8_control_t ui8_pop  (void);
void          ui8_push (ui8_control_t);

int  ui8_iter_mark (void);
void ui8_iter_begin (int mark);
int  ui8_iter_next (ui8_control_t *);
void ui8_iter_kill (int mark);

/* Custom control */

/*
  ( 'ui8_update_fn' | 'ui8_draw_fn' | 'ui8_min_request_fn' |
    'ui8_interactive' | 'ui8_noninteractive' )*
  'ui8_create'
*/
void ui8_create (int desc);

/* Parameters */
void ui8_accent (color_t);
void ui8_neutral (color_t);
void ui8_light  (color_t);
void ui8_dark   (color_t);

/* Creates a handle, which can be used to use ui element at the top of stack. */
int ui8_hold (void);

/* Notes that handle would not be used anymore and can be reused. */
void ui8_drop (int);

void ui8_begin (void);

/* Functions for controls got from 'ui8_hold' */
void ui8_update (int d, int x, int y, int width, int height);
void ui8_draw (int d, int x, int y, int width, int height);
void ui8_min_request (int d, int *min_width, int *min_height);

/* Either updates or draws depending on value of 'sit' variable. */
void ui8 (int d, int x, int y, int width, int height);

/* Returns internal descriptor of an element.  Should only be used
   by code which creates the control, not the user of it. */
int ui8_descriptor (int d);

/* Functions for controls described in ui8_control_t. */
void ui8_cupdate (ui8_control_t, int x, int y, int width, int height);
void ui8_cdraw (ui8_control_t, int x, int y, int width, int height);
void ui8_cmin_request (ui8_control_t, int *min_width, int *min_height);

void ui8_begin_host (void);
void ui8_host (void);

/* Showing ui8. */
void ui8_push_screen (int d);

/* Does this control do important stuff on user input. */
void ui8_select (void);
void ui8_deselect (void);
int ui8_selected (void);

/* Prepare navigation state for next operation. */
void ui8_nav_reset (void);

/* Check if navigation event was handled already. */
int ui8_nav_handled (void);

/* Indicate that you handled navigation event. */
void ui8_nav_handle (void);

/* Queries. */
int ui8_pressed (int d);

/* For specific controls. */

/* Pushes currently defined control to the back of the stack (or hstack)
   control */
extern void ui8_stack_push (int ui8h);

#ifdef __cplusplus
}
#endif

#endif /* TMUILIB_UI8_H_INCLUDED */

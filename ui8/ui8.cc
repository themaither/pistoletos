#include <config.h>

#include "ui8.h"
#include "detail/shared.hh"

#include <stddef.h>
#include <assert.h>
#include <tmlib.h>
#include <tmlib.hh>
#include <tmuilib.h>
#include <gal.h>
#include <hial.h>
#include <vector>


static int S_selected = 0;
static int S_handled = 0;

static stack<ui8_control_t> S_controls;

static ui8_control_t S_numerated[256];
static tmlib::linear_handle_allocator<256> S_numerated_ha;


static void (*S_action)(int) = NULL;
static int S_note = 0;

static void
S_default_accent (void)
{
  gal_rgb888 (25, 99, 187);
}

static void
S_default_neutral (void)
{
  gal_rgb888 (127, 127, 127);
}

static void
S_default_light (void)
{
  gal_rgb888 (255, 255, 255);
}

static void
S_default_dark (void)
{
  gal_rgb888 (0, 0, 0);
}

static color_t S_accent  = S_default_accent;
static color_t S_neutral = S_default_neutral;
static color_t S_light   = S_default_light;
static color_t S_dark    = S_default_dark;

color_t
ui8_color_accent (void)
{
  return S_accent;
}

color_t
ui8_color_neutral (void)
{
  return S_neutral;
}

color_t
ui8_color_light (void)
{
  return S_light;
}

color_t
ui8_color_dark (void)
{
  return S_dark;
}

static void (*S_update)(int, int, int, int, int) = NULL;
static void (*S_draw)(int, int, int, int, int) = NULL;
static void (*S_min_request)(int, int *, int *) = NULL;
static int S_interactive = 1;

static void
args_reset (void)
{
  S_action  = NULL;
  S_note    = 0;
  S_neutral = S_default_neutral;
  S_accent  = S_default_accent;
  S_light   = S_default_light;
  S_dark    = S_default_dark;

  S_update      = NULL;
  S_draw        = NULL;
  S_min_request = NULL;
  S_interactive = 1;
}

void
ui8_args_reset (void)
{
  args_reset ();
}

extern "C" void
ui8_accent (color_t color)
{
  S_accent = color;
}

extern "C" void
ui8_neutral (color_t color)
{
  S_neutral = color;
}

extern "C" void
ui8_light (color_t color)
{
  S_light = color;
}

extern "C" void
ui8_dark (color_t color)
{
  S_dark = color;
}

extern "C" void
ui8_action (void (*action)(int), int note)
{
  S_action = action;
  S_note = note;
}

extern "C" int
ui8_hold (void)
{
  int h = S_numerated_ha.open ();
  assert (h != -1);
  S_numerated[h] = S_controls.top ();
  return h;
}

extern "C" void
ui8_drop (int h)
{
  S_numerated_ha.close (h);
}

extern "C" void
ui8_update (int idx, int x, int y, int width, int height)
{
  ui8_cupdate (S_numerated[idx], x, y, width, height);
}

extern "C" void
ui8_draw (int idx, int x, int y, int width, int height)
{
  ui8_cdraw (S_numerated[idx], x, y, width, height);
}

extern "C" void
ui8_min_request (int idx, int *min_width, int *min_height)
{
  ui8_cmin_request (S_numerated[idx], min_width, min_height);
}

extern "C" int
ui8_pressed (int idx)
{
  /* TODO: do something */
  return 0;
}

extern "C" void
ui8_select (void)
{
  S_selected = 1;
}

extern "C" void
ui8_deselect (void)
{
  S_selected = 0;
}

extern "C" void
ui8_update_fn (void (*fn)(int, int, int, int, int))
{
  S_update = fn;
}

extern "C" void
ui8_draw_fn (void (*fn)(int, int, int, int, int))
{
  S_draw = fn;
}

extern "C" void
ui8_min_request_fn (void (*fn)(int, int *, int *))
{
  S_min_request = fn;
}

extern "C" void
ui8_interactive ()
{
  S_interactive = 1;
}

extern "C" void
ui8_noninteractive ()
{
  S_interactive = 0;
}

extern "C" void
ui8_create (int descriptor)
{
  ui8_control_t ctr;
  ctr.M_descriptor = descriptor;
  ctr.M_update = S_update;
  ctr.M_draw = S_draw;
  ctr.M_min_request = S_min_request;
  ctr.M_interactive = S_interactive;
  S_controls.push (ctr);
  args_reset ();
}

extern "C" ui8_control_t
ui8_top (void)
{
  return S_controls.top ();
}

extern "C" ui8_control_t
ui8_pop (void)
{
  ui8_control_t control = ui8_top ();
  S_controls.pop ();
  return control;
}

extern "C" void
ui8_push (ui8_control_t control)
{
  S_controls.push (control);
}

extern "C" int
ui8_selected (void)
{
  return S_selected;
}

void
ui8_begin (void)
{
  ui8_select ();
}

extern "C" void
ui8_cupdate (ui8_control_t control, int x, int y, int width, int height)
{
  if (control.M_update)
    control.M_update (control.M_descriptor, x, y, width, height);

  ui8_deselect ();
  ui8_nav_reset ();
}

extern "C" void
ui8_cdraw (ui8_control_t control, int x, int y, int width, int height)
{
  if (control.M_draw)
    control.M_draw (control.M_descriptor, x, y, width, height);

  ui8_deselect ();
}

extern "C" void
ui8_cmin_request (ui8_control_t control, int *min_width, int *min_height)
{
  if (control.M_min_request)
    {
      int temp_w;
      int temp_h;
      control.M_min_request (control.M_descriptor, &temp_w, &temp_h);

      if (min_width)
        *min_width = temp_w;

      if (min_height)
        *min_height = temp_h;
    }
  else
    {
      if (min_width)
        *min_width = 8;

      if (min_height)
        *min_height = 8;
    }
}

static int S_iter_pos = -1;

extern "C" int
ui8_iter_mark (void)
{
  return S_controls.next ();
}

extern "C" void
ui8_iter_begin (int mark)
{
  S_iter_pos = mark;
}

extern "C" int
ui8_iter_next (ui8_control_t *out)
{
  if (S_iter_pos >= S_controls.size ())
    return 0;

  assert (("Did you forget to call 'ui8_iter_begin'", S_iter_pos != -1));

  ui8_control_t at = S_controls.at (S_iter_pos++);

  (*out).M_descriptor = at.M_descriptor;
  (*out).M_interactive = at.M_interactive;
  (*out).M_update = at.M_update;
  (*out).M_draw = at.M_draw;
  (*out).M_min_request = at.M_min_request;

  return 1;
}

extern "C" void
ui8_iter_kill (int mark)
{
  int count = S_controls.size () - mark;

  for (size_t i = 0; i < count; ++i)
    {
      S_controls.pop ();
    }
}

extern "C" void
ui8_nav_reset (void)
{
  S_handled = 0;
}

extern "C" int
ui8_nav_handled (void)
{
  return S_handled;
}

extern "C" void
ui8_nav_handle (void)
{
  S_handled = 1;
}

static void
S_ui8_update (int h)
{
  ui8_begin ();
  ui8_update (h, 0, 0, 640, 400);
}

static void
S_ui8_draw (int h)
{
  ui8_begin ();
  ui8_draw (h, 0, 0, 640, 400);
}

static void
S_sh_reset (void)
{
  screen_host_reset = nodelegate ();
  tmui_draw_fn = nodelegate ();
  tmui_update_fn = nodelegate ();
}

static void
S_ui8_select (int h)
{
  screen_host_reset = mkdelegate (S_sh_reset);
  tmui_draw_fn = mkdelegate_note (S_ui8_draw, h);
  tmui_update_fn = mkdelegate_note (S_ui8_update, h);
}

void
ui8_push_screen (int h)
{
  screen_host_push (mkdelegate_note (S_ui8_select, h));
}

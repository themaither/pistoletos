#include <config.h>

#include "ui8_II.h"

#include <stddef.h>
#include <assert.h>
#include <raylib.h>
#include <btn.h>
#include <imath.h>
#include <screen_host.h>

#include <vector>

static void
DrawRectangle3D(int x, int y, int width, int height,
                Color accent, Color light, Color dark)
{
  DrawRectangle (x, y, width, height, accent);

  DrawRectangle (x + width - 2, y, 2, height, dark);
  DrawRectangle (x, y, width, 2, light);

  DrawRectangle (x, y, 2, height, light);
  DrawRectangle (x, y + height - 2, width, 2, dark);
}

template <typename T>
struct stack
{
  T M_stack[256];
  int M_current = -1;

  T &
  top ()
  {
    assert (M_current != -1);
    return M_stack[M_current];
  }

  int
  next ()
  {
    return M_current + 1;
  }

  int
  size ()
  {
    return M_current + 1;
  }

  T &
  at (int idx)
  {
    return M_stack[idx];
  }

  T
  pop ()
  {
    assert (M_current != -1);
    return M_stack[M_current--];
  }

  int
  push (T value)
  {
    M_stack[++M_current] = value;
    return M_current;
  }
};

static int S_selected = 0;
static int S_handled = 0;

static stack<ui8_control_t> S_controls;
static stack<ui8_control_t> S_numerated;

static void (*S_action)(int) = NULL;
static int S_note = 0;
static Color S_accent  = BLUE;
static Color S_neutral = BLACK;
static Color S_light   = WHITE;
static Color S_dark    = BLACK;

static void (*S_update)(int, int, int, int, int) = NULL;
static void (*S_draw)(int, int, int, int, int) = NULL;
static void (*S_min_request)(int, int *, int *) = NULL;
static int S_interactive = 1;

static void
args_reset (void)
{
  S_action  = NULL;
  S_note    = 0;
  S_neutral = GRAY;
  S_accent  = BLUE;
  S_light   = WHITE;
  S_dark    = BLACK;

  S_update      = NULL;
  S_draw        = NULL;
  S_min_request = NULL;
  S_interactive = 1;
}

extern "C" void
ui8_accent (Color color)
{
  S_accent = color;
}

extern "C" void
ui8_neutral (Color color)
{
  S_neutral = color;
}

extern "C" void
ui8_light (Color color)
{
  S_light = color;
}

extern "C" void
ui8_dark (Color color)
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
  return S_numerated.push (S_controls.top ());
}

extern "C" void
ui8_update (int idx, int x, int y, int width, int height)
{
  ui8_cupdate (S_numerated.at (idx), x, y, width, height);
}

extern "C" void
ui8_draw (int idx, int x, int y, int width, int height)
{
  ui8_cdraw (S_numerated.at (idx), x, y, width, height);
}

extern "C" void
ui8_min_request (int idx, int *min_width, int *min_height)
{
  ui8_cmin_request (S_numerated.at (idx), min_width, min_height);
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

extern "C" void
ui8_cupdate (ui8_control_t control, int x, int y, int width, int height)
{
  if (control.M_update)
    control.M_update (control.M_descriptor, x, y, width, height);
}

extern "C" void
ui8_cdraw (ui8_control_t control, int x, int y, int width, int height)
{
  if (control.M_draw)
    control.M_draw (control.M_descriptor, x, y, width, height);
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

static int
screen_update (int d)
{
  ui8_nav_reset ();
  ui8_select ();
  ui8_update (d, 0, 0, 640, 400);
  ui8_deselect ();
  return 0;
}

static void
screen_draw (int d)
{
  ui8_select ();
  ui8_draw (d, 0, 0, 640, 400);
  ui8_deselect ();
}

extern "C" void
ui8_push_screen (int d)
{
  screen_host_push (d, screen_update, screen_draw, NULL);
}

#include "bits/ui8_II/button.hpp"
#include "bits/ui8_II/text.hpp"
#include "bits/ui8_II/center.hpp"
#include "bits/ui8_II/border.hpp"
#include "bits/ui8_II/stack.hpp"
#include "bits/ui8_II/append_top.hpp"
#include "bits/ui8_II/replace_if.hpp"

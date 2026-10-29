#include <config.h>

#include "ui8_II.h"

#include <ui8_II.hpp>
#include <assert.h>
#include <raylib.h>
#include <btn.h>
#include <imath.h>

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

static stack<ui8::control *> S_controls;
static stack<ui8::control *> S_numerated;

static stack<ui8::custom> S_customs;

static stack<ui8::hstack> S_hstacks;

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
  S_numerated.at (idx)->update (x, y, width, height);
}

extern "C" void
ui8_draw (int idx, int x, int y, int width, int height)
{
  S_numerated.at (idx)->draw (x, y, width, height);
}

extern "C" void
ui8_min_request (int idx, int *min_width, int *min_height)
{
  S_numerated.at (idx)->min_request (min_width, min_height);
}

extern "C" void
ui8_hstack (void)
{
  /*
  ui8::hstack st;
  for (size_t i = S_stack_beginings.top (); i < S_controls.size (); ++i)
    {
      st.push (*S_controls.at (i));
    }

  while (S_controls.size () != S_stack_beginings.top ())
    {
      S_controls.pop ();
    }

  S_stack_beginings.pop ();

  S_hstacks.push (st);
  S_controls.push (&S_hstacks.top ());
  args_reset ();
  */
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
  ui8::selected = 1;
}

extern "C" void
ui8_deselect (void)
{
  ui8::selected = 0;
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
  ui8::custom ctr;
  ctr.M_descriptor = descriptor;
  ctr.M_update = S_update;
  ctr.M_draw = S_draw;
  ctr.M_min_request = S_min_request;
  ctr.M_interactive = S_interactive;
  S_customs.push (ctr);
  S_controls.push (&S_customs.top ());
  args_reset ();
}

extern "C" ui8_control_t
ui8_top (void)
{
  ui8_control_t control;
  ui8::control *top = S_controls.top ();
  ui8::custom *custom = dynamic_cast<ui8::custom *> (top);
  control.M_descriptor = custom->M_descriptor;
  control.M_interactive = custom->M_interactive;
  control.M_update = custom->M_update;
  control.M_draw = custom->M_draw;
  control.M_min_request = custom->M_min_request;
  return control;
}

extern "C" ui8_control_t
ui8_pop (void)
{
  ui8_control_t control = ui8_top ();
  S_controls.pop ();
  return control;
}

extern "C" int
ui8_selected (void)
{
  return ui8::selected;
}

void
ui8_cupdate (ui8_control_t control, int x, int y, int width, int height)
{
  if (control.M_update)
    control.M_update (control.M_descriptor, x, y, width, height);
}

void
ui8_cdraw (ui8_control_t control, int x, int y, int width, int height)
{
  if (control.M_draw)
    control.M_draw (control.M_descriptor, x, y, width, height);
}

void
ui8_cmin_request (ui8_control_t control, int *min_width, int *min_height)
{
  if (control.M_min_request)
    {
      control.M_min_request (control.M_descriptor, min_width, min_height);
    }
  else
    {
      *min_width = 8;
      *min_height = 8;
    }
}

static int S_iter_pos = -1;

int
ui8_iter_mark (void)
{
  return S_controls.next ();
}

void
ui8_iter_begin (int mark)
{
  S_iter_pos = mark;
}

int
ui8_iter_next (ui8_control_t *out)
{
  if (S_iter_pos >= S_controls.size ())
    return 0;

  assert (("Did you forget to call 'ui8_iter_begin'", S_iter_pos != -1));

  ui8::control *at = S_controls.at (S_iter_pos++);
  ui8::custom *custom = dynamic_cast<ui8::custom *> (at);

  (*out).M_descriptor = custom->M_descriptor;
  (*out).M_interactive = custom->M_interactive;
  (*out).M_update = custom->M_update;
  (*out).M_draw = custom->M_draw;
  (*out).M_min_request = custom->M_min_request;

  return 1;
}

void
ui8_iter_kill (int mark)
{
  int count = S_controls.size () - mark;

  for (size_t i = 0; i < count; ++i)
    {
      S_controls.pop ();
    }
}

#include "ui8_II_button.hpp"
#include "ui8_II_text.hpp"
#include "ui8_II_center.hpp"
#include "ui8_II_border.hpp"
#include "ui8_II_stack.hpp"

#include <config.h>

#include "ui8_II.h"

#include <ui8_II.hpp>
#include <assert.h>
#include <raylib.h>
#include <btn.h>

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
static stack<ui8::text> S_texts;

struct button
{
  ui8_control_t M_control;
  int M_pressed;
  int M_note;
  Color M_neutral;
  Color M_accent;
  void (*M_action)(int);
};

static stack<struct button> S_c_buttons;
static stack<ui8::button_container> S_buttons;
static stack<ui8::center> S_centers;
static stack<ui8::border> S_borders;
static stack<ui8::custom> S_customs;

static stack<int> S_stack_beginings;
static stack<ui8::stack> S_stacks;
static stack<ui8::hstack> S_hstacks;

static void (*S_action)(int) = NULL;
static int S_note = 0;
static Color S_accent  = BLUE;
static Color S_neutral = BLACK;
static Color S_light   = WHITE;
static Color S_dark    = BLACK;

void (*S_update)(int, int, int, int, int) = NULL;
void (*S_draw)(int, int, int, int, int) = NULL;
void (*S_min_request)(int, int *, int *) = NULL;
int S_interactive = 1;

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

static void
ui8_text_draw (int desc, int x, int y, int width, int height)
{
  S_texts.at (desc).draw (x, y, width, height);
}

static void
ui8_text_min_request (int desc, int *mx, int *my)
{
  S_texts.at (desc).min_request (mx, my);
}

extern "C" void
ui8_text (const char *txt)
{
  ui8::text text;
  ui8::custom c;
  text.set_text (txt);
  int desc = S_texts.push (text);

  ui8_noninteractive ();
  ui8_draw_fn (ui8_text_draw);
  ui8_min_request_fn (ui8_text_min_request);
  ui8_create (desc);

  args_reset ();
}

static void
ui8_button_update (int desc, int x, int y, int width, int height)
{
  ui8_control_t control = S_c_buttons.at (desc).M_control;

  if (ui8::selected && IsBtnPressed () && S_c_buttons.at (desc).M_action)
    {
      S_c_buttons.at (desc).M_action (S_c_buttons.at (desc).M_note);
    }

  if (control.M_update)
    control.M_update (control.M_descriptor, x + 4, y + 4, width - 8, height - 8);
}

static void
ui8_button_draw (int desc, int x, int y, int width, int height)
{
  ui8_control_t control = S_c_buttons.at (desc).M_control;

  if (ui8_selected () && IsBtnDown ())
    DrawRectangle3D (x, y, width, height, S_c_buttons.at (desc).M_accent, BLACK, WHITE);
  else if (ui8_selected ())
    DrawRectangle3D (x, y, width, height, S_c_buttons.at (desc).M_accent, WHITE, BLACK);
  else
    DrawRectangle3D (x, y, width, height, S_c_buttons.at (desc).M_neutral, WHITE, BLACK);

  if (control.M_draw)
    control.M_draw (control.M_descriptor, x + 4, y + 4, width - 8, height - 8);
}

static void
ui8_button_min_request (int desc, int *mx, int *my)
{
  ui8_control_t control = S_c_buttons.at (desc).M_control;

  int width = 0;
  int height = 0;

  if (control.M_min_request)
    control.M_min_request(control.M_descriptor, &width, &height);

  *mx = width + 8;
  *my = height + 8;
}

extern "C" void
ui8_button (void)
{
  struct button btn;
  btn.M_control = ui8_pop ();
  btn.M_action = S_action;
  btn.M_note = S_note;
  btn.M_accent = S_accent;
  btn.M_neutral = S_neutral;
  int desc = S_c_buttons.push (btn);
    ui8_update_fn (ui8_button_update);
    ui8_draw_fn (ui8_button_draw);
    ui8_min_request_fn (ui8_button_min_request);
  ui8_create (desc);

#if 0
  ui8::button_container btn;
  btn.M_control = S_controls.pop ();
  btn.M_action  = S_action;
  btn.M_note  = S_note;
  btn.M_accent = S_accent;
  btn.M_neutral = S_neutral;
  S_buttons.push (btn);
  S_controls.push (&S_buttons.top ());
  args_reset ();
#endif
}

extern "C" void
ui8_center (void)
{
  ui8::center ctr;
  ctr.M_control = S_controls.pop ();
  S_centers.push (ctr);
  S_controls.push (&S_centers.top ());
  args_reset ();
}

extern "C" void
ui8_border (void)
{
  ui8::border ctr;
  ctr.accent_color (S_accent);
  ctr.light_color (S_light);
  ctr.dark_color (S_dark);
  ctr.M_control = S_controls.pop ();
  S_borders.push (ctr);
  S_controls.push (&S_borders.top ());
  args_reset ();
}

extern "C" void
ui8_begin_stack (void)
{
  S_stack_beginings.push (S_controls.next ());
}

extern "C" void
ui8_stack (void)
{
  ui8::stack st;
  for (size_t i = S_stack_beginings.top (); i < S_controls.size (); ++i)
    {
      st.push (*S_controls.at (i));
    }

  while (S_controls.size () != S_stack_beginings.top ())
    {
      S_controls.pop ();
    }

  S_stack_beginings.pop ();

  S_stacks.push (st);
  S_controls.push (&S_stacks.top ());
  args_reset ();
}

extern "C" void
ui8_hstack (void)
{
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
}

extern "C" int
ui8_pressed (int idx)
{
  return dynamic_cast<ui8::button_container *> (S_numerated.at (idx))->pressed ();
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
  ui8::custom *custom = dynamic_cast<ui8::custom *> (S_controls.top ());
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

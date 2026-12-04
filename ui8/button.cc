#include <config.h>

#include "ui8.h"
#include "detail/shared.hh"

#include <assert.h>
#include <gal.h>
#include <hial.h>

struct button
{
  ui8_control_t M_control;
  delegate_t M_action;
  int M_pressed;
  color_t M_neutral;
  color_t M_accent;
};

static stack<struct button> S_c_buttons;

static void
ui8_button_update (int desc, int x, int y, int width, int height)
{
  ui8_control_t control = S_c_buttons.at (desc).M_control;

  if (ui8_selected () && hial_released ())
    {
      delegate_call (S_c_buttons.at (desc).M_action);
    }

  ui8_cupdate (control, x + 4, y + 4, width - 8, height - 8);
}

static void
ui8_button_draw (int desc, int x, int y, int width, int height)
{
  ui8_control_t control = S_c_buttons.at (desc).M_control;

  if (ui8_selected () && hial_held ())
    DrawRectangle3D (x, y, width, height, S_c_buttons.at (desc).M_accent, gal_black, gal_white);
  else if (ui8_selected ())
    DrawRectangle3D (x, y, width, height, S_c_buttons.at (desc).M_accent, gal_white, gal_black);
  else
    DrawRectangle3D (x, y, width, height, S_c_buttons.at (desc).M_neutral, gal_white, gal_black);

  ui8_cdraw (control, x + 4, y + 4, width - 8, height - 8);
}

static void
ui8_button_min_request (int desc, int *mx, int *my)
{
  ui8_control_t control = S_c_buttons.at (desc).M_control;

  int width = 0;
  int height = 0;

  ui8_cmin_request (control, &width, &height);

  *mx = width + 8;
  *my = height + 8;
}

extern "C" void
ui8_button (delegate_t action)
{
  struct button btn;
  btn.M_control = ui8_pop ();
  btn.M_action = action;
  btn.M_accent = ui8_color_accent ();
  btn.M_neutral = ui8_color_neutral ();
  int desc = S_c_buttons.push (btn);
    ui8_update_fn (ui8_button_update);
    ui8_draw_fn (ui8_button_draw);
    ui8_min_request_fn (ui8_button_min_request);
  ui8_create (desc);
  ui8_args_reset ();
}

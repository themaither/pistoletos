#include <config.h>

#include "ui8.h"
#include "detail/shared.hh"

#include <assert.h>

struct center
{
  ui8_control_t M_control;
};

static stack<struct center> S_c_centers;

static void
ui8_center_update (int desc, int x, int y, int width, int height)
{
  struct center &self = S_c_centers.at (desc);
  ui8_control_t control = self.M_control;

  int cwidth;
  int cheight;

  ui8_cmin_request (control, &cwidth, &cheight);

  ui8_cupdate (control, x + (width - cwidth) / 2,
               y + (height - cheight) / 2,
               cwidth, cheight);
}

static void
ui8_center_draw (int desc, int x, int y, int width, int height)
{
  struct center &self = S_c_centers.at (desc);
  ui8_control_t control = self.M_control;

  int cwidth;
  int cheight;

  ui8_cmin_request (control, &cwidth, &cheight);

  ui8_cdraw (control, x + (width - cwidth) / 2,
                      y + (height - cheight) / 2,
                      cwidth, cheight);
}

static void
ui8_center_min_request (int desc, int *req_width, int *req_height)
{
  struct center &self = S_c_centers.at (desc);
  ui8_control_t control = self.M_control;

  int cwidth;
  int cheight;

  ui8_cmin_request (control, &cwidth, &cheight);

  *req_width = cwidth;
  *req_height = cheight;
}

extern "C" void
ui8_center (void)
{
  struct center btn;
  btn.M_control = ui8_pop ();
  int desc = S_c_centers.push (btn);
    if (btn.M_control.M_interactive)
      ui8_interactive ();
    else
      ui8_noninteractive ();
    ui8_update_fn (ui8_center_update);
    ui8_draw_fn (ui8_center_draw);
    ui8_min_request_fn (ui8_center_min_request);
  ui8_create (desc);
  ui8_args_reset ();
}

#include <config.h>

#include "ui8.h"
#include "detail/shared.hh"

#include <assert.h>

struct replace_if
{
  int (*M_condition)(void);
  ui8_control_t M_true;
  ui8_control_t M_false;
};

static stack<struct replace_if> S_replace_ifs;

static void
ui8_replace_if_update (int desc, int x, int y, int width, int height)
{
  struct replace_if &self = S_replace_ifs.at (desc);

  if (self.M_condition ())
    ui8_cupdate (self.M_true, x, y, width, height);
  else
    ui8_cupdate (self.M_false, x, y, width, height);
}

static void
ui8_replace_if_draw (int desc, int x, int y, int width, int height)
{
  struct replace_if &self = S_replace_ifs.at (desc);

  if (self.M_condition ())
    ui8_cdraw (self.M_true, x, y, width, height);
  else
    ui8_cdraw (self.M_false, x, y, width, height);
}

static void
ui8_replace_if_min_request (int desc, int *min_width, int *min_height)
{
  struct replace_if &self = S_replace_ifs.at (desc);

  int cwidth;
  int cheight;

  int width = 0;
  int height = 0;

  ui8_cmin_request (self.M_true, &cwidth, &cheight);
  width = max (width, cwidth);
  height = max (height, cheight);

  ui8_cmin_request (self.M_false, &cwidth, &cheight);
  width = max (width, cwidth);
  height = max (height, cheight);

  *min_width = width;
  *min_height = height;
}

void
ui8_replace_if (int (*condition)(void))
{
  struct replace_if self;

  self.M_true = ui8_pop ();
  self.M_false = ui8_pop ();
  self.M_condition = condition;

  int desc = S_replace_ifs.push (self);

    ui8_noninteractive ();
    if (self.M_false.M_interactive)
      ui8_interactive ();
    if (self.M_true.M_interactive)
      ui8_interactive ();
    ui8_update_fn (ui8_replace_if_update);
    ui8_draw_fn (ui8_replace_if_draw);
    ui8_min_request_fn (ui8_replace_if_min_request);
  ui8_create (desc);
}

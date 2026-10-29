#include <progmsg.h>

struct border
{
  ui8_control_t M_control;
  Color M_accent;
  Color M_light;
  Color M_dark;
};

static stack<struct border> S_c_borders;

static void
ui8_border_update (int desc, int x, int y, int width, int height)
{
  struct border &self = S_c_borders.at (desc);
  ui8_control_t control = self.M_control;

  ui8_cupdate (control, x + 4, y + 4, width - 8, height - 8);
}

static void
ui8_border_draw (int desc, int x, int y, int width, int height)
{
  struct border &self = S_c_borders.at (desc);
  ui8_control_t control = self.M_control;

  DrawRectangle3D (x, y, width, height,
                   self.M_accent, self.M_light, self.M_dark);
  ui8_cdraw (control, x + 4, y + 4, width - 8, height - 8);
}

static void
ui8_border_min_request (int desc, int *req_width, int *req_height)
{
  struct border &self = S_c_borders.at (desc);
  ui8_control_t control = self.M_control;

  int cwidth;
  int cheight;

  ui8_cmin_request (control, &cwidth, &cheight);

  *req_width = cwidth + 8;
  *req_height = cheight + 8;
}

extern "C" void
ui8_border (void)
{
  struct border btn;
  btn.M_control = ui8_pop ();
  btn.M_accent = S_accent;
  btn.M_dark = S_dark;
  btn.M_light = S_light;
  int desc = S_c_borders.push (btn);
    if (btn.M_control.M_interactive)
      ui8_interactive ();
    else
      ui8_noninteractive ();
    ui8_update_fn (ui8_border_update);
    ui8_draw_fn (ui8_border_draw);
    ui8_min_request_fn (ui8_border_min_request);
  ui8_create (desc);
  args_reset ();
}

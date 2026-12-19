#include <config.h>

#include "ui8.h"
#include "detail/shared.hh"

#include <assert.h>
#include <hial.h>
#include <vector>

struct cont_stack
{
  std::vector<ui8_control_t> M_controls;
  std::vector<int> M_selids;
  int M_whaton = 0;
  int M_whaton_cap = 0;
  int M_orientation = 0;
};

static stack<struct cont_stack> S_c_stacks;
static stack<int> S_stack_beginings;

extern "C" void
ui8_begin_stack (void)
{
  S_stack_beginings.push (ui8_iter_mark ());
}

static void
ui8_stack_update (int desc, int x, int y, int width, int height)
{
  struct cont_stack &self = S_c_stacks.at (desc);

  int forward_dir;
  int backward_dir;

  if (self.M_orientation == 0)
    {
      forward_dir = HIAL_DIR_DOWN;
      backward_dir = HIAL_DIR_UP;
    }
  else
    {
      forward_dir = HIAL_DIR_RIGHT;
      backward_dir = HIAL_DIR_LEFT;
    }

  int selected = ui8_selected ();
  ui8_deselect ();

  int xofs = 0;
  int yofs = 0;

  for (size_t i = 0; i < self.M_controls.size (); ++i)
    {
      if (selected && self.M_whaton == self.M_selids[i])
        {
          ui8_select ();
        }

      int control_width = width;
      int control_height = height;

      if (self.M_orientation == 0)
        control_height /= self.M_controls.size ();
      else
        control_width /= self.M_controls.size ();

      if (self.M_controls[i].M_interactive && hial_mouse ())
      if (hial_mouse_x () > x + xofs)
      if (hial_mouse_x () < x + xofs + control_width)
      if (hial_mouse_y () > y + yofs)
      if (hial_mouse_y () < y + yofs + control_height)
        {
          self.M_whaton = self.M_selids[i];
        }

      ui8_cupdate (self.M_controls[i],
                   x + xofs, y + yofs, control_width, control_height);

      ui8_deselect ();

      if (self.M_orientation == 0)
        yofs += control_height;
      else
        xofs += control_width;
    }

  if (!ui8_nav_handled () && selected && hial_dir_pressed (forward_dir))
    {
      if (self.M_whaton != self.M_whaton_cap - 1)
      {
        ++self.M_whaton;
        ui8_nav_handle ();
      }
    }

  if (!ui8_nav_handled () && selected && hial_dir_pressed (backward_dir))
    {
      if (self.M_whaton != 0)
      {
        --self.M_whaton;
        ui8_nav_handle ();
      }
    }

  self.M_whaton = clamp (self.M_whaton, 0, self.M_whaton_cap - 1);
}

static void
ui8_stack_draw (int desc, int x, int y, int width, int height)
{
  struct cont_stack &self = S_c_stacks.at (desc);

  int selected = ui8_selected ();
  ui8_deselect ();

  int yofs = 0;
  int xofs = 0;

  for (size_t i = 0; i < self.M_controls.size (); ++i)
    {
      if (selected && self.M_whaton == self.M_selids[i])
        {
          ui8_select ();
        }

      int control_width = width;
      int control_height = height;

      if (self.M_orientation == 0)
        control_height /= self.M_controls.size ();
      else
        control_width /= self.M_controls.size ();

      ui8_cdraw (self.M_controls[i],
                 x + xofs, y + yofs, control_width, control_height);
      ui8_deselect ();

      if (self.M_orientation == 0)
        yofs += control_height;
      else
        xofs += control_width;
    }
}

static void
ui8_stack_min_request (int desc, int *req_width, int *req_height)
{
  struct cont_stack &self = S_c_stacks.at (desc);

  int width;
  int height;

  int twidth = 0;
  int theight = 0;

  for (size_t i = 0; i < self.M_controls.size (); ++i)
    {
      ui8_cmin_request (self.M_controls[i], &width, &height);
      twidth = max (twidth, width);
      theight = max (theight, height);
    }

  *req_width = twidth;
  *req_height = theight;

  if (self.M_orientation == 0)
    *req_height *= self.M_controls.size ();
  else
    *req_width *= self.M_controls.size ();
}

extern "C" void
ui8_stack (void)
{
  struct cont_stack c;
  ui8_control_t control;

  c.M_whaton = 0;
  c.M_whaton_cap = 0;
  c.M_orientation = 0;

  int begin = S_stack_beginings.pop ();
  ui8_iter_begin (begin);

  while (ui8_iter_next (&control))
    {
      c.M_controls.push_back (control);
      if (control.M_interactive)
        {
          c.M_selids.push_back (c.M_whaton_cap);
          ++c.M_whaton_cap;
        }
      else
        {
          c.M_selids.push_back (-1);
        }
    }

  ui8_iter_kill (begin);

  int desc = S_c_stacks.push (c);
    ui8_update_fn (ui8_stack_update);
    ui8_draw_fn (ui8_stack_draw);
    ui8_min_request_fn (ui8_stack_min_request);
  ui8_create (desc);
  ui8_args_reset ();
}

extern "C" void
ui8_hstack (void)
{
  struct cont_stack c;
  ui8_control_t control;

  c.M_whaton = 0;
  c.M_whaton_cap = 0;
  c.M_orientation = 1;

  int begin = S_stack_beginings.pop ();
  ui8_iter_begin (begin);

  while (ui8_iter_next (&control))
    {
      c.M_controls.push_back (control);
      if (control.M_interactive)
        {
          c.M_selids.push_back (c.M_whaton_cap);
          ++c.M_whaton_cap;
        }
      else
        {
          c.M_selids.push_back (-1);
        }
    }

  ui8_iter_kill (begin);

  int desc = S_c_stacks.push (c);
    ui8_update_fn (ui8_stack_update);
    ui8_draw_fn (ui8_stack_draw);
    ui8_min_request_fn (ui8_stack_min_request);
  ui8_create (desc);
  ui8_args_reset ();
}

extern "C" void
ui8_stack_push (int ui8h)
{
  struct cont_stack &self = S_c_stacks.at (ui8_descriptor (ui8h));
  ui8_control_t control = ui8_pop ();
  self.M_controls.push_back (control);
  if (control.M_interactive)
    {
      self.M_selids.push_back (self.M_whaton_cap);
      ++self.M_whaton_cap;
    }
  else
    {
      self.M_selids.push_back (-1);
    }
}

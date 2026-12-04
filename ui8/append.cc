#include <config.h>

#include "ui8.h"
#include "detail/shared.hh"

#include <hial.h>

#include <assert.h>

struct append
{
  ui8_control_t M_appended;
  ui8_control_t M_primary;
  int M_whaton = 0;
  int M_orientation = 0;
  int M_order = 0;
  int M_interactive_count = 0;
};

static stack<struct append> S_appends;

static void
ui8_append_update (int desc, int x, int y, int width, int height)
{
  int selected = ui8_selected ();
  struct append &self = S_appends.at (desc);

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

  int aheight = 0;
  int awidth = 0;

  if (self.M_orientation == 0)
    ui8_cmin_request (self.M_appended, NULL, &aheight);
  else
    ui8_cmin_request (self.M_appended, &awidth, NULL);

  int appended_width;
  int appended_height;

  if (self.M_orientation == 0)
    {
      appended_width = width;
      appended_height = aheight;
    }
  else
    {
      appended_width = awidth;
      appended_height = height;
    }

  ui8_deselect ();
  if (self.M_order == 0)
    {
      if (self.M_interactive_count == 2 &&  hial_mouse ())
      if (hial_mouse_x () > x)
      if (hial_mouse_x () < x + appended_width)
      if (hial_mouse_y () > y)
      if (hial_mouse_y () < y + appended_height)
        {
          self.M_whaton = 0;
        }

      if (selected && self.M_whaton == 0)
        ui8_select ();
      ui8_cupdate (self.M_appended, x, y, appended_width, appended_height);

      if (self.M_interactive_count == 2 &&  hial_mouse ())
      if (hial_mouse_x () > x + awidth)
      if (hial_mouse_x () < x + width)
      if (hial_mouse_y () > y + aheight)
      if (hial_mouse_y () < y + height)
        {
          self.M_whaton = 1;
        }

      if (selected && self.M_whaton == 1)
        ui8_select ();
      ui8_cupdate (self.M_primary, x + awidth, y + aheight, width - awidth, height - aheight);
    }
  else
    {
      if (self.M_interactive_count == 2 &&  hial_mouse ())
      if (hial_mouse_x () > x)
      if (hial_mouse_x () < x + width - awidth)
      if (hial_mouse_y () > y)
      if (hial_mouse_y () < y + height - aheight)
        {
          self.M_whaton = 0;
        }

      if (selected && self.M_whaton == 0)
        ui8_select ();
      ui8_cupdate (self.M_primary, x, y, width - awidth, height - aheight);

      if (selected && self.M_whaton == 1)
        ui8_select ();
      int cwidth = width - awidth;
      int cheight = height - aheight;
      if (awidth == 0)
        cwidth = 0;
      if (aheight == 0)
        cheight = 0;

      if (self.M_interactive_count == 2 &&  hial_mouse ())
      if (hial_mouse_x () > x + cwidth)
      if (hial_mouse_x () < x + cwidth + appended_width)
      if (hial_mouse_y () > y + cheight)
      if (hial_mouse_y () < y + cheight + appended_height)
        {
          self.M_whaton = 1;
        }

      ui8_cupdate (self.M_appended, x + cwidth, y + cheight, appended_width, appended_height);
    }

  if (self.M_interactive_count == 2 && !ui8_nav_handled () && selected)
    {
      if (hial_dir_pressed (forward_dir))
        {
          if (self.M_whaton != 1)
            {
              ++self.M_whaton;
              ui8_nav_handle ();
            }
        }

      if (hial_dir_pressed (backward_dir))
        {
          if (self.M_whaton != 0)
            {
              --self.M_whaton;
              ui8_nav_handle ();
            }
        }
    }

  self.M_whaton = clamp (self.M_whaton, 0, 1);
  if (selected)
    {
      ui8_select ();
    }
  else
    {
      ui8_deselect ();
    }
}

static void
ui8_append_draw (int desc, int x, int y, int width, int height)
{
  int selected = ui8_selected ();
  struct append &self = S_appends.at (desc);

  int aheight = 0;
  int awidth = 0;

  if (self.M_orientation == 0)
    ui8_cmin_request (self.M_appended, NULL, &aheight);
  else
    ui8_cmin_request (self.M_appended, &awidth, NULL);

  int cheight = 0;
  int cwidth = 0;

  ui8_deselect ();

  int appended_width;
  int appended_height;

  if (self.M_orientation == 0)
    {
      appended_width = width;
      appended_height = aheight;
    }
  else
    {
      appended_width = awidth;
      appended_height = height;
    }

  if (self.M_order == 0)
    {
      if (selected && self.M_whaton == 0)
        ui8_select ();
      ui8_cdraw (self.M_appended, x, y, appended_width, appended_height);

      if (selected && self.M_whaton == 1)
        ui8_select ();
      ui8_cdraw (self.M_primary, x + awidth, y + aheight, width - awidth, height - aheight);
    }
  else
    {
      if (selected && self.M_whaton == 0)
        ui8_select ();
      ui8_cdraw (self.M_primary, x, y, width - awidth, height - aheight);

      if (selected && self.M_whaton == 1)
        ui8_select ();
      int cwidth = width - awidth;
      int cheight = height - aheight;
      if (awidth == 0)
        cwidth = 0;
      if (aheight == 0)
        cheight = 0;
      ui8_cdraw (self.M_appended, x + cwidth, y + cheight, appended_width, appended_height);
    }
}

static void
ui8_append_min_request (int desc, int *min_width, int *min_height)
{
  struct append &self = S_appends.at (desc);

  int cwidth;
  int cheight;

  int width = 0;
  int height = 0;

  ui8_cmin_request (self.M_primary, &cwidth, &cheight);
  if (self.M_orientation == 0)
    {
      width = max (width, cwidth);
      height += cheight;
    }
  else
    {
      width += cwidth;
      height = max (height, cheight);
    }

  ui8_cmin_request (self.M_appended, &cwidth, &cheight);

  if (self.M_orientation == 0)
    {
      width = max (width, cwidth);
      height += cheight;
    }
  else
    {
      width += cwidth;
      height = max (height, cheight);
    }

  *min_width = width;
  *min_height = height;
}

void
ui8_append_top (void)
{
  struct append self;

  self.M_appended = ui8_pop ();
  self.M_primary = ui8_pop ();
  self.M_whaton = 0;
  self.M_orientation = 0;
  self.M_order = 0;

  if (self.M_primary.M_interactive)
    {
      self.M_whaton = 1;
      ++self.M_interactive_count;
    }
  if (self.M_appended.M_interactive)
    {
      self.M_whaton = 0;
      ++self.M_interactive_count;
    }

  int desc = S_appends.push (self);

    ui8_noninteractive ();
    if (self.M_primary.M_interactive)
      ui8_interactive ();
    if (self.M_appended.M_interactive)
      ui8_interactive ();
    ui8_update_fn (ui8_append_update);
    ui8_draw_fn (ui8_append_draw);
    ui8_min_request_fn (ui8_append_min_request);
  ui8_create (desc);
}

void
ui8_append_left (void)
{
  struct append self;

  self.M_appended = ui8_pop ();
  self.M_primary = ui8_pop ();
  self.M_whaton = 0;
  self.M_orientation = 1;
  self.M_order = 0;

  if (self.M_primary.M_interactive)
    {
      self.M_whaton = 1;
      ++self.M_interactive_count;
    }
  if (self.M_appended.M_interactive)
    {
      self.M_whaton = 0;
      ++self.M_interactive_count;
    }

  int desc = S_appends.push (self);

    ui8_noninteractive ();
    if (self.M_primary.M_interactive)
      ui8_interactive ();
    if (self.M_appended.M_interactive)
      ui8_interactive ();
    ui8_update_fn (ui8_append_update);
    ui8_draw_fn (ui8_append_draw);
    ui8_min_request_fn (ui8_append_min_request);
  ui8_create (desc);
}

void
ui8_append_right (void)
{
  struct append self;

  self.M_appended = ui8_pop ();
  self.M_primary = ui8_pop ();
  self.M_whaton = 0;
  self.M_orientation = 1;
  self.M_order = 1;

  if (self.M_appended.M_interactive)
    {
      self.M_whaton = 1;
      ++self.M_interactive_count;
    }
  if (self.M_primary.M_interactive)
    {
      self.M_whaton = 0;
      ++self.M_interactive_count;
    }

  int desc = S_appends.push (self);

    ui8_noninteractive ();
    if (self.M_primary.M_interactive)
      ui8_interactive ();
    if (self.M_appended.M_interactive)
      ui8_interactive ();
    ui8_update_fn (ui8_append_update);
    ui8_draw_fn (ui8_append_draw);
    ui8_min_request_fn (ui8_append_min_request);
  ui8_create (desc);
}

void
ui8_append_bottom (void)
{
  struct append self;

  self.M_appended = ui8_pop ();
  self.M_primary = ui8_pop ();
  self.M_whaton = 0;
  self.M_orientation = 0;
  self.M_order = 1;

  if (self.M_appended.M_interactive)
    {
      self.M_whaton = 1;
      ++self.M_interactive_count;
    }
  if (self.M_primary.M_interactive)
    {
      self.M_whaton = 0;
      ++self.M_interactive_count;
    }

  int desc = S_appends.push (self);

    ui8_noninteractive ();
    if (self.M_primary.M_interactive)
      ui8_interactive ();
    if (self.M_appended.M_interactive)
      ui8_interactive ();
    ui8_update_fn (ui8_append_update);
    ui8_draw_fn (ui8_append_draw);
    ui8_min_request_fn (ui8_append_min_request);
  ui8_create (desc);
}

struct append
{
  ui8_control_t M_appended;
  ui8_control_t M_primary;
  int M_whaton = 0;
};

static stack<struct append> S_appends;

static void
ui8_append_top_update (int desc, int x, int y, int width, int height)
{
  int selected = ui8_selected ();
  S_handled = 0;
  struct append &self = S_appends.at (desc);

  int nowhaton = !self.M_primary.M_interactive
    || !self.M_appended.M_interactive;

  if (!self.M_primary.M_interactive)
    self.M_whaton = 0;

  if (!self.M_appended.M_interactive)
    self.M_whaton = 1;

  int aheight;

  ui8_cmin_request (self.M_appended, NULL, &aheight);

  if (!nowhaton && UsingMouse ())
    {
      int mx = GetMouseX ();
      int my = GetMouseY ();

      if (mx >= x && mx <= x + width)
        if (my >= y && my <= y + aheight)
        {
          self.M_whaton = 0;
        }

      if (mx >= x && mx <= x + width)
        if (my >= y + aheight && my <= y + height)
        {
          self.M_whaton = 1;
        }
    }

  ui8_deselect ();
  if (selected && self.M_whaton == 0)
    ui8_select ();
  ui8_cupdate (self.M_appended, x, y, width, aheight);
  ui8_deselect ();

  if (selected && self.M_whaton == 1)
    ui8_select ();
  ui8_cupdate (self.M_primary, x, y + aheight, width, height - aheight);
  ui8_deselect ();

  if (!nowhaton && !S_handled && selected)
    {
      if (IsDirectionPressed (BTN_DIRECTION_DOWN))
        {
          if (self.M_whaton != 1)
            {
              BtnAbort ();
              ++self.M_whaton;
              ui8_nav_handle ();
            }
        }

      if (IsDirectionPressed (BTN_DIRECTION_UP))
        {
          if (self.M_whaton != 0)
            {
              BtnAbort ();
              --self.M_whaton;
              ui8_nav_handle ();
            }
        }
    }

  self.M_whaton = clamp (self.M_whaton, 0, 1);
  S_selected = selected;
}

static void
ui8_append_top_draw (int desc, int x, int y, int width, int height)
{
  int selected = ui8_selected ();
  struct append &self = S_appends.at (desc);

  int aheight;

  ui8_cmin_request (self.M_appended, NULL, &aheight);

  ui8_deselect ();
  if (selected && self.M_whaton == 0)
    ui8_select ();
  ui8_cdraw (self.M_appended, x, y, width, aheight);
  ui8_deselect ();

  if (selected && self.M_whaton == 1)
    ui8_select ();
  ui8_cdraw (self.M_primary, x, y + aheight, width, height - aheight);
  ui8_deselect ();
}

static void
ui8_append_top_min_request (int desc, int *min_width, int *min_height)
{
  struct append &self = S_appends.at (desc);

  int cwidth;
  int cheight;

  int width = 0;
  int height = 0;

  ui8_cmin_request (self.M_primary, &cwidth, &cheight);
  width = max (width, cwidth);
  height += cheight;

  ui8_cmin_request (self.M_appended, &cwidth, &cheight);
  width = max (width, cwidth);
  height += cheight;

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

  if (!self.M_appended.M_interactive)
    self.M_whaton = 1;

  int desc = S_appends.push (self);

    ui8_noninteractive ();
    if (self.M_primary.M_interactive)
      ui8_interactive ();
    if (self.M_appended.M_interactive)
      ui8_interactive ();
    ui8_update_fn (ui8_append_top_update);
    ui8_draw_fn (ui8_append_top_draw);
    ui8_min_request_fn (ui8_append_top_min_request);
  ui8_create (desc);
}

struct cont_stack
{
  std::vector<ui8_control_t> M_controls;
  std::vector<int> M_selids;
  int M_whaton = 0;
  int M_whaton_cap = 0;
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

  int selected = S_selected;
  S_selected = 0;

  int yofs = 0;

  for (size_t i = 0; i < self.M_controls.size (); ++i)
    {
      if (UsingMouse ())
        {
          int mx = GetMouseX ();
          int my = GetMouseY ();

          if (mx >= x && mx <= x + width)
            if (my >= y + yofs && my <= y + yofs + height / self.M_controls.size ())
            {
              self.M_whaton = self.M_selids[i];
            }
        }

      if (selected && self.M_whaton == self.M_selids[i])
        {
          S_selected = 1;
        }


      ui8_cupdate (self.M_controls[i],
                   x, y + yofs, width, height / self.M_controls.size ());

      S_selected = 0;

      yofs += height / self.M_controls.size ();
    }

  if (!S_handled && selected && IsDirectionPressed (BTN_DIRECTION_DOWN))
    {
      if (self.M_whaton != self.M_whaton_cap - 1)
      {
        BtnAbort ();
        ++self.M_whaton;
        ui8_nav_handle ();
      }
    }

  if (!S_handled && selected && IsDirectionPressed (BTN_DIRECTION_UP))
    {
      if (self.M_whaton != 0)
      {
        BtnAbort ();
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

  int selected = S_selected;
  S_selected = 0;

  int yofs = 0;

  for (size_t i = 0; i < self.M_controls.size (); ++i)
    {
      if (selected && self.M_whaton == self.M_selids[i])
        {
          S_selected = 1;
        }
      ui8_cdraw (self.M_controls[i],
                 x, y + yofs, width, height / self.M_controls.size ());
      S_selected = 0;
      yofs += height / self.M_controls.size ();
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
  *req_height = theight * self.M_controls.size ();
}

extern "C" void
ui8_stack (void)
{
  struct cont_stack c;
  ui8_control_t control;

  c.M_whaton = 0;
  c.M_whaton_cap = 0;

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
  args_reset ();
}

static void
ui8_hstack_update (int desc, int x, int y, int width, int height)
{
  struct cont_stack &self = S_c_stacks.at (desc);

  int selected = S_selected;
  S_selected = 0;

  int xofs = 0;

  for (size_t i = 0; i < self.M_controls.size (); ++i)
    {
      if (UsingMouse ())
        {
          int mx = GetMouseX ();
          int my = GetMouseY ();

          if (mx >= x + xofs && mx <= x + xofs + width / self.M_controls.size ())
            if (my >= y && my <= y + height)
            {
              self.M_whaton = self.M_selids[i];
            }
        }

      if (selected && self.M_whaton == self.M_selids[i])
        {
          S_selected = 1;
        }

      ui8_cupdate (self.M_controls[i],
                   x + xofs, y, width / self.M_controls.size (), height);

      S_selected = 0;

      xofs += width / self.M_controls.size ();
    }

  if (!S_handled && selected && IsDirectionPressed (BTN_DIRECTION_RIGHT))
    {
      if (self.M_whaton != self.M_whaton_cap - 1)
      {
        BtnAbort ();
        ++self.M_whaton;
        ui8_nav_handle ();
      }
    }

  if (!S_handled && selected && IsDirectionPressed (BTN_DIRECTION_LEFT))
    {
      if (self.M_whaton != 0)
      {
        BtnAbort ();
        --self.M_whaton;
        ui8_nav_handle ();
      }
    }

  self.M_whaton = clamp (self.M_whaton, 0, self.M_whaton_cap - 1);
}

static void
ui8_hstack_draw (int desc, int x, int y, int width, int height)
{
  struct cont_stack &self = S_c_stacks.at (desc);

  int selected = S_selected;
  S_selected = 0;

  int xofs = 0;

  for (size_t i = 0; i < self.M_controls.size (); ++i)
    {
      if (selected && self.M_whaton == self.M_selids[i])
        {
          S_selected = 1;
        }
      ui8_cdraw (self.M_controls[i],
                 x + xofs, y, width / self.M_controls.size (), height);
      S_selected = 0;
      xofs += width / self.M_controls.size ();
    }
}

static void
ui8_hstack_min_request (int desc, int *req_width, int *req_height)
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

  *req_width = twidth * self.M_controls.size ();
  *req_height = theight;
}

extern "C" void
ui8_hstack (void)
{
  struct cont_stack c;
  ui8_control_t control;

  c.M_whaton = 0;
  c.M_whaton_cap = 0;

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
    ui8_update_fn (ui8_hstack_update);
    ui8_draw_fn (ui8_hstack_draw);
    ui8_min_request_fn (ui8_hstack_min_request);
  ui8_create (desc);
  args_reset ();
}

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

static void
ui8_button_update (int desc, int x, int y, int width, int height)
{
  ui8_control_t control = S_c_buttons.at (desc).M_control;

  if (ui8_selected () && IsBtnPressed () && S_c_buttons.at (desc).M_action)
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
}

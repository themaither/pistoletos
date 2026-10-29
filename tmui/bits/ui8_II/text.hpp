struct text
{
  const char *M_text;
  int M_text_length;
};

static stack<struct text> S_c_texts;

static void
ui8_text_draw (int desc, int x, int y, int width, int height)
{
  struct text &self = S_c_texts.at (desc);

  DrawText (self.M_text,
            x + (width - self.M_text_length) / 2,
            y + (height - 20) / 2, 20, WHITE);
}

static void
ui8_text_min_request (int desc, int *req_width, int *req_height)
{
  struct text &self = S_c_texts.at (desc);

  *req_width = self.M_text_length;
  *req_height = 20;
}

extern "C" void
ui8_text (const char *txt)
{
  struct text c;
  c.M_text = txt;
  c.M_text_length = MeasureText (txt, 20);

  int desc = S_c_texts.push (c);
    ui8_noninteractive ();
    ui8_draw_fn (ui8_text_draw);
    ui8_min_request_fn (ui8_text_min_request);
  ui8_create (desc);
  args_reset ();
}

static void
ui8_text_draw (int desc, int x, int y, int width, int height)
{
  S_texts.at (desc).draw (x, y, width, height);
}

static void
ui8_text_min_request (int desc, int *mx, int *my)
{
  S_texts.at (desc).min_request (mx, my);
}

extern "C" void
ui8_text (const char *txt)
{
  ui8::text text;
  ui8::custom c;
  text.set_text (txt);
  int desc = S_texts.push (text);

  ui8_noninteractive ();
  ui8_draw_fn (ui8_text_draw);
  ui8_min_request_fn (ui8_text_min_request);
  ui8_create (desc);

  args_reset ();
}

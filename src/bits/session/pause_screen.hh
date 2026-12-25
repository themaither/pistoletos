static void
pause_menu (void)
{
  if (sit == SITDRAW)
    {
      session ();
      DrawRectangle (0, 0, 640, 400, { 0, 0, 0, 127 });
    }

  ui8_begin_host ();
  ui8 (S_pause_ui, 0, 0, 640, 400);
  ui8_host ();

  if (sit == SITUPDATE && IsKeyPressed (KEY_ESCAPE))
    tmui_screen_host_pop ();
}

static void
pause_resume (void)
{
  tmui_screen_host_pop ();
}

static void
pause_restart (void)
{
  S_shownoinfo = 1;
  session_start ();
  S_shownoinfo = 0;
  pause_resume ();
}

static void
pause_quit (void)
{
  tmui_screen_host_pop ();
  session_reset ();
  tmui_screen_host_pop ();
}


static void
pause_screen (void)
{
  if (sit == SITINIT)
    {
      ui8_begin_stack ();
      ui8_text ("Resume");
      ui8_button (mkdelegate (pause_resume));
      ui8_text ("Restart");
      ui8_button (mkdelegate (pause_restart));

      ui8_text ("Sound: off");
      ui8_button (mkdelegate (smix_enable));

      ui8_text ("Sound: on");
      ui8_button (mkdelegate (smix_disable));

      ui8_replace_if (smix_enabled);

      ui8_text ("Quit");
      ui8_button (mkdelegate (pause_quit));

      ui8_stack ();
      ui8_accent (DARKBLUE);
      ui8_light (BLACK);
      ui8_dark (WHITE);
      ui8_border ();
      ui8_text ("Game paused");
      ui8_append_top ();
      ui8_border ();

      ui8_center ();
      S_pause_ui = ui8_hold ();
      ui8_pop ();
    }
  if (sit == SITUPDATE)
    {
      if (IsKeyPressed (KEY_ESCAPE))
        {
          tmui_screen_host_push (mkdelegate (pause_menu),
                                 mkdelegate (pause_menu));
        }
    }
}

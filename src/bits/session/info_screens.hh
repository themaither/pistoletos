static void
info (void)
{
  static int S_info;
  if (sit == SITINIT)
    {
      ui8_begin_stack ();
      ui8_text ("You wake up in this wacky facility without");
      ui8_text ("any memories of the past.  You don't feel");
      ui8_text ("like being here, so escape at any cost!");
      ui8_text ("");
      ui8_text (" == Controls == ");
      ui8_text ("A,D --- move");
      ui8_text ("Space --- jump");
      ui8_text ("E,Enter,Numpad+,Backslash,Mouse --- shoot");
      ui8_text ("Alt+F4 --- win");
      ui8_text ("Got it");
      ui8_button (mkdelegate (tmui_screen_host_pop));
      ui8_stack ();
      ui8_text ("Lore");
      ui8_my_window ();
      ui8_center ();
      S_info = ui8_hold ();
    }

  if (sit == SITUPDATE)
    smix_play (sound_assignment);

  if (sit == SITDRAW)
    DrawTexture (bg_texture, 0, 0, WHITE);

  ui8_begin_host ();
  ui8 (S_info, 0, 0, 640, 400);
  ui8_host ();
}

static void
info2 (void)
{
  static int S_info;
  if (sit == SITINIT)
    {
      ui8_begin_stack ();
      ui8_text ("  FROM: Very important person");
      ui8_text ("    TO: Some Guy");
      ui8_text ("A very naughty person somewhere in arctic");
      ui8_text ("stole all presents to fuel his gross rocket");
      ui8_text (", which is going to destroy universe");
      ui8_text ("if you not act fast.");
      ui8_text ("Got it");
      ui8_button (mkdelegate (tmui_screen_host_pop));
      ui8_stack ();
      ui8_text ("!!IMPORTANT");
      ui8_my_window ();
      ui8_center ();
      S_info = ui8_hold ();
    }

  if (sit == SITUPDATE)
    smix_play (sound_assignment);

  if (sit == SITDRAW)
    DrawTexture (bg_texture, 0, 0, WHITE);

  ui8_begin_host ();
  ui8 (S_info, 0, 0, 640, 400);
  ui8_host ();
}

static void
info3 (void)
{
  static int S_info;
  if (sit == SITINIT)
    {
      ui8_begin_stack ();
      ui8_text ("How dare you trespass my highly secret military base.");
      ui8_text ("I am very angry. So angry that i'am am going to fight");
      ui8_text ("you.");
      ui8_text ("Good luck");
      ui8_button (mkdelegate (tmui_screen_host_pop));
      ui8_stack ();
      ui8_text ("-- Greennose");
      ui8_my_window ();
      ui8_center ();
      S_info = ui8_hold ();
    }

  if (sit == SITUPDATE)
    smix_play (sound_assignment);

  if (sit == SITDRAW)
    DrawTexture (bg_texture, 0, 0, WHITE);

  ui8_begin_host ();
  ui8 (S_info, 0, 0, 640, 400);
  ui8_host ();
}

static void
info_screens (void)
{
  /* Information screens */
  if (sit == SITINIT)
    {
      info ();
      info2 ();
      info3 ();
    }
}

static void
info_screens_start (void)
{
  if (session_levelno == 1 && !S_shownoinfo)
    {
      tmui_screen_host_push (mkdelegate (info), mkdelegate (info));
    }

  if (session_levelno == 16 && !S_shownoinfo)
    {
      tmui_screen_host_push (mkdelegate (info2), mkdelegate (info2));
    }

  if (session_levelno == 25 && !S_shownoinfo)
    {
      tmui_screen_host_push (mkdelegate (info3), mkdelegate (info3));
    }
}

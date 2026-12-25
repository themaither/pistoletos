static void
special_levels (void)
{
  /* Special for level 24 and 25 */
  if (sit == SITUPDATE)
    {
#if 0
      if (session_levelno == 24)
        l24_update ();

      if (session_levelno == 25)
        l25_update ();
#endif

      if (session_levelno != 24 && session_levelno != 25)
        smix_stop ();
    }
  if (sit == SITDRAW)
    {
#if 0
    if (session_levelno == 24)
      l24_draw ();

    if (session_levelno == 25)
      l25_draw ();
#endif
    }

}

static void
special_levels_start (void)
{
#if 0
  if (session_levelno == 24)
    l24_start ();

  if (session_levelno == 25)
    l25_start ();
#endif
}

static void
snowball_attack_pre_right_update (void)
{
  if (S_timer >= 2.f)
    {
      S_timer = 0;
      ++S_sta;
    }
}

static void
snowball_attack_pre_right_draw (void)
{
  DrawRectangle (-80 + S_timer * 400, 20 + S_timer * 10, 60, 20, BLACK);
}

static void
snowball_attack_right_update (void)
{
  if (S_sco == 0 && S_timer > 0.5f)
    {
      ++S_sco;
      shoot3 (0, 500, 80);
    }

  if (S_sco == 1 && S_timer > 1.0f)
    {
      ++S_sco;
      shoot3 (3, 320, 120);
    }

  if (S_timer > 2.5f)
    {
      S_timer = 0;
      S_sco = 0;
      ++S_sta;
    }
}

static void
snowball_attack_right_draw (void)
{
  DrawRectangle (640 - S_timer * 400, 20 + S_timer * 10, 300, 80, BLACK);
}

static void
snowball_attack_left_update (void)
{
  if (S_sco == 0 && S_timer > 0.5f)
    {
      ++S_sco;
      shoot3 (0, 140, 80);
    }

  if (S_sco == 1 && S_timer > 1.0f)
    {
      ++S_sco;
      shoot3 (3, 320, 120);
    }

  if (S_timer > 2.5f)
    {
      S_timer = 0;
      S_sco = 0;
      ++S_sta;
    }
}

static void
snowball_attack_left_draw (void)
{
  DrawRectangle (-300 + S_timer * 400, 20 + S_timer * 10, 300, 80, BLACK);
}

static void
snowball_attack_pre_right_update (void)
{
  if (S_timer >= 2.f)
    {
      S_timer = 0;
      ++S_ax_sta;
    }
}

static void
snowball_attack_pre_right_draw (void)
{
  DrawRectangle (-80 + S_timer * 400, 20 + S_timer * 10 + 50, 60, 20, BLACK);
}

static void
snowball_attack_pre_left_update (void)
{
  if (S_timer >= 2.f)
    {
      S_timer = 0;
      ++S_ax_sta;
    }
}

static void
snowball_attack_pre_left_draw (void)
{
  DrawRectangle (640 - S_timer * 400, 20 + S_timer * 10 + 50, 60, 20, BLACK);
}

static void
snowball_attack_right_update (void)
{
  if (S_sco == 0 && S_timer > 0.5f)
    {
      ++S_sco;
      shoothp (0, 500, 80);
    }

  if (S_sco == 1 && S_timer > 1.0f)
    {
      ++S_sco;
      shoothp (20, 320, 120);
    }

  if (S_sco == 2 && S_timer > 1.5f)
    {
      ++S_sco;
      shoothp2 (40, 140, 120);
    }

  if (S_timer > 2.5f)
    {
      S_timer = 0;
      S_sco = 0;
      ++S_ax_sta;
    }
}

static void
snowball_attack_right_draw (void)
{
  DrawTexture (greennose2_texture, 640 - S_timer * 400 + 70, 20 + S_timer * 10, WHITE);
}

static void
snowball_attack_left_update (void)
{
  if (S_sco == 0 && S_timer > 0.5f)
    {
      ++S_sco;
      shoothp (0, 140, 80);
    }

  if (S_sco == 1 && S_timer > 1.0f)
    {
      ++S_sco;
      shoothp (40, 320, 120);
    }

  if (S_sco == 2 && S_timer > 1.5f)
    {
      ++S_sco;
      shoothp2 (20, 500, 120);
    }

  if (S_timer > 2.5f)
    {
      S_timer = 0;
      S_sco = 0;
      ++S_ax_sta;
    }
}

static void
snowball_attack_left_draw (void)
{
  DrawTexture (greennose_texture, -300 + S_timer * 400 + 70, 20 + S_timer * 10, WHITE);
}

static void
snowball_attack_rl_update (void)
{
  if (S_ax_sta == 0)
    {
      snowball_attack_pre_right_update ();
    }

  if (S_ax_sta == 1)
    {
      snowball_attack_right_update ();
    }

  if (S_ax_sta == 2)
    {
      snowball_attack_left_update ();
    }

  if (S_ax_sta == 3)
    {
      S_ax_sta = 0;
      ++S_sta;
    }
}

static void
snowball_attack_rl_draw (void)
{
  if (S_ax_sta == 0)
    {
      snowball_attack_pre_right_draw ();
    }

  if (S_ax_sta == 1)
    {
      snowball_attack_right_draw ();
    }

  if (S_ax_sta == 2)
    {
      snowball_attack_left_draw ();
    }
}

static void
snowball_attack_lr_update (void)
{
  if (S_ax_sta == 0)
    {
      snowball_attack_pre_left_update ();
    }

  if (S_ax_sta == 1)
    {
      snowball_attack_left_update ();
    }

  if (S_ax_sta == 2)
    {
      snowball_attack_right_update ();
    }

  if (S_ax_sta == 3)
    {
      S_ax_sta = 0;
      ++S_sta;
    }
}

static void
snowball_attack_lr_draw (void)
{
  if (S_ax_sta == 0)
    {
      snowball_attack_pre_left_draw ();
    }

  if (S_ax_sta == 1)
    {
      snowball_attack_left_draw ();
    }

  if (S_ax_sta == 2)
    {
      snowball_attack_right_draw ();
    }
}

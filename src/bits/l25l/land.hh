static void
sled_land_right_update (void)
{
  if (S_ax_sta == 0)
    {
      if (-100 + 300 * S_timer >= 180)
        ++S_ax_sta;
      sled_update (420, -100 + 300 * S_timer, 160, 100);
    }

  if (S_ax_sta == 1)
    {
      sled_update (420, 180, 160, 100);
      if (S_timer >= 3.f)
        {
          S_timer = 0;
          ++S_ax_sta;
        }
    }

  if (S_ax_sta == 2)
    {
      sled_update (420, 180 - 300 * S_timer, 160, 100);
      if (S_timer >= 1.f)
        {
          S_timer = 0;
          S_ax_sta = 0;
          ++S_sta;
        }
    }
}

static void
sled_land_right_draw (void)
{
  if (S_ax_sta == 0)
    {
      DrawTexture (greennose2_texture, 420, -100 + 300 * S_timer, WHITE);
    }

  if (S_ax_sta == 1)
    {
      DrawTexture (greennose2_texture, 420, 180, WHITE);
    }

  if (S_ax_sta == 2)
    {
      DrawTexture (greennose2_texture, 420, 180 - 300 * S_timer, WHITE);
    }
}

static void
sled_land_left_update (void)
{
  if (S_ax_sta == 0)
    {
      if (-100 + 300 * S_timer >= 180)
        ++S_ax_sta;
      sled_update (60, -100 + 300 * S_timer, 160, 100);
    }

  if (S_ax_sta == 1)
    {
      sled_update (60, 180, 160, 100);
      if (S_timer >= 3.f)
        {
          S_timer = 0;
          ++S_ax_sta;
        }
    }

  if (S_ax_sta == 2)
    {
      sled_update (60, 180 - 300 * S_timer, 160, 100);
      if (S_timer >= 1.f)
        {
          S_timer = 0;
          S_ax_sta = 0;
          ++S_sta;
        }
    }
}

static void
sled_land_left_draw (void)
{
  if (S_ax_sta == 0)
    {
      DrawTexture (greennose_texture, 60, -100 + 300 * S_timer, WHITE);
    }

  if (S_ax_sta == 1)
    {
      DrawTexture (greennose_texture, 60, 180, WHITE);
    }

  if (S_ax_sta == 2)
    {
      DrawTexture (greennose_texture, 60, 180 - 300 * S_timer, WHITE);
    }
}

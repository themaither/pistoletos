static void
bonus (void)
{
  if (sit == SITUPDATE)
    {
      if (session_has_bonus)
        {
          Rectangle bonus;
          Rectangle player;

          player.x = session_player.M_x - 10;
          player.y = session_player.M_y - 10;
          player.width = 20;
          player.height = 20;

          bonus.x = session_bonus.M_x - 10;
          bonus.y = session_bonus.M_y - 10;
          bonus.width = 20;
          bonus.height = 20;

          if (CheckCollisionRecs (player, bonus))
            {
              session_has_bonus = 0;
              smix_play_sfx (sound_secret_sfx);
              level_select_secret |= S_note;
            }
        }
    }

  if (sit == SITDRAW)
    {
      if (session_has_bonus)
        {
          DrawTexture (pickup_texture,
                      session_bonus.M_x + session_offset_x - 10.f,
                      session_bonus.M_y + session_offset_y - 10.f, WHITE);
        }
    }
}

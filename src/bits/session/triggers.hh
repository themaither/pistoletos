static void
triggers (void)
{
  if (sit == SITUPDATE)
    {
      for (auto &&[entity, trigger, triggerpos, triggersize] : session_registry.view<trigger, position, size> ().each ())
        {
          Rectangle trigger_rect;
          Rectangle player;

          trigger_rect.x = triggerpos.M_x - triggersize.M_width / 2;
          trigger_rect.y = triggerpos.M_y - triggersize.M_height / 2;
          trigger_rect.width = triggersize.M_width;
          trigger_rect.height = triggersize.M_height;

          player.x = session_player.M_x - 10;
          player.y = session_player.M_y - 10;
          player.width = 20;
          player.height = 20;

          if (CheckCollisionRecs (trigger_rect, player))
            {
              switch (trigger.M_type)
                {
                case TYPE_TRIGGER_NEXT:
                  if (S_timer_cond != 0)
                    break;
                  S_timer_cond = 2;
                  smix_play_sfx (sound_win_sfx);
                  S_timer = 0.3f;
                  S_timer_enable = 1;
                  break;
                case TYPE_TRIGGER_DEAD:
                  session_kill_player ();
                  break;
                }
            }
        }
    }
}

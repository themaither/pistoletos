static void
bullets (void)
{
  /* Shooting bullets */
  if (sit == SITUPDATE)
    {
      if (IsKeyPressed (KEY_KP_ADD) || IsKeyPressed (KEY_BACKSLASH)
          || IsKeyPressed (KEY_E) || IsKeyPressed (KEY_ENTER)
          || IsMouseButtonPressed (MOUSE_BUTTON_LEFT))
        {
          if (S_horizontal != 0)
            {
              position p;
              bullet b;

              p.M_x = session_player.M_x;
              p.M_y = session_player.M_y;
              b.M_sx = S_horizontal;

              auto e = session_registry.create ();
              session_registry.emplace<position> (e, p);
              session_registry.emplace<bullet> (e, b);
            }
        }
    }

  /* Bullets */
  if (sit == SITDRAW)
    {
      for (auto &&[entity, bullet, bulletpos] : session_registry.view<bullet, position> ().each ())
        {
          DrawRectangle (bulletpos.M_x + session_offset_x - 2.5f,
                        bulletpos.M_y + session_offset_y - 2.5f, 5.f, 5.f,
                        YELLOW);
        }
    }

  /* Bullet collisions */
  if (sit == SITUPDATE)
    {
      for (auto &&[bullet_entity, bullet, bulletpos] : session_registry.view<bullet, position> ().each ())
        {
          bulletpos.M_x += bullet.M_sx * 500 * GetFrameTime ();

          int hit = 0;

          /* This loop performed quite well even in JS, so i don't care
            about it having O(n^2) time complexity or something. */
          for (auto &&[wall_entity, bc, wallpos, wallsize] : session_registry.view<bullet_collision, position, size> ().each ())
            {
              Vector2 bullet_rect;
              Rectangle wall_rect;
              bullet_rect.x = bulletpos.M_x;
              bullet_rect.y = bulletpos.M_y;

              wall_rect.x = wallpos.M_x - wallsize.M_width / 2;
              wall_rect.y = wallpos.M_y - wallsize.M_height / 2;
              wall_rect.width = wallsize.M_width;
              wall_rect.height = wallsize.M_height;

              if (CheckCollisionPointRec (bullet_rect, wall_rect))
                {
                  if (bc.M_breakable == 1)
                    {
                      session_registry.destroy (wall_entity);
                    }

#if 0
                  if (!hit && wall.M_button)
                    {
                      session_speed_wall (1, 400);
                      wall.M_texture = 5;
                    }
#endif

                  if (!hit && !bc.M_nobj && !session_nobj)
                    {
                      /* Weird calculations for bullet jumping */
                      float x = session_player.M_x - bulletpos.M_x;
                      float y = session_player.M_y - bulletpos.M_y;
                      float distsqr = x * x + y * y;
                      float norm = (2750.f / (1.f + distsqr)) / 10.f;

                      if (x * x + y * y <= 2750.f)
                        {
                          if (bulletpos.M_x < session_player.M_x)
                            {
                              session_player.M_sx += 220.f * norm;
                            }
                          else if (bulletpos.M_x > session_player.M_x)
                            {
                              session_player.M_sx += -220.f * norm;
                            }
                        }
                      hit = 1;
                    }

                  session_registry.destroy (bullet_entity);

                  break;
                }
            }
        }
    }
}

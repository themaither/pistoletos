static void
player (void)
{
  /* Vertical and horizontal controls */
  if (sit == SITUPDATE)
    {
      S_vertical = 0;
      S_horizontal = 0;

      if (IsKeyDown (KEY_W))
        S_vertical = -1;
      if (IsKeyDown (KEY_S))
        S_vertical = 1;
      if (IsKeyDown (KEY_A))
        S_horizontal = -1;
      if (IsKeyDown (KEY_D))
        S_horizontal = 1;
    }

  /* Player movement */
  if (sit == SITUPDATE)
    {
      if (IsKeyPressed (KEY_SPACE))
        {
          if (S_grounded)
            {
              session_player.M_sy = -350.f;
              S_grounded = 0;
            }
        }

      session_player.M_dx = S_horizontal * session_player.M_speed * GetFrameTime ();
      session_player.M_dy = 0;

      /* Gravity. */
      session_player.M_sy += 600.f * GetFrameTime ();

      /* Applying speed */
      session_player.M_dx += session_player.M_sx * GetFrameTime ();

      session_player.M_dy += session_player.M_sy * GetFrameTime ();
    }

  /* Player collisions */
  if (sit == SITUPDATE)
    {
      /* Checking if player and wall will intersect on the next frame.  This is
        the easiest collision system that i know, and also the jankiest. */
      for (auto &&[entity, pc, wallpos, wallsize] : session_registry.view<player_collision, position, size> ().each ())
        {
          float colx = 0.f;
          float coly = 0.f;

          collision_system_ULTRA (wallpos.M_x, wallpos.M_y,
                                  wallsize.M_width, wallsize.M_height,
                                  session_player.M_x, session_player.M_y, 20, 20,
                                  session_player.M_dx, session_player.M_dy, &colx, &coly);

          if (colx != 0.f)
            {
              session_player.M_x += colx;
              session_player.M_sx = 0;
            }

          if (coly != 0.f)
            {
              session_player.M_y += coly;
              session_player.M_sy = 0;
            }
        }

      /* Very cheesy, but seems to work._. */
      if (session_player.M_dy == 0)
        session_player.M_sy = 0;

      session_player.M_x += session_player.M_dx;
      session_player.M_dx = 0;

      session_player.M_y += session_player.M_dy;
      session_player.M_dy = 0;
    }

  /* Player drawing */
  if (sit == SITDRAW)
    {
      static int S_last_horiz = 1;

      if (S_horizontal != 0)
        S_last_horiz = S_horizontal;

      if (S_last_horiz > 0)
        {
          if (!S_grounded)
            {
              DrawTexturePro (player_texture, { 0, 100, 20, 20 },
                              { session_player.M_x - 10 + session_offset_x,
                                session_player.M_y - 10 + session_offset_y, 20, 20 },
                              { 0, 0 }, 0.f, WHITE);
            }
          else if (S_horizontal == 0)
            {
              DrawTexturePro (player_texture, { 0, 60, 20, 20 },
                              { session_player.M_x - 10 + session_offset_x,
                                session_player.M_y - 10 + session_offset_y, 20, 20 },
                              { 0, 0 }, 0.f, WHITE);
            }
          else
            {
              if (fmod (GetTime (), .2f) < .1f)
                DrawTexturePro (player_texture, { 0, 140, 20, 20 },
                                { session_player.M_x - 10 + session_offset_x,
                                  session_player.M_y - 10 + session_offset_y, 20, 20 },
                                { 0, 0 }, 0.f, WHITE);
              else
                DrawTexturePro (player_texture, { 0, 60, 20, 20 },
                                { session_player.M_x - 10 + session_offset_x,
                                  session_player.M_y - 10 + session_offset_y, 20, 20 },
                                { 0, 0 }, 0.f, WHITE);
            }
        }
      else
        {
          if (!S_grounded)
            {
              DrawTexturePro (player_texture, { 0, 80, 20, 20 },
                              { session_player.M_x + session_offset_x - 10,
                                session_player.M_y + session_offset_y - 10, 20, 20 },
                              { 0, 0 }, 0.f, WHITE);
            }
          else if (S_horizontal == 0)
            {
              DrawTexturePro (player_texture, { 0, 40, 20, 20 },
                              { session_player.M_x + session_offset_x - 10,
                                session_player.M_y + session_offset_y - 10, 20, 20 },
                              { 0, 0 }, 0.f, WHITE);
            }
          else
            {
              if (fmod (GetTime (), .2f) < .1f)
                DrawTexturePro (player_texture, { 0, 120, 20, 20 },
                                { session_player.M_x + session_offset_x - 10,
                                  session_player.M_y + session_offset_y - 10, 20, 20 },
                                { 0, 0 }, 0.f, WHITE);
              else
                DrawTexturePro (player_texture, { 0, 40, 20, 20 },
                                { session_player.M_x + session_offset_x - 10,
                                  session_player.M_y + session_offset_y - 10, 20, 20 },
                                { 0, 0 }, 0.f, WHITE);
            }
        }
    }

  /* Checking if player is on the ground.  This is done by checking if any wall
     and area under player collides. */
  if (sit == SITUPDATE)
    {
      S_grounded = 0;
      S_drag = 0;

      for (auto &&[entity, pc, wallpos, wallsize] : session_registry.view<player_collision, position, size> ().each ())
        {
          Rectangle surf;
          Rectangle wall_rect;

          surf.x = session_player.M_x - session_player.M_width / 2;
          surf.y = session_player.M_y + session_player.M_height;
          surf.width = session_player.M_width;
          surf.height = 4;

          wall_rect.x = wallpos.M_x - wallsize.M_width / 2;
          wall_rect.y = wallpos.M_y - wallsize.M_height / 2;
          wall_rect.width = wallsize.M_width;
          wall_rect.height = wallsize.M_height;

          if (CheckCollisionRecs (surf, wall_rect))
            {
              if (!pc.M_slippery)
                S_drag = 1;
              S_grounded = true;
              break;
            }
        }

      if (S_grounded && S_drag)
        {
          session_player.M_sx /= powf (5000, GetFrameTime ());
        }
    }
}

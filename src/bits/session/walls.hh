static void
walls (void)
{
  /* Moving walls with target_x and target_y */
  if (sit == SITUPDATE)
    {
      for (auto &&[entity, wall, wallpos] : session_registry.view<wall, position> ().each ())
        {
          if (fabs (wallpos.M_x - wall.M_target_x) < 2.f)
            wallpos.M_x = wall.M_target_x;

          if (fabs (wallpos.M_y - wall.M_target_y) < 2.f)
            wallpos.M_y = wall.M_target_y;

          Vector2 curpos{ wallpos.M_x, wallpos.M_y };
          Vector2 desrpos{ wall.M_target_x, wall.M_target_y };
          Vector2 delta = Vector2Subtract (desrpos, curpos);
          if (delta.x != 0.f || delta.y != 0.f)
            {
              delta = Vector2Normalize (delta);
              delta = Vector2Scale (delta, wall.M_speed);
              delta.x *= GetFrameTime ();
              delta.y *= GetFrameTime ();
              delta.x = fmin (fabs (delta.x), fabs (wall.M_target_x - wallpos.M_x));
              delta.y = fmin (fabs (delta.y), fabs (wall.M_target_y - wallpos.M_y));
              if (delta.x > 0)
                delta.x *= -1;
              if (delta.y > 0)
                delta.y *= -1;
              wallpos.M_x += delta.x;
              wallpos.M_y += delta.y;
            }
        }
    }

  /* Drawing */
  if (sit == SITDRAW)
    {
      for (auto &&[entity, wall, wallpos, wallsize] : session_registry.view<wall, position, size> ().each ())
        {
          Texture2D texture;
          switch (wall.M_texture)
            {
            case 0:
              if (style () == 1)
                {
                  texture = tile8_texture;
                }
              else if (style () == 2)
                {
                  texture = tile9_texture;
                }
              else
                {
                  texture = tile1_texture;
                }
              break;
            case 1:
              texture = tile2_texture;
              break;
            case 2:
              texture = tile3_texture;
              break;
            case 3:
              texture = tile4_texture;
              break;
            case 4:
              texture = tile5_texture;
              break;
            case 5:
              texture = tile6_texture;
              break;
            case 6:
              texture = tile7_texture;
              break;
            }

          DrawTextureTiled (
              texture,
              wallpos.M_x + session_offset_x - wallsize.M_width / 2.f,
              wallpos.M_y + session_offset_y - wallsize.M_height / 2.f,
              wallsize.M_width, wallsize.M_height);

        }
    }
}

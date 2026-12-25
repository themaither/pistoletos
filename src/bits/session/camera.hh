static void
camera (void)
{
  /* Camera */
  if (sit == SITDRAW)
    {
      if (session_enable_camera)
        {
          session_offset_x = -flerpf (-session_offset_x, (session_player.M_x - 320 + session_camera_offset_x), 0.35);
          session_offset_y = -flerpf (-session_offset_y, (session_player.M_y - 200 + session_camera_offset_y), 0.35);

          if (session_camera_bounds & LEFT)
            {
              session_offset_x
                  = fminf (session_offset_x, -session_camera_left_bound);
            }
          if (session_camera_bounds & TOP)
            {
              session_offset_y
                  = fminf (session_offset_y, -session_camera_top_bound);
            }
          if (session_camera_bounds & RIGHT)
            {
              session_offset_x
                  = fmaxf (session_offset_x, -session_camera_right_bound + 640);
            }
          if (session_camera_bounds & BOTTOM)
            {
              session_offset_y
                  = fmaxf (session_offset_y, -session_camera_bottom_bound + 400);
            }
        }

    }
}

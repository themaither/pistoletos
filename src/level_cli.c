#include <config.h>

#include <tmlib.h>
#include <session.h>
#include <string.h>
#include <stdio.h>

void
level_cli (void)
{
  float number;
  if (!strf (1))
    {
      progmsg ("%s: expected more fields after 'level'", recvinfo ());
      progmsg ("%s: type 'level help' for more info", recvinfo ());
      return;
    }

  if (strcmp (strf (1), "help") == 0)
    {
      sendl ("'level x <NUMBER>'      }");
      sendl ("'level y <NUMBER>'      }");
      sendl ("'level width <NUMBER>'  }");
      sendl ("'level height <NUMBER>' }");
      sendl ("'level tag <STRING>'    } --- Set value of respective register");
      sendl ("'level mkrectangle' --- Create rectangle");
      sendl ("'level reset' --- Remove all rectangles");
      return;
    }
  if (strcmp (strf (1), "x") == 0)
    {
      if (sscanf (strf (2), "%f", &number) != 1)
        {
          progmsg ("%s: Expected 'strtof' style floating point number, got '%s'",
                   recvinfo (), strf (1));
          return;
        }
      level_x (number);
      return;
    }
  if (strcmp (strf (1), "y") == 0)
    {
      if (sscanf (strf (2), "%f", &number) != 1)
        {
          progmsg ("%s: Expected 'strtof' style floating point number, got '%s'",
                   recvinfo (), strf (1));
          return;
        }
      level_y (number);
      return;
    }
  if (strcmp (strf (1), "width") == 0)
    {
      if (sscanf (strf (2), "%f", &number) != 1)
        {
          progmsg ("%s: Expected 'strtof' style floating point number, got '%s'",
                   recvinfo (), strf (1));
          return;
        }
      level_width (number);
      return;
    }
  if (strcmp (strf (1), "height") == 0)
    {
      if (sscanf (strf (2), "%f", &number) != 1)
        {
          progmsg ("%s: Expected 'strtof' style floating point number, got '%s'",
                   recvinfo (), strf (1));
          return;
        }
      level_height (number);
      return;
    }
  if (strcmp (strf (1), "tag") == 0)
    {
      const char *field = strf (2);
      if (!field)
        {
          progmsg ("%s: Expected more fields", recvinfo ());
          return;
        }

      if (!level_tag (field))
        {
          progmsg ("%s: Tag '%s' unsupported", recvinfo (), field);
          fprintf (stderr, "Possible tags:\n");
          fprintf (stderr, " wall --- An ordinary wall\n");
          fprintf (stderr, " wall_breakable --- wall which breaks when bullet hits it\n");
          fprintf (stderr, " wall_ice --- wall which has no drag\n");
          fprintf (stderr, " player --- put player at rectangle position\n");
          fprintf (stderr, " trigger_next --- trigger for completing the level\n");
          fprintf (stderr, " trigger_dead --- trigger for failing the level\n");
          fprintf (stderr, " camera_enable --- enable moving camera\n");
          fprintf (stderr, " camera_top_bound    | \n");
          fprintf (stderr, " camera_left_bound   | \n");
          fprintf (stderr, " camera_right_bound  | \n");
          fprintf (stderr, " camera_bottom_bound | --- limit how far camera can go\n");
          fprintf (stderr, " bonus --- ???\n");
          return;
        }

      return;
    }
  if (strcmp (strf (1), "mkrectangle") == 0)
    {
      level_mkrectangle ();
      return;
    }
  if (strcmp (strf (1), "reset") == 0)
    {
      level_reset ();
      return;
    }

  progmsg ("%s: (level) unrecognized subcommand '%s'", recvinfo (), strf (1));
  progmsg ("%s: type 'level help' for more info", recvinfo ());
}

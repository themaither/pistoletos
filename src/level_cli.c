#include <config.h>

#include "session.h"

#include <stdio.h>
#include <string.h>
#include <tmlib.h>

int
read_float (const char *c, float *number)
{
  if (!c)
    {
      progmsg ("%s: Expected more fields", recvinfo ());
      return 1;
    }
  else if (sscanf (c, "%f", number) != 1)
    {
      progmsg ("%s: Expected 'strtof' style floating point number, got '%s'",
               recvinfo (), c);
      return 1;
    }

  return 0;
}

int
read_int (const char *c, int *number)
{
  if (!c)
    {
      progmsg ("%s: Expected more fields", recvinfo ());
      return 1;
    }
  else if (sscanf (c, "%d", number) != 1)
    {
      progmsg ("%s: Expected integer, got '%s'",
               recvinfo (), c);
      return 1;
    }

  return 0;
}

void
level_cli (void)
{
  float number;
  int num;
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
      if (read_float (strf (2), &number))
        return;

      level_x (number);
      return;
    }
  if (strcmp (strf (1), "y") == 0)
    {
      if (read_float (strf (2), &number))
        return;

      level_y (number);
      return;
    }
  if (strcmp (strf (1), "width") == 0)
    {
      if (read_float (strf (2), &number))
        return;

      level_width (number);
      return;
    }
  if (strcmp (strf (1), "height") == 0)
    {
      if (read_float (strf (2), &number))
        return;

      level_height (number);
      return;
    }
  if (strcmp (strf (1), "id") == 0)
    {
      if (read_int (strf (2), &num))
        return;

      level_id = num;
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
          fprintf (
              stderr,
              " wall_breakable --- wall which breaks when bullet hits it\n");
          fprintf (stderr, " wall_ice --- wall which has no drag\n");
          fprintf (stderr, " wall_grid --- wall without bullet jumping\n");
          fprintf (stderr, " player --- put player at rectangle position\n");
          fprintf (stderr,
                   " trigger_next --- trigger for completing the level\n");
          fprintf (stderr,
                   " trigger_dead --- trigger for failing the level\n");
          fprintf (stderr, " camera_enable --- enable moving camera\n");
          fprintf (stderr, " camera_top_bound    | \n");
          fprintf (stderr, " camera_left_bound   | \n");
          fprintf (stderr, " camera_right_bound  | \n");
          fprintf (stderr,
                   " camera_bottom_bound | --- limit how far camera can go\n");
          fprintf (stderr, " bonus --- ???\n");
          fprintf (stderr, " disable_bj --- disables bullet jumping on the level\n");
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

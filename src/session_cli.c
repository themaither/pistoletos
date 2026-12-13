#include "session.h"

#include <config.h>
#include <stdio.h>
#include <string.h>
#include <tmlib.h>

extern void levels (int note);

void
session_cli (void)
{
  if (!strf (1))
    {
      progmsg ("%s: expected more fields after 'session'", recvinfo ());
      progmsg ("%s: type 'session help' for more info", recvinfo ());
      return;
    }

  if (strcmp (strf (1), "help") == 0)
    {
      sendl (
          "'session clear' --- Remove all objects from current game session");
      sendl ("'session start' --- Starts new session from level");
      sendl ("'session play <NUMBER>' --- Starts new session with level from "
             "NUMBERS");
      return;
    }

  if (strcmp (strf (1), "clear") == 0)
    {
      session_clear ();
      return;
    }
  if (strcmp (strf (1), "start") == 0)
    {
      session_start ();
      return;
    }
  if (strcmp (strf (1), "what") == 0)
    {
      char *str = strdupf ("session play %d", session_levelno);
      sendl (str);
      free (str);
      return;
    }
  if (strcmp (strf (1), "play") == 0)
    {
      int number;
      if (sscanf (strf (2), "%d", &number) != 1)
        {
          progmsg ("%s: Expected integer, got '%s'", recvinfo (), strf (2));
          return;
        }
      level_reset ();
      levels (number);
      session_start ();
      return;
    }

  progmsg ("%s: (session) unrecognized subcommand '%s'", recvinfo (),
           strf (1));
  progmsg ("%s: type 'session help' for more info", recvinfo ());
}

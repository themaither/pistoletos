#include <config.h>

#include "session.h"

#include <tmlib.h>
#include <string.h>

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
      sendl ("'session clear' --- Remove all objects from current game session");
      sendl ("'session start' --- Starts new session from level");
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

  progmsg ("%s: (session) unrecognized subcommand '%s'", recvinfo (), strf (1));
  progmsg ("%s: type 'session help' for more info", recvinfo ());
}

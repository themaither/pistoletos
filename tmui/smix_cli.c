#include <config.h>

#include "smix.h"

#include <tmlib.h>
#include <string.h>

void
smix_cli (void)
{
  if (!strf (1))
    {
      progmsg ("%s: expected more fields after 'smix'", recvinfo ());
      progmsg ("%s: type 'smix help' for more info", recvinfo ());
      return;
    }

  if (strcmp (strf (1), "help") == 0)
    {
      sendl ("'smix enable' --- Enables sound mixer");
      sendl ("'smix release' --- Disables sound mixer");
      sendl ("'smix enabled' --- Synchronizes sound mixer state");
      return;
    }

  if (strcmp (strf (1), "enable") == 0)
    {
      smix_enable ();
      return;
    }

  if (strcmp (strf (1), "disable") == 0)
    {
      smix_disable ();
      return;
    }

  if (strcmp (strf (1), "enabled") == 0)
    {
      if (smix_enabled ())
        sendl ("smix enable");
      else
        sendl ("smix disable");

      return;
    }

  progmsg ("%s: (smix) unrecognized subcommand '%s'", recvinfo (), strf (1));
  progmsg ("%s: type 'smix help' for more info", recvinfo ());
}


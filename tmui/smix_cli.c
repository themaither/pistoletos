#include <config.h>

#include "smix.h"

#include <tmlib.h>
#include <string.h>

void
smix_cli (void)
{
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
}


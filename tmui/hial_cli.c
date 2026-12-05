#include <config.h>

#include "hial.h"

#include <tmlib.h>
#include <string.h>

void
hial_cli (void)
{
  if (strcmp (strf (1), "press") == 0)
  {
    hial_press ();
    return;
  }

  if (strcmp (strf (1), "release") == 0)
  {
    hial_release ();
    return;
  }

  if (strcmp (strf (1), "cancel") == 0)
  {
    hial_cancel ();
    return;
  }

  if (strcmp (strf (1), "dir_press") == 0)
  {
    if (strcmp (strf (2), "left") == 0)
    {
      hial_dir_press (HIAL_DIR_LEFT);
      return;
    }

    if (strcmp (strf (2), "right") == 0)
    {
      hial_dir_press (HIAL_DIR_RIGHT);
      return;
    }

    if (strcmp (strf (2), "up") == 0)
    {
      hial_dir_press (HIAL_DIR_UP);
      return;
    }

    if (strcmp (strf (2), "down") == 0)
    {
      hial_dir_press (HIAL_DIR_DOWN);
      return;
    }
  }

  if (strcmp (strf (1), "dir_release") == 0)
  {
    hial_dir_release ();
    return;
  }
}

/* Another stub for foreign profile. */

#include <config.h>

#include "tmlib.h"

int
iosync (void)
{
  while (back_recvl ())
    ;

  return 0;
}

void
iosync_timeout (int timeout)
{
}

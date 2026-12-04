#include <config.h>

#include "tmlib.h"

#include <stdio.h>
#include <poll.h>

char *S_iosync_line = NULL;
size_t S_iosync_n = 0;
int S_iosync_timeout = -1;
int S_line_number = 1;

int
iosync (void)
{
  struct pollfd fds[2];

  fds[0].fd = 0;
  fds[0].events = POLLIN;

  fds[1].fd = 1;
  fds[1].events = POLLOUT;

  while (poll (&fds[1], 1, 0))
    {
      const char *line = back_recvl ();

      if (!line)
        {
          break;
        }

      fputs (line, stdout);
      fputc ('\n', stdout);
      fflush (stdout);
    }

  if (!poll (&fds[0], 1, S_iosync_timeout))
    return 0;

  do
    {
      if (-1 == getline (&S_iosync_line, &S_iosync_n, stdin))
        {
          back_sendl (NULL);
          break;
        }
      else
        {
          char *line = strdupf ("<stdin>:%d", S_line_number);
          back_sendinfo (line);
          back_sendl (S_iosync_line);
          free (line);
          ++S_line_number;
        }
    }
  while (poll (&fds[0], 1, 0));

  return 1;
}

void
iosync_timeout (int timeout)
{
  S_iosync_timeout = timeout;
}

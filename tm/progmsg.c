#include <config.h>

#include "tmlib.h"

#include <stdio.h>
#include <stdarg.h>

extern const char *tmlib_progname;

void
progmsg (const char *fmt, ...)
{
  va_list args;
  va_start (args, fmt);

  fprintf (stderr, "%s: ", tmlib_progname);
  vfprintf (stderr, fmt, args);
  fprintf (stderr, "\n");

  va_end (args);
}

void
vprogmsg (const char *fmt, va_list ap)
{
  fprintf (stderr, "%s: ", tmlib_progname);
  vfprintf (stderr, fmt, ap);
  fprintf (stderr, "\n");

  va_end (ap);
}

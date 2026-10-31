#include <config.h>

#include "strdupf.h"

#include <string-buffer.h>
#include <stdarg.h>

static struct string_buffer S_buffer;

char *
strdupf (const char *fmt, ...)
{
  va_list args;
  va_start (args, fmt);

  sb_init (&S_buffer);
  sb_appendvf (&S_buffer, fmt, args);

  va_end (args);

  return sb_dupfree_c (&S_buffer);
}

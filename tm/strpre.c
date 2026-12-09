#include <config.h>

#include "tmlib.h"

#include <stdio.h>

int
strpre (const char *str, const char *prefix)
{
  int count = 0;
  while (*str == *prefix)
    {
      ++str;
      ++prefix;
      ++count;
    }

  if (*prefix != '\0')
    return 0;

  return count;
}

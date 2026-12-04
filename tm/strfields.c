#include <config.h>

#include "tmlib.h"

#include <string.h>
#include <stdlib.h>
#include <assert.h>
#include <stddef.h>

enum
{
  STRFIELDS_LIMIT = 16
};

char *fields[STRFIELDS_LIMIT];

void
strfields_init (void)
{
  memset (fields, 0, sizeof (char *) * STRFIELDS_LIMIT);
}

void
strfields (const char *str)
{
  strwstok_begin (str);
  const char *tok;
  size_t i = 0;
  while ((tok = strwstok ()))
  {
    assert (i < STRFIELDS_LIMIT);

    if (fields[i])
      free (fields[i]);

    fields[i] = strdup (tok);

    ++i;
  }
}

const char *
strf (size_t i)
{
  assert (i < STRFIELDS_LIMIT);
  return fields[i];
}

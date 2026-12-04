#include <config.h>

#include "tmlib.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static char *S_strwstok_string = NULL;
static int S_strwstok_toks_read = 0;

void
strwstok_begin (const char *text)
{
  if (S_strwstok_string)
    free (S_strwstok_string);

  S_strwstok_string = strdup (text);
  S_strwstok_toks_read = 0;
}

const char *
strwstok (void)
{
  if (S_strwstok_toks_read++ == 0)
    return strtok (S_strwstok_string, " \n\r\t");
  else
    return strtok (NULL, " \n\r\t");
}

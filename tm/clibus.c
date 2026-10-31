#include <config.h>

#include "clibus.h"

#include <string.h>
#include <dlf.h>

struct command_entry
{
  const char *name;
  void (*fn)(void);
  const char *doc;
  const char *usage;
};

static struct command_entry cmd[256];
static size_t cmd_count = 0;
static const char *docst = NULL;
static const char *usagest = NULL;

void
clibus_doc (const char *doc)
{
  docst = doc;
}

void
clibus_usage (const char *usage)
{
  usagest = usage;
}

void
clibus_push (const char *name, void (*fn)(void))
{
  cmd[cmd_count].name = name;
  cmd[cmd_count].fn = fn;
  cmd[cmd_count].doc = docst;
  docst = NULL;
  cmd[cmd_count].usage = usagest;
  usagest = NULL;
  ++cmd_count;
}

int
clibus_eval (const char *field)
{
  if (!field)
    return 0;

  for (size_t i = 0; i < cmd_count; ++i)
    if (cmd[i].fn && strcmp (field, cmd[i].name) == 0)
      {
        cmd[i].fn ();
        return 1;
      }

  return 0;
}

void
clibus_apropos (void)
{
  for (size_t i = 0; i < cmd_count; ++i)
    if (cmd[i].usage)
      {
        fprintf (stderr, "%s\n", cmd[i].usage);
        if (cmd[i].doc)
          fprintf (stderr, "%s\n", cmd[i].doc);
      }
}

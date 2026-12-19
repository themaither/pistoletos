#include <config.h>

#include "tmlib.h"

const char *tmlib_progname;
int tmlib_argc;
char **tmlib_argv;
int sit;

void
set_programname (const char *progname)
{
  tmlib_progname = progname;
}

void screen_host_init (void);
void strfields_init (void);
void optbus_init (void);
void tmui_com_init (void);

void
tm_init (int argc, char **argv)
{
  tmlib_argc = argc;
  tmlib_argv = argv;
  optbus_init ();
  tmui_com_init ();
  screen_host_init ();
  strfields_init ();
}

void
tm_unload (void)
{
}

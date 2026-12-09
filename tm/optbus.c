#include <config.h>

#include "tmlib.h"

#include <argp.h>
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>

extern int tmlib_argc;
extern char **tmlib_argv;

enum
{
  /* First 256 characters are reserved for ASCII characters, and it's
   *     better to not touch them */
  OPTBUS_INDEX_BASE = 256,

  /* Limit of how many arguments you can push, you may change this value
   *     if you run out */
  OPTBUS_OPTIONS_CAP = 256
};

static struct argp_option S_optbus_options[OPTBUS_OPTIONS_CAP] = {};

static void (*S_optbus_fn_table[OPTBUS_OPTIONS_CAP]) (void);

static int S_optbus_option_count = 0;

static struct argp S_optbus_argp;

static error_t
S_optbus_parse (int key, char *arg, struct argp_state *state)
{
  switch (key)
    {
    case ARGP_KEY_ARG:
      if (state->arg_num >= 0)
        argp_usage (state);
      break;

    default:
      if (key >= 256)
        if (key < 256 + OPTBUS_OPTIONS_CAP)
          if (S_optbus_fn_table[key - 256])
            {
              S_optbus_fn_table[key - 256]();
              break;
            }
      return ARGP_ERR_UNKNOWN;
    }
  return 0;
}

const char *argp_program_version = PACKAGE_STRING;

const char *argp_program_bug_address = PACKAGE_BUGREPORT;

void
optbus_init (void)
{
  S_optbus_argp.options = S_optbus_options;
  S_optbus_argp.parser = S_optbus_parse;
  S_optbus_argp.args_doc = 0;
  for (size_t i = 0; i < 256; ++i)
    {
      S_optbus_options[i].name = NULL;
      S_optbus_options[i].key = 0;
      S_optbus_options[i].arg = 0;
      S_optbus_options[i].flags = 0;
      S_optbus_options[i].doc = NULL;
      S_optbus_options[i].group = 0;

      S_optbus_fn_table[i] = NULL;
    }
}

void
optbus_doc (const char *doc)
{
  S_optbus_argp.doc = doc;
}

void
optbus_push (const char *name, const char *doc, void (*handler) (void))
{
  S_optbus_options[S_optbus_option_count].name = name;
  S_optbus_options[S_optbus_option_count].key = 256 + S_optbus_option_count;
  S_optbus_options[S_optbus_option_count].arg = 0;
  S_optbus_options[S_optbus_option_count].flags = 0;
  S_optbus_options[S_optbus_option_count].doc = doc;
  S_optbus_options[S_optbus_option_count].group = 0;

  S_optbus_fn_table[S_optbus_option_count] = handler;
  ++S_optbus_option_count;
}

void
optbus_parse (void)
{
  argp_parse (&S_optbus_argp, tmlib_argc, tmlib_argv, 0, 0, NULL);
}

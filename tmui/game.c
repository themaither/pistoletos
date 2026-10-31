#include <config.h>

#include "game.h"

#include <raylib.h>
#include <optbus.h>
#include <progmsg.h>
#include <locale.h>
#include <dlf.h>
#include <btn.h>
#include <imath.h>
#include <math.h>
#include <clibus.h>
#include <string.h>
#include <screen_host.h>

static int S_close_flag = 0;

static void (*S_update)(void);
static void (*S_draw)(void);

static void
raylib_log (int level, const char *fmt, va_list ap)
{
  switch (level)
    {
      case LOG_DEBUG:
        break;
      case LOG_INFO:
        break;
      case LOG_WARNING:
        vprogmsg (fmt, ap);
        break;
      case LOG_ERROR:
        vprogmsg (fmt, ap);
        break;
    }
}

#ifdef PROFILE_POSIX
static int
cli ()
{
  for (;;)
    {
      const char *field;
      int result = dlnext ();

      if (result == DLNEXT_EOF)
        return 0;

      if (result == DLNEXT_NOTAVAIL)
        break;

      field = dlgets ();

      if (!field)
        continue;

      if (clibus_eval (field))
        continue;

      if (strcmp (field, "apropos") == 0 || strcmp (field, "help") == 0)
        {
          puts ("yield");
          puts ("   Wait for the next game frame");
          clibus_apropos ();
          continue;
        }

      if (strcmp (field, "yield") == 0)
        return 0;

      dlf_errorf ("Unregonized command: '%s'. Run 'help' to list possible commands",
                  field);
    }

  return 0;
}
#endif /* PROFILE_POSIX */

void
game_init (int argc, char **argv)
{
  progmsg_setname (argv[0]);
  SetTraceLogCallback(raylib_log);

  setlocale (LC_ALL, "");

  autodep_dlf_init ();
  autodep_optbus_init ();

  optbus_push("interactive", "Show user friendly input prompt in console",
              dlf_interactive);

  optbus_push("noninteractive", "Disable interactive mode", dlf_noninteractive);

  autodep_Btn_init ();
  dlf_async ();

#ifdef PROFILE_POSIX
  optbus_parse (argc, argv);
#endif

  SetTargetFPS (60);
  InitWindow (640, 400, PACKAGE_STRING);
  SetExitKey (0);

  InitAudioDevice ();
}

void
game_loop (void)
{
  while (!WindowShouldClose ())
    {
#ifdef PROFILE_POSIX
      cli ();
#endif
      BtnReadEvents ();

      S_update ();

      if (S_close_flag)
        break;

      BeginDrawing ();
      S_draw ();
      EndDrawing ();
    }
}

void
game_close (void)
{
  if (S_close_flag)
    return;

  S_close_flag = 1;
  CloseAudioDevice ();
  CloseWindow ();
}

void
game_setupdate (void (*update)(void))
{
  S_update = update;
}

void
game_setdraw (void (*draw)(void))
{
  S_draw = draw;
}

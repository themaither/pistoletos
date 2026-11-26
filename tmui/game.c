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
static int S_manual_update = 0;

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
          puts ("manual_update");
          puts ("   Do not update game state automatically");
          puts ("auto_update");
          puts ("   Update game state automatically");
          clibus_apropos ();
          continue;
        }

      if (strcmp (field, "yield") == 0)
        {
          if (S_manual_update)
            S_update ();
          return 0;
        }

      if (strcmp (field, "manual_update") == 0)
        {
          game_manual_update ();
          continue;
        }

      if (strcmp (field, "auto_update") == 0)
        {
          game_auto_update ();
          continue;
        }

      dlf_errorf ("Unregonized command: '%s'. Run 'help' to list possible commands",
                  field);
    }

  return 0;
}
#endif /* PROFILE_POSIX */

void
game_manual_update (void)
{
  S_manual_update = 1;
}

void
game_auto_update (void)
{
  S_manual_update = 0;
}

void
game_init (int argc, char **argv)
{
  progmsg_setname (argv[0]);
  SetTraceLogCallback(raylib_log);

  setlocale (LC_ALL, "");

  dlf_init ();
  optbus_init ();
  Btn_init ();

  optbus_push("interactive",
              "Show user friendly input prompt in console",
              dlf_interactive);

  optbus_push("noninteractive",
              "Disable interactive mode",
              dlf_noninteractive);

  optbus_push("manual-update",
              "Do not update game state automatically",
              game_manual_update);

  optbus_push("auto-update",
              "Update game state automatically",
              game_auto_update);

  dlf_async ();

#ifdef PROFILE_POSIX
  optbus_parse (argc, argv);
#endif

  SetTargetFPS (60);
  InitWindow (640, 400, PACKAGE_STRING);
  SetExitKey (0);

  BeginDrawing ();
  DrawText ("Loading ...", 0, 0, 20, WHITE);
  EndDrawing ();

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

      if (!S_manual_update)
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
  dlf_close ();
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

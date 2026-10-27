#include <config.h>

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
#include <session.hpp>
#include <title.hpp>
#include <level_select.hpp>

static void
DrawRectangle3D(int x, int y, int width, int height,
                Color accent, Color light, Color dark)
{
  DrawRectangle (x, y, width, height, accent);

  DrawRectangle (x + width - 2, y, 2, height, dark);
  DrawRectangle (x, y, width, 2, light);

  DrawRectangle (x, y, 2, height, light);
  DrawRectangle (x, y + height - 2, width, 2, dark);
}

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

static int whaton = 0;

int
main (int argc, char **argv)
{
  progmsg_setname (argv[0]);
  SetTraceLogCallback(raylib_log);

  setlocale (LC_ALL, "");

  autodep_optbus_init ();

  optbus_push("interactive", "Show user friendly input prompt in console", [](){
    dlf_interactive ();
  });

  optbus_push("noninteractive", "Disable interactive mode", [](){
    dlf_noninteractive ();
  });

#ifdef PROFILE_POSIX
  autodep_dlf_init ();

  dlf_async ();
#endif

#ifdef PROFILE_POSIX
  optbus_parse (argc, argv);
#endif

  SetTargetFPS (60);
  InitWindow (640, 400, PACKAGE_STRING);

  title t;
  level_select ls;
  session s;

  while (!WindowShouldClose ())
    {
#ifdef PROFILE_POSIX
      if (cli () != 0)
        break;
#endif
      BtnReadEvents ();

      ui8::selected = 1;
      switch (whaton)
        {
          case 0:
            t.update (0, 0, 640, 400);
            if (t.playing ())
              {
                whaton = 1;
              }
            break;
          case 1:
            ls.update (0, 0, 640, 400);
            if (ls.selected () != -1)
              {
                whaton = 2;
                ls.reset ();
              }
            break;
          case 2:
            s.update (0, 0, 640, 400);
            if (s.done ())
              {
                whaton = 1;
                s.reset ();
              }
            break;
        }
      ui8::selected = 0;

      BeginDrawing ();
      ClearBackground (BLUE);

      ui8::selected = 1;
      switch (whaton)
        {
          case 0:
            t.draw (0, 0, 640, 400);
            break;
          case 1:
            ls.draw (0, 0, 640, 400);
            break;
          case 2:
            s.draw (0, 0, 640, 400);
            break;
        }
      ui8::selected = 0;

      EndDrawing ();
    }

  CloseWindow ();

#ifdef PROFILE_POSIX
  autodep_dlf_close ();
#endif
}


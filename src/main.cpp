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
test_level ()
{
  level_x (320);
  level_y (380);
  level_width (640);
  level_height (40);
  level_tag ("wall");
  level_mkrectangle ();
  level_x (100);
  level_y (55);
  level_width (100);
  level_height (30);
  level_tag ("wall");
  level_mkrectangle ();
  level_x (100);
  level_y (130);
  level_width (20);
  level_height (120);
  level_tag ("wall");
  level_mkrectangle ();
  level_x (180);
  level_y (115);
  level_width (20);
  level_height (150);
  level_tag ("wall");
  level_mkrectangle ();
  level_x (240);
  level_y (175);
  level_width (100);
  level_height (30);
  level_tag ("wall");
  level_mkrectangle ();
  level_x (240);
  level_y (110);
  level_width (100);
  level_height (20);
  level_tag ("wall");
  level_mkrectangle ();
  level_x (240);
  level_y (50);
  level_width (100);
  level_height (20);
  level_tag ("wall");
  level_mkrectangle ();
  level_x (365);
  level_y (50);
  level_width (110);
  level_height (20);
  level_tag ("wall");
  level_mkrectangle ();
  level_x (320);
  level_y (85);
  level_width (20);
  level_height (50);
  level_tag ("wall");
  level_mkrectangle ();
  level_x (375);
  level_y (110);
  level_width (90);
  level_height (20);
  level_tag ("wall");
  level_mkrectangle ();
  level_x (410);
  level_y (150);
  level_width (20);
  level_height (60);
  level_tag ("wall");
  level_mkrectangle ();
  level_x (360);
  level_y (180);
  level_width (80);
  level_height (20);
  level_tag ("wall");
  level_mkrectangle ();
  level_x (495);
  level_y (50);
  level_width (110);
  level_height (20);
  level_tag ("wall");
  level_mkrectangle ();
  level_x (490);
  level_y (125);
  level_width (20);
  level_height (130);
  level_tag ("wall");
  level_mkrectangle ();
  level_x (70);
  level_y (280);
  level_width (20);
  level_height (20);
  level_tag ("player");
  level_mkrectangle ();
  level_x (360);
  level_y (350);
  level_width (120);
  level_height (20);
  level_tag ("wall");
  level_mkrectangle ();
  level_x (360);
  level_y (320);
  level_width (80);
  level_height (40);
  level_tag ("trigger_next");
  level_mkrectangle ();
}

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

  title t{ [](){ whaton = 1; } };
  level_select ls{ [](int){ test_level (); whaton = 2; } };
  session s{};

  while (!WindowShouldClose ())
    {
#ifdef PROFILE_POSIX
      if (cli () != 0)
        break;
#endif
      BtnReadEvents ();

      switch (whaton)
        {
          case 0:
            t.update (0, 0, 640, 400);
            break;
          case 1:
            ls.update (0, 0, 640, 400);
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

      BeginDrawing ();
      ClearBackground (BLUE);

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

      EndDrawing ();
    }

  CloseWindow ();

#ifdef PROFILE_POSIX
  autodep_dlf_close ();
#endif
}


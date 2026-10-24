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
#include <ui8_II.hpp>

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

class test_container : public ui8::control
{
private:
  ui8::control *M_lhs;
  ui8::control *M_rhs;
  int M_whaton = 0;

public:
  test_container (ui8::control &lhs, ui8::control &rhs);

  void draw (int x, int y, int width, int height) override;
  void update (int x, int y, int width, int height) override;
  void min_request (int *req_width, int *req_height) override;
};

test_container::test_container (ui8::control &lhs, ui8::control &rhs)
  : M_lhs{ &lhs }
  , M_rhs{ &rhs }
{
}

void
test_container::draw (int x, int y, int width, int height)
{
  ui8::selected = M_whaton == 0;
  M_lhs->draw (x, y, 640, 200);
  ui8::selected = M_whaton == 1;
  M_rhs->draw (x, y + 200, 640, 200);
}

void
test_container::update (int x, int y, int width, int height)
{
  if (UsingMouse ())
    {
      int mx = GetMouseX ();
      int my = GetMouseY ();

      if (mx >= 0 + x && mx <= 640 + x)
        if (my >= 0 + y && my <= 200 + y)
          {
            M_whaton = 0;
          }

      if (mx >= 0 + x && mx <= 640 + y)
        if (my >= 200 + x && my <= 400 + y)
          {
            M_whaton = 1;
          }
    }

  if (IsDirectionPressed (BTN_DIRECTION_DOWN))
    {
      BtnAbort ();
      ++M_whaton;
    }

  if (IsDirectionPressed (BTN_DIRECTION_UP))
    {
      BtnAbort ();
      --M_whaton;
    }

  M_whaton = clamp (M_whaton, 0, 1);

  ui8::selected = M_whaton == 0;
  M_lhs->update (x, y, 640, 200);
  ui8::selected = M_whaton == 1;
  M_rhs->update (x, y + 200, 640, 200);
}

void
test_container::min_request (int *req_width, int *req_height)
{
  *req_width = 640;
  *req_height = 400;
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
        return 1;

      if (result == DLNEXT_NOTAVAIL)
        break;

      field = dlgets ();

      if (!field)
        continue;

      if (clibus_eval (field))
        continue;

      if (strcmp (field, "apropos") == 0 || strcmp (field, "help") == 0)
        {
          clibus_apropos ();
          continue;
        }

      dlf_errorf ("Unregonized command: '%s'. Run 'help' to list possible commands",
                  field);
    }

  return 0;
}
#endif /* PROFILE_POSIX */

int
main (int argc, char **argv)
{
  progmsg_setname (argv[0]);
  SetTraceLogCallback(raylib_log);

  setlocale (LC_ALL, "");

  autodep_optbus_init ();

#ifdef PROFILE_POSIX
  autodep_dlf_init ();

  dlf_interactive ();
  dlf_async ();
#endif

#ifdef PROFILE_POSIX
  optbus_parse (argc, argv);
#endif

  SetTargetFPS (60);
  InitWindow (640, 400, PACKAGE_STRING);

  ui8::text tc3{ "A button" };
  ui8::button_container tc{ tc3, NULL };
  ui8::text tc2{ "Hi" };

  test_container tcont{ tc, tc2 };

  while (!WindowShouldClose ())
    {
      BtnReadEvents ();

#ifdef PROFILE_POSIX
      if (cli () != 0)
        break;
#endif

      int width;
      int height;
      tcont.min_request (&width, &height);
      tcont.update (0, 0, width, height);

      BeginDrawing ();
      ClearBackground (BLUE);

      tcont.draw (0, 0, width, height);

      EndDrawing ();
    }

  CloseWindow ();

#ifdef PROFILE_POSIX
  autodep_dlf_close ();
#endif
}


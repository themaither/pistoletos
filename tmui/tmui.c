#include <config.h>

#include "tmuilib.h"

#include <tmlib.h>
#include <raylib.h>
#include <hial.h>

static int S_verbose = 0;
static void (*S_draw)(void) = NULL;
static int S_begin_update = 0;
static int S_close = 0;

delegate_t tmui_draw_fn;
delegate_t tmui_update_fn;

void
tmui_verbose (void)
{
  S_verbose = 1;
}

static void
raylib_log (int level, const char *fmt, va_list ap)
{
  switch (level)
    {
      case LOG_DEBUG:
        if (S_verbose)
          vprogmsg (fmt, ap);
        break;
      case LOG_INFO:
        if (S_verbose)
          vprogmsg (fmt, ap);
        break;
      case LOG_WARNING:
        vprogmsg (fmt, ap);
        break;
      case LOG_ERROR:
        vprogmsg (fmt, ap);
        break;
    }
}

extern void smix_init (void);
extern void smix_unload (void);

static int S_tmui_preinit = 0;

extern void smix_preinit (void);
extern void hial_cli (void);
extern void smix_cli (void);

void
tmui_preinit (void)
{
  optbus_push ("tmui-verbose", "Shows additional information from ui system",
               tmui_verbose);
  smix_preinit ();

  clibus_usage ("hial (...)");
  clibus_doc ("Human Interface Abstraction Layer commands");
  clibus_push ("hial", hial_cli);
  clibus_usage ("smix (...)");
  clibus_doc ("Sound Mixer commands");
  clibus_push ("smix", smix_cli);

  S_tmui_preinit = 1;
}

void
tmui_init (void)
{
  if (!S_tmui_preinit)
    tmui_preinit ();
  S_tmui_preinit = 0;

  SetTraceLogCallback(raylib_log);
  SetTargetFPS (60);
  InitWindow (640, 400, PACKAGE_STRING);
  SetExitKey (0);

  smix_init ();

  tmui_draw_fn = nodelegate ();
  tmui_update_fn = nodelegate ();
}

void
tmui_unload (void)
{
  smix_unload ();
  if (!S_close)
    CloseWindow ();
}

void hial_frame (void);
void hial_early_frame (void);
void smix_update (void);

void
tmui_begin_update (void)
{
  hial_early_frame ();
  S_begin_update = 1;
}

void
tmui_logical_update (void)
{
  sit = SITUPDATE;
  hial_frame ();
}

extern void tmui_screen_host_update (void);
extern void tmui_screen_host_draw (void);

void
tmui_update (void)
{
  sit = SITUPDATE;
  if (!S_begin_update)
    tmui_begin_update ();
  S_begin_update = 0;

  screen_host_select ();
  delegate_call (tmui_update_fn);
  tmui_screen_host_update ();
  tmui_logical_update ();
  smix_update ();

  if (S_close)
    {
      CloseWindow ();
      return;
    }

  BeginDrawing ();
  sit = SITDRAW;
  ClearBackground (BLACK);
  if (S_draw)
    S_draw ();
  screen_host_select ();
  delegate_call (tmui_draw_fn);
  tmui_screen_host_draw ();
  EndDrawing ();
}

int
tmui_done (void)
{
  return WindowShouldClose ();
}

void
tmui_setdraw (void (*draw)(void))
{
  S_draw = draw;
}

void
tmui_close (void)
{
  S_close = 1;
}

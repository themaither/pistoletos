#include <config.h>

#include "screen_host.h"

#include <vector>
#include <assert.h>

struct screen
{
  int M_descriptor;
  int  (*M_update)(int);
  void (*M_draw)  (int);
  void (*M_signal)(int, int);
};

static int S_popped = 0;
static std::vector<screen> S_screens;

extern "C"
void
screen_host_push (int desc,
                  int (*update)(int),
                  void (*draw)(int),
                  void (*signal)(int, int))
{
  assert (update != NULL);
  S_screens.push_back (screen{ desc, update, draw, signal });
  S_popped = 1;
}

extern "C"
void screen_host_pop (void)
{
  assert (S_screens.size () != 0);
  S_screens.pop_back ();
  S_popped = 1;
}

extern "C"
void screen_host_kill (int result)
{
  screen_host_pop ();
  if (S_screens.size () != 0)
    if (S_screens.back ().M_signal)
      S_screens.back ().M_signal (S_screens.back ().M_descriptor, result);
}

extern "C"
void screen_host_update (void)
{
  S_popped = 0;
  if (S_screens.size () == 0)
    return;

  int result = S_screens.back ().M_update (S_screens.back ().M_descriptor);

  if (result != 0)
    screen_host_kill (result);
}

extern "C"
void screen_host_draw (void)
{
  if (S_screens.size () == 0)
    return;

  if (S_screens.back ().M_draw)
    S_screens.back ().M_draw (S_screens.back ().M_descriptor);
}

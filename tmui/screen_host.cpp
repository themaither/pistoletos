#include <config.h>

#include "screen_host.h"

#include <vector>
#include <assert.h>

struct screen
{
  int descriptor;
  int (*update)(int);
  void (*draw)(int);
  void (*signal)(int, int);
};

static int M_popped = 0;
static std::vector<screen> M_screens;

extern "C"
void
screen_host_push (int desc,
                  int (*update)(int),
                  void (*draw)(int),
                  void (*signal)(int, int))
{
  assert (update != NULL);
  M_screens.push_back (screen{ desc, update, draw, signal });
  M_popped = 1;
}

extern "C"
void screen_host_pop (void)
{
  assert (M_screens.size () != 0);
  M_screens.pop_back ();
  M_popped = 1;
}

extern "C"
void screen_host_kill (int result)
{
  screen_host_pop ();
  if (M_screens.size () != 0)
    if (M_screens.back ().signal)
      M_screens.back ().signal (M_screens.back ().descriptor, result);
}

extern "C"
void screen_host_update (void)
{
  M_popped = 0;
  if (M_screens.size () == 0)
    return;

  int result = M_screens.back ().update (M_screens.back ().descriptor);

  if (result != 0)
    screen_host_kill (result);
}

extern "C"
void screen_host_draw (void)
{
  if (M_screens.size () == 0)
    return;

  if (M_popped)
    return;

  if (M_screens.back ().draw)
    M_screens.back ().draw (M_screens.back ().descriptor);
}

#include <config.h>

#include "tmuilib.h"

#include <vector>
#include <assert.h>

struct screen
{
  delegate_t M_update;
  delegate_t M_draw;
};

static int S_popped = 0;
static std::vector<screen> S_screens;

extern "C" void
tmui_screen_host_push (delegate_t update,
                       delegate_t draw)
{
  S_screens.push_back (screen{ update, draw });
  S_popped = 1;
}

extern "C" void
tmui_screen_host_pop (void)
{
  assert (S_screens.size () != 0);
  S_screens.pop_back ();
  S_popped = 1;
}

extern "C" void
tmui_screen_host_update (void)
{
  S_popped = 0;
  if (S_screens.size () == 0)
    return;

  delegate_call (S_screens.back ().M_update);
}

extern "C" void
tmui_screen_host_draw (void)
{
  if (S_screens.size () == 0)
    return;

  delegate_call (S_screens.back ().M_draw);
}


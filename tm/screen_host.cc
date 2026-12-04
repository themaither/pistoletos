#include <config.h>

#include "tmlib.h"

#include <vector>
#include <assert.h>

static std::vector<delegate_t> S_screens;

delegate_t screen_host_reset;

extern "C" void
screen_host_init (void)
{
  screen_host_reset = nodelegate ();
}

extern "C" void
screen_host_push (delegate_t select)
{
  S_screens.push_back (select);
}

extern "C"
void screen_host_pop (void)
{
  assert (S_screens.size () != 0);
  S_screens.pop_back ();
  delegate_call (screen_host_reset);
}

extern "C"
void screen_host_select (void)
{
  if (S_screens.size () != 0)
    delegate_call (S_screens.back ());
}

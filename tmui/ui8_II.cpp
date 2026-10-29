#include <config.h>

#include "ui8_II.hpp"

#include <raylib.h>
#include <btn.h>
#include <stdio.h>
#include <imath.h>

namespace ui8
{

int selected = 0;
int handled = 0;

}

void
ui8::control::draw (int x, int y, int width, int height)
{
}

void
ui8::control::update (int x, int y, int width, int height)
{
}

void
ui8::control::min_request (int *req_width, int *req_height)
{
  *req_width = 8;
  *req_height = 8;
}

int
ui8::control::interactive ()
{
  return 1;
}

void
ui8::custom::draw (int x, int y, int width, int height)
{
  if (!M_draw)
    return;

  M_draw (M_descriptor, x, y, width, height);
}

void
ui8::custom::update (int x, int y, int width, int height)
{
  if (!M_update)
    return;

  M_update (M_descriptor, x, y, width, height);
}

void
ui8::custom::min_request (int *req_width, int *req_height)
{
  if (!M_min_request)
    return ui8::control::min_request (req_width, req_height);

  return M_min_request (M_descriptor, req_width, req_height);
}

int
ui8::custom::interactive ()
{
  return M_interactive;
}

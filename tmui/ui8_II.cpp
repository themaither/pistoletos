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
ui8::stack::push (ui8::control &control)
{
  M_controls.push_back (&control);
  if (control.interactive ())
    {
      M_selids.push_back (M_whaton_cap);
      ++M_whaton_cap;
    }
  else
    {
      M_selids.push_back (-1);
    }
}

void
ui8::stack::draw (int x, int y, int width, int height)
{
  int selected = ui8::selected;
  ui8::selected = 0;

  int yofs = 0;

  for (size_t i = 0; i < M_controls.size (); ++i)
    {
      if (selected && M_whaton == M_selids[i])
        {
          ui8::selected = 1;
        }
      M_controls[i]->draw(x, y + yofs, width, height / M_controls.size ());
      ui8::selected = 0;
      yofs += height / M_controls.size ();
    }
}

void
ui8::stack::update (int x, int y, int width, int height)
{
  int selected = ui8::selected;
  int old_handled = ui8::handled;
  ui8::selected = 0;

  int yofs = 0;

  for (size_t i = 0; i < M_controls.size (); ++i)
    {
      if (UsingMouse ())
        {
          int mx = GetMouseX ();
          int my = GetMouseY ();

          if (mx >= x && mx <= x + width)
            if (my >= y + yofs && my <= y + yofs + height / M_controls.size ())
            {
              M_whaton = M_selids[i];
            }
        }

      if (selected && M_whaton == M_selids[i])
        {
          ui8::selected = 1;
        }

      M_controls[i]->update(x, y + yofs, width, height / M_controls.size ());
      ui8::selected = 0;

      yofs += height / M_controls.size ();
    }

  if (!ui8::handled && selected && IsDirectionPressed (BTN_DIRECTION_DOWN))
    {
      BtnAbort ();
      ui8::handled = 1;
      ++M_whaton;
    }

  if (!ui8::handled && selected && IsDirectionPressed (BTN_DIRECTION_UP))
    {
      BtnAbort ();
      ui8::handled = 1;
      --M_whaton;
    }

  M_whaton = clamp (M_whaton, 0, M_whaton_cap - 1);
  ui8::handled = old_handled;
}

void
ui8::stack::min_request (int *req_width, int *req_height)
{
  int width;
  int height;

  int twidth = 0;
  int theight = 0;

  for (size_t i = 0; i < M_controls.size (); ++i)
    {
      M_controls[i]->min_request(&width, &height);
      twidth = max (twidth, width);
      theight = max (theight, height);
    }

  *req_width = twidth;
  *req_height = theight * M_controls.size ();
}

void
ui8::hstack::push (ui8::control &control)
{
  M_controls.push_back (&control);
  if (control.interactive ())
    {
      M_selids.push_back (M_whaton_cap);
      ++M_whaton_cap;
    }
  else
    {
      M_selids.push_back (-1);
    }
}

void
ui8::hstack::draw (int x, int y, int width, int height)
{
  int selected = ui8::selected;
  ui8::selected = 0;

  int xofs = 0;

  for (size_t i = 0; i < M_controls.size (); ++i)
    {
      if (selected && M_whaton == M_selids[i])
        {
          ui8::selected = 1;
        }
      M_controls[i]->draw(x + xofs, y, width / M_controls.size (), height);
      ui8::selected = 0;
      xofs += width / M_controls.size ();
    }
}

void
ui8::hstack::update (int x, int y, int width, int height)
{
  int old_handled = ui8::handled;
  int selected = ui8::selected;
  ui8::selected = 0;

  int xofs = 0;

  for (size_t i = 0; i < M_controls.size (); ++i)
    {
      if (UsingMouse ())
        {
          int mx = GetMouseX ();
          int my = GetMouseY ();

          if (mx >= x + xofs && mx <= x + xofs + width / M_controls.size ())
            if (my >= y && my <= y + height)
            {
              M_whaton = M_selids[i];
            }
        }

      if (selected && M_whaton == M_selids[i])
        {
          ui8::selected = 1;
        }

      M_controls[i]->update(x + xofs, y, width / M_controls.size (), height);
      ui8::selected = 0;

      xofs += width / M_controls.size ();
    }

  if (!ui8::handled && selected && IsDirectionPressed (BTN_DIRECTION_RIGHT))
    {
      BtnAbort ();
      ui8::handled = 1;
      ++M_whaton;
    }

  if (!ui8::handled && selected && IsDirectionPressed (BTN_DIRECTION_LEFT))
    {
      BtnAbort ();
      ui8::handled = 1;
      --M_whaton;
    }

  M_whaton = clamp (M_whaton, 0, M_whaton_cap - 1);
  ui8::handled = old_handled;
}

void
ui8::hstack::min_request (int *req_width, int *req_height)
{
  int width;
  int height;

  int twidth = 0;
  int theight = 0;

  for (size_t i = 0; i < M_controls.size (); ++i)
    {
      M_controls[i]->min_request(&width, &height);
      twidth = max (twidth, width);
      theight = max (theight, height);
    }

  *req_width = twidth * M_controls.size ();;
  *req_height = theight;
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

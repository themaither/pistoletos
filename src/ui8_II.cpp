#include <config.h>

#include "ui8_II.hpp"

#include <raylib.h>
#include <btn.h>

namespace ui8
{

int selected;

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

ui8::button::button (const char *text, void (*action)(void))
  : M_text{ text }
  , M_action{ action }
  , M_text_length{ MeasureText (text, 20) }
{
}

void
ui8::button::draw (int x, int y, int width, int height)
{
  if (ui8::selected && IsBtnDown ())
    DrawRectangle3D (x, y, width, height, DARKGREEN, BLACK, WHITE);
  else if (ui8::selected)
    DrawRectangle3D (x, y, width, height, DARKGREEN, WHITE, BLACK);
  else
    DrawRectangle3D (x, y, width, height, GRAY, WHITE, BLACK);

  DrawText (M_text, x + 4, y + 4, 20, WHITE);
}

void
ui8::button::update (int x, int y, int width, int height)
{
  if (ui8::selected && IsBtnPressed ())
    {
      if (M_action)
        M_action ();
    }
}

void
ui8::button::min_request (int *req_width, int *req_height)
{
  *req_width = M_text_length + 8;
  *req_height = 20 + 8;
}

ui8::text::text (const char *text)
  : M_text{ text }
  , M_text_length{ MeasureText (text, 20) }
{
}

void
ui8::text::draw (int x, int y, int width, int height)
{
  DrawText (M_text,
            x + (width - M_text_length) / 2,
            y + (height - 20) / 2, 20, WHITE);
}

void
ui8::text::update (int x, int y, int width, int height)
{
}

void
ui8::text::min_request (int *req_width, int *req_height)
{
  *req_width = M_text_length;
  *req_height = 20;
}

ui8::button_container::button_container (ui8::control &control, void (*action)(void))
  : M_control{ &control }
  , M_action{ action }
{
}

void
ui8::button_container::draw (int x, int y, int width, int height)
{
  if (ui8::selected && IsBtnDown ())
    DrawRectangle3D (x, y, width, height, DARKGREEN, BLACK, WHITE);
  else if (ui8::selected)
    DrawRectangle3D (x, y, width, height, DARKGREEN, WHITE, BLACK);
  else
    DrawRectangle3D (x, y, width, height, GRAY, WHITE, BLACK);

  M_control->draw (x + 4, y + 4, width - 8, height - 8);
}

void
ui8::button_container::update (int x, int y, int width, int height)
{
  if (ui8::selected && IsBtnPressed ())
    {
      if (M_action)
        M_action ();
    }

  M_control->update (x + 4, y + 4, width - 8, height - 8);
}

void
ui8::button_container::min_request (int *req_width, int *req_height)
{
  int width;
  int height;

  M_control->min_request(&width, &height);

  *req_width = width + 8;
  *req_height = height + 8;
}

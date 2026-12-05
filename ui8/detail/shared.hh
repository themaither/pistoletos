#ifndef UI8_BITS_SHARED_INCLUDED
#define UI8_BITS_SHARED_INCLUDED

#include <assert.h>
#include <gal.h>

static void
DrawRectangle3D(int x, int y, int width, int height,
                color_t accent, color_t light, color_t dark)
{
  gal_raylib_color (accent);
  gal_rectangle (x, y, width, height);

  gal_raylib_color (dark);
  gal_rectangle (x + width - 2, y, 2, height);

  gal_raylib_color (light);
  gal_rectangle (x, y, width, 2);

  gal_raylib_color (light);
  gal_rectangle (x, y, 2, height);

  gal_raylib_color (dark);
  gal_rectangle (x, y + height - 2, width, 2);
}

template <typename T>
struct stack
{
  T M_stack[256];
  int M_current = -1;

  T &
  top ()
  {
    assert (M_current != -1);
    return M_stack[M_current];
  }

  int
  next ()
  {
    return M_current + 1;
  }

  int
  size ()
  {
    return M_current + 1;
  }

  T &
  at (int idx)
  {
    return M_stack[idx];
  }

  T
  pop ()
  {
    assert (M_current != -1);
    return M_stack[M_current--];
  }

  int
  push (T value)
  {
    M_stack[++M_current] = value;
    return M_current;
  }
};

void ui8_args_reset (void);

color_t ui8_color_accent (void);

color_t ui8_color_neutral (void);

color_t ui8_color_light (void);

color_t ui8_color_dark (void);

#endif /* UI8_BITS_SHARED_INCLUDED */

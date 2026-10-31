/* impl_tools.hpp: Tools for creating library implementations
Copyright (C) 2026 TheMaither <themaither@gmail.com> */

#ifndef TMUILIB_IMPL_TOOLS_HPP_INCLUDED
#define TMUILIB_IMPL_TOOLS_HPP_INCLUDED

#include <assert.h>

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

#endif /* TMUILIB_IMPL_TOOLS_HPP_INCLUDED */

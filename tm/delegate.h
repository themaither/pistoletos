/* delegate.h: Convention for a callable thing
Copyright (C) 2026 TheMaither <themaither@gmail.com> */

#ifndef TMLIB_DELEGATE_H_INCLUDED
#define TMLIB_DELEGATE_H_INCLUDED

#include <stdio.h>

#ifdef __cplusplus
extern "C"
{
#endif

typedef struct
{
  void (*M_fn)(void);

  /* Currently selected union member is found through M_fn. */
  union
  {
    struct
    {
      int M_note;
      void (*M_fn_note)(int);
    } UM_note;

    struct
    {
      void *M_ptr;
      void (*M_fn_ptr)(void *);
    } UM_ptr;
  };

} delegate_t;

delegate_t mkdelegate (void (*)(void));
delegate_t nodelegate (void);
delegate_t mkdelegate_note (void (*)(int), int);
delegate_t mkdelegate_ptr (void (*)(void *), void *);

/* Run delegate with all arguments passed */
void delegate_call (delegate_t);

#ifdef __cplusplus
}
#endif

#endif /* TMLIB_DELEGATE_H_INCLUDED */

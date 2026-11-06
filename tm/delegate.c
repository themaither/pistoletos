#include <config.h>

#include "delegate.h"

static void (*S_note_fn)(int);
static int S_note;

static void (*S_ptr_fn)(void *);
static void *S_ptr;

static void
delegate_note_adapter (void)
{
  S_note_fn (S_note);
}

static void
delegate_ptr_adapter (void)
{
  S_ptr_fn (S_ptr);
}

void
delegate_call (delegate_t d)
{
  if (d.M_fn == delegate_note_adapter)
    {
      S_note_fn = d.UM_note.M_fn_note;
      S_note = d.UM_note.M_note;
    }
  else if (d.M_fn == delegate_ptr_adapter)
    {
      S_ptr_fn = d.UM_ptr.M_fn_ptr;
      S_ptr = d.UM_ptr.M_ptr;
    }

  if (d.M_fn)
    d.M_fn ();
}

delegate_t
mkdelegate (void (*fn)(void))
{
  delegate_t d;
  d.M_fn = fn;
  return d;
}

delegate_t
nodelegate (void)
{
  delegate_t d;
  d.M_fn = NULL;
  return d;
}

delegate_t
mkdelegate_note (void (*fn)(int), int note)
{
  delegate_t d;
  d.M_fn = delegate_note_adapter;
  d.UM_note.M_fn_note = fn;
  d.UM_note.M_note = note;
  return d;
}

delegate_t
mkdelegate_ptr (void (*fn)(void *), void *ptr)
{
  delegate_t d;
  d.M_fn = delegate_ptr_adapter;
  d.UM_ptr.M_fn_ptr = fn;
  d.UM_ptr.M_ptr = ptr;
  return d;
}

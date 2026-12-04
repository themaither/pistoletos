#include <config.h>

#include "tmlib.h"

static void (*S_delegate_note_fn)(int);
static int S_delegate_note;

static void (*S_delegate_ptr_fn)(void *);
static void *S_delegate_ptr;

static void
S_delegate_note_adapter (void)
{
  S_delegate_note_fn (S_delegate_note);
}

static void
S_delegate_ptr_adapter (void)
{
  S_delegate_ptr_fn (S_delegate_ptr);
}

static void
S_delegate_echo_note (void)
{
}

void
delegate_call (delegate_t d)
{
  if (d.M_fn == S_delegate_note_adapter)
    {
      S_delegate_note_fn = d.UM_note.M_fn_note;
      S_delegate_note = d.UM_note.M_note;
    }
  else if (d.M_fn == S_delegate_ptr_adapter)
    {
      S_delegate_ptr_fn = d.UM_ptr.M_fn_ptr;
      S_delegate_ptr = d.UM_ptr.M_ptr;
    }
  else if (d.M_fn == S_delegate_echo_note)
    {
      sendl (d.UM_echo);
      return;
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
  d.M_fn = S_delegate_note_adapter;
  d.UM_note.M_fn_note = fn;
  d.UM_note.M_note = note;
  return d;
}

delegate_t
mkdelegate_ptr (void (*fn)(void *), void *ptr)
{
  delegate_t d;
  d.M_fn = S_delegate_ptr_adapter;
  d.UM_ptr.M_fn_ptr = fn;
  d.UM_ptr.M_ptr = ptr;
  return d;
}

delegate_t
mkdelegate_echo (const char *str)
{
  delegate_t d;
  d.M_fn = S_delegate_echo_note;
  d.UM_echo = str;
  return d;
}

#ifndef TMUILIB_H_INCLUDED
#define TMUILIB_H_INCLUDED

#include <tmlib.h>

#ifdef __cplusplus
extern "C"
{
#endif

extern delegate_t tmui_draw_fn;
extern delegate_t tmui_update_fn;

/* Initializes some parts of a library that do not depend on graphical context.
   Automatically called by 'tmui_init' if not previously. */
void tmui_preinit (void);

void tmui_init    (void);
void tmui_unload  (void);

/* You should put your update logic between 'tmui_begin_update' and
   'tmui_update' */
void tmui_begin_update   (void);
void tmui_update         (void);

/* Updates game state without waiting for frame end. */
void tmui_logical_update (void);

int  tmui_done    (void);
void tmui_close   (void);

/* Im going to deprecate all of that so no one cares. */
void tmui_setdraw (void (*)(void));

/* Can be set before 'tmui_init'. */
void tmui_verbose (void);

void tmui_screen_host_push (delegate_t update, delegate_t draw);
void tmui_screen_host_pop (void);

#ifdef __cplusplus
}
#endif

#endif /* TMUILIB_H_INCLUDED */


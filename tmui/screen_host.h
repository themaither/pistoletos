/* screen_host.h: Stack of screens
Copyright (C) 2026 TheMaither <themaither@gmail.com> */

#ifndef TMLIB_SCREEN_HOST_H_INCLUDED
#define TMLIB_SCREEN_HOST_H_INCLUDED

#include <stdio.h>

#ifdef __cplusplus
extern "C"
{
#endif

void screen_host_push (int desc,
                       int (*update)(int),
                       void (*draw)(int),
                       void (*signal)(int, int));

void screen_host_pop  (void);
void screen_host_kill  (int);

void screen_host_update (void);
void screen_host_draw   (void);

#ifdef __cplusplus
}
#endif

#endif /* TMLIB_SCREEN_HOST_H_INCLUDED */

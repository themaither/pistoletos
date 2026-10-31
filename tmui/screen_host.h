/* screen_host.h: Library for composing program screens in stack-based manner
Copyright (C) 2026 TheMaither <themaither@gmail.com> */

#ifndef TMUILIB_SCREEN_HOST_H_INCLUDED
#define TMUILIB_SCREEN_HOST_H_INCLUDED

#include <stdio.h>

#ifdef __cplusplus
extern "C"
{
#endif

void screen_host_push (int desc,
                       int  (*update)(int desc),
                       void (*draw)  (int desc),
                       void (*signal)(int desc, int signal));

void screen_host_pop  (void);
void screen_host_kill (int);

void screen_host_update (void);
void screen_host_draw   (void);

#ifdef __cplusplus
}
#endif

#endif /* TMUILIB_SCREEN_HOST_H_INCLUDED */

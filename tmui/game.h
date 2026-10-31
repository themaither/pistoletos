/* program.h: Program skeleton
Copyright (C) 2026 TheMaither <themaither@gmail.com> */

/* This library is used to initialize all tmlib and tmuilib system for lazy
   people who don't care */

#ifndef TMUILIB_GAME_H_INCLUDED
#define TMUILIB_GAME_H_INCLUDED

#ifdef __cplusplus
extern "C"
{
#endif

void game_init (int argc, char **argv);

void game_setupdate (void (*update)(void));
void game_setdraw   (void (*draw)  (void));

void game_loop (void);

void game_close (void);

#ifdef __cplusplus
}
#endif

#endif /* TMUILIB_GAME_H_INCLUDED */

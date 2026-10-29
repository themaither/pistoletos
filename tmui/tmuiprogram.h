/* program.h: Program skeleton
Copyright (C) 2026 TheMaither <themaither@gmail.com> */

#ifndef TMUILIB_PROGRAM_H_INCLUDED
#define TMUILIB_PROGRAM_H_INCLUDED

#ifdef __cplusplus
extern "C"
{
#endif

void tmuilib_program_init (int argc, char **argv);

void tmuilib_loop (void (*update)(void), void (*draw)(void));

void tmuilib_close (void);

#ifdef __cplusplus
}
#endif

#endif /* TMUILIB_PROGRAM_H_INCLUDED */

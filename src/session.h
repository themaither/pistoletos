/* session.h: game session
Copyright (C) 2026 TheMaither <themaither@gmail.com> */

#ifndef SESSION_H_INCLUDED
#define SESSION_H_INCLUDED

#ifdef __cplusplus
extern "C"
{
#endif

void session_init (void);
void autodep_session_init (void);
void session_draw (int);
int session_update (int);
void session_reset (void);

void level_x (float);
void level_y (float);
void level_width  (float);
void level_height (float);
int level_tag (const char *);
void level_mkrectangle (void);
void level_reset (void);

void session_start (void);
void session_clear (void);

#ifdef __cplusplus
}
#endif

#endif /* SESSION_H_INCLUDED */

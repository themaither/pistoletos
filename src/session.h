/* session.h: game session
Copyright (C) 2026 TheMaither <themaither@gmail.com> */

#ifndef SESSION_H_INCLUDED
#define SESSION_H_INCLUDED

#ifdef __cplusplus
extern "C"
{
#endif

extern int session_switch_to_next;
extern int session_next_level;
extern int session_levelno;
extern float session_camera_offset_x;
extern float session_camera_offset_y;

void session_init (void);
void session_draw (void);
void session_update (void);
void session (void);
void session_reset (void);

/* If set to 1, all 'level_*' functions would directly call 'session_*'
   functions without waiting for 'session_start'. */
extern int level_nodefering;

void session_x (float);
void session_y (float);
void session_width (float);
void session_height (float);
int session_tag (const char *);
void session_id (int);
void session_mkrectangle (void);

void level_x (float);
void level_y (float);
void level_width  (float);
void level_height (float);
int level_tag (const char *);
void level_id (int);
void level_mkrectangle (void);
void level_reset (void);
void level2session (void);

void session_start (void);
void session_setnote (int);
void session_clear (void);

void session_destroy_wall (int id);
void session_move_wall (int id, int x, int y, int speed);
void session_move_wall_rel (int id, int dx, int dy, int speed);
void session_kill_player (void);

#ifdef __cplusplus
}
#endif

#endif /* SESSION_H_INCLUDED */

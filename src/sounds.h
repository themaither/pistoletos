/* sounds.h: sounds
Copyright (C) 2026 TheMaither <themaither@gmail.com> */

#ifndef SOUNDS_H_INCLUDED
#define SOUNDS_H_INCLUDED

#ifdef __cplusplus
extern "C"
{
#endif

extern Sound sound_win_cue;
extern Sound sound_death_cue;
extern Sound sound_secret_cue;

extern Sound sound_title;
extern Sound sound_assignment;
extern Sound sound_roll;

void sound_init (void);

void sound_update (void);

void sound_enable (void);

void sound_disable (void);

int sound_enabled (void);

void sound_play_music (Sound *s);

void sound_play_cue (Sound s);


#ifdef __cplusplus
}
#endif

#endif /* SOUNDS_H_INCLUDED */

#include <config.h>

#include <stddef.h>
#include <raylib.h>
#include <assets/assets.h>
#include <stdio.h>

Sound sound_win_cue;
Sound sound_death_cue;
Sound sound_secret_cue;

Sound sound_title;
Sound sound_assignment;
Sound sound_roll;

static Sound *S_playing;
static int S_que_playing;
static Sound S_que;

static int S_enabled;

void
sound_init (void)
{
#ifdef PROFILE_WEB
  S_enabled = 0;
#else
  S_enabled = 1;
#endif

  S_playing = NULL;
  Wave win_wave = LoadWaveFromMemory(".wav", assets_win_cue, assets_win_cue_len);
  sound_win_cue = LoadSoundFromWave (win_wave);
  Wave death_wave = LoadWaveFromMemory(".wav", assets_death_cue, assets_death_cue_len);
  sound_death_cue = LoadSoundFromWave (death_wave);
  Wave secret_wave = LoadWaveFromMemory(".wav", assets_secret_cue, assets_secret_cue_len);
  sound_secret_cue = LoadSoundFromWave (secret_wave);
  Wave title_wave = LoadWaveFromMemory(".wav", assets_title, assets_title_len);
  sound_title = LoadSoundFromWave (title_wave);
  Wave assignment_wave = LoadWaveFromMemory(".wav", assets_assignment, assets_assignment_len);
  sound_assignment = LoadSoundFromWave (assignment_wave);
  Wave roll_wave = LoadWaveFromMemory(".wav", assets_roll, assets_roll_len);
  sound_roll = LoadSoundFromWave (roll_wave);
}

void
sound_enable (void)
{
  S_enabled = 1;
}

void
sound_disable (void)
{
  S_enabled = 0;
  if (S_playing)
    {
      StopSound (*S_playing);
      SetSoundVolume(*S_playing, 1.f);
    }
}

int
sound_enabled (void)
{
  return S_enabled;
}

void
sound_play_music (Sound *s)
{
  if (S_playing == s)
    return;

  if (S_playing)
    {
      StopSound (*S_playing);
      SetSoundVolume(*S_playing, 1.f);
    }

  S_playing = s;

  if (S_playing)
    {
      SetSoundVolume(*S_playing, 1.f);

      if (S_enabled)
      {
        PlaySound (*S_playing);
      }
    }
}

void
sound_play_cue (Sound s)
{
  S_que = s;
  S_que_playing = 1;
  if (S_playing)
    SetSoundVolume(*S_playing, 0.3f);
  if (S_enabled)
    PlaySound (s);
}

void
sound_update (void)
{
  if (S_playing && S_enabled && !IsSoundPlaying(*S_playing))
    {
      PlaySound (*S_playing);
    }
  if (S_que_playing && !IsSoundPlaying(S_que))
    {
      S_que_playing = 0;
      if (S_playing)
        SetSoundVolume(*S_playing, 1.f);
    }
}

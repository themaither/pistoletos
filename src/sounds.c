#include <config.h>

#include <stddef.h>
#include <raylib.h>
#include <assets/assets.h>

Sound sound_win_cue;
Sound sound_death_cue;

Sound sound_title;
Sound sound_assignment;
Sound sound_roll;

static Sound *S_playing;

static int S_enabled;

void
sound_init (void)
{
  S_enabled = 1;
  S_playing = NULL;
  Wave win_wave = LoadWaveFromMemory(".wav", assets_win_cue, assets_win_cue_len);
  sound_win_cue = LoadSoundFromWave (win_wave);
  Wave death_wave = LoadWaveFromMemory(".wav", assets_death_cue, assets_death_cue_len);
  sound_death_cue = LoadSoundFromWave (death_wave);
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
    StopSound (*S_playing);

  S_playing = s;

  PlaySound (*S_playing);
}

void
sound_play_cue (Sound s)
{
  if (S_enabled)
    PlaySound (s);
}

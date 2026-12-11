#include <config.h>

#include "smix.h"

#include <raylib.h>
#include <assert.h>
#include <tmlib.h>
#include <tmlib.hh>

static Sound *S_playing;
static int S_sfx_playing;
static Sound S_sfx;

static int S_enabled = 0;

static tmlib::linear_handle_allocator<32> S_halloc;
static Sound S_sounds[32];

extern "C" void
smix_preinit (void)
{
#ifdef PROFILE_WEB
  S_enabled = 0;
#else
  S_enabled = 1;
#endif

  optbus_push ("smix-enable", "Enables sound system", smix_enable);
  optbus_push ("smix-disable", "Disables sound system", smix_disable);
}

extern "C" void
smix_init (void)
{
  InitAudioDevice ();
}

extern "C" void
smix_unload (void)
{
  CloseAudioDevice ();
}

extern "C" void
smix_enable (void)
{
  S_enabled = 1;
  if (S_playing)
    {
      PlaySound (*S_playing);
      SetSoundVolume(*S_playing, 1.f);
    }
}

extern "C" void
smix_disable (void)
{
  S_enabled = 0;
  if (S_playing)
    {
      StopSound (*S_playing);
      SetSoundVolume(*S_playing, 1.f);
    }
}

extern "C" int
smix_enabled (void)
{
  return S_enabled;
}

extern "C" void
smix_play (int h)
{
  Sound *s = &S_sounds[h];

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

extern "C" void
smix_stop (void)
{
  if (S_playing)
    {
      StopSound (*S_playing);
      SetSoundVolume(*S_playing, 1.f);
    }
  S_playing = NULL;
}

extern "C" void
smix_play_sfx (int h)
{
  Sound s = S_sounds[h];

  S_sfx = s;
  S_sfx_playing = 1;
  if (S_playing)
    SetSoundVolume(*S_playing, 0.3f);
  if (S_enabled)
    PlaySound (s);
}

extern "C" void
smix_update (void)
{
  if (S_playing && S_enabled && !IsSoundPlaying(*S_playing))
    {
      PlaySound (*S_playing);
    }

  if (S_sfx_playing && !IsSoundPlaying(S_sfx))
    {
      S_sfx_playing = 0;
      if (S_playing)
        SetSoundVolume(*S_playing, 1.f);
    }
}

extern "C" int
smix_open_wav (uint8_t *data, size_t len)
{
  int i = S_halloc.open ();
  assert (("Assigning handle failed", i != -1));

  Wave wave = LoadWaveFromMemory(".wav", data, len);

  S_sounds[i] = LoadSoundFromWave (wave);

  UnloadWave (wave);
  return i;
}

extern "C" void
smix_close_wav (int h)
{
  UnloadSound (S_sounds[h]);
  S_halloc.close (h);
}

extern "C" int
smix_open_ogg (uint8_t *data, size_t len)
{
  int i = S_halloc.open ();
  assert (("Assigning handle failed", i != -1));

  Wave ogge = LoadWaveFromMemory(".ogg", data, len);

  S_sounds[i] = LoadSoundFromWave (ogge);

  UnloadWave (ogge);
  return i;
}

extern "C" void
smix_close_ogg (int h)
{
  UnloadSound (S_sounds[h]);
  S_halloc.close (h);
}

#include <config.h>

#include <smix.h>

int sound_title;
int sound_assignment;
int sound_suspense;
int sound_greennose;
int sound_win_sfx;
int sound_death_sfx;
int sound_secret_sfx;
int sound_explosion;
int sound_launch;

extern unsigned char assets_title_ogg[];
extern int assets_title_ogg_len;
extern unsigned char assets_assignment_ogg[];
extern int assets_assignment_ogg_len;
extern unsigned char assets_suspense_ogg[];
extern int assets_suspense_ogg_len;
extern unsigned char assets_greennose_ogg[];
extern int assets_greennose_ogg_len;
extern unsigned char assets_win_cue_wav[];
extern int assets_win_cue_wav_len;
extern unsigned char assets_death_cue_wav[];
extern int assets_death_cue_wav_len;
extern unsigned char assets_secret_cue_wav[];
extern int assets_secret_cue_wav_len;
extern unsigned char assets_explosion_wav[];
extern int assets_explosion_wav_len;
extern unsigned char assets_launch_ogg[];
extern int assets_launch_ogg_len;

void
load_sounds (void)
{
  sound_title = smix_open_ogg (assets_title_ogg, assets_title_ogg_len);
  sound_assignment
      = smix_open_ogg (assets_assignment_ogg, assets_assignment_ogg_len);
  sound_suspense = smix_open_ogg (assets_suspense_ogg, assets_suspense_ogg_len);
  sound_greennose = smix_open_ogg (assets_greennose_ogg, assets_greennose_ogg_len);
  sound_win_sfx = smix_open_wav (assets_win_cue_wav, assets_win_cue_wav_len);
  sound_death_sfx = smix_open_wav (assets_death_cue_wav, assets_death_cue_wav_len);
  sound_secret_sfx
      = smix_open_wav (assets_secret_cue_wav, assets_secret_cue_wav_len);
  sound_explosion
      = smix_open_wav (assets_explosion_wav, assets_explosion_wav_len);
  sound_launch = smix_open_ogg (assets_launch_ogg, assets_launch_ogg_len);
}

#ifndef TMUILIB_SMIX_H_INCLUDED
#define TMUILIB_SMIX_H_INCLUDED

#include <stddef.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C"
{
#endif

void smix_enable  (void);
void smix_disable (void);
int  smix_enabled (void);

int  smix_open_wav  (uint8_t *data, size_t len);
void smix_close_wav (int);
int  smix_open_ogg  (uint8_t *data, size_t len);
void smix_close_ogg (int);

void smix_play    (int);
void smix_stop    (void);

/* Cannot be stopped.  Plays over sound started using 'smix_play'. */
void smix_play_sfx (int);

#ifdef __cplusplus
}
#endif

#endif /* TMUILIB_SMIX_H_INCLUDED */



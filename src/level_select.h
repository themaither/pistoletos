/* level_select.h: level selector
Copyright (C) 2026 TheMaither <themaither@gmail.com> */

#ifndef LEVEL_SELECT_H_INCLUDED
#define LEVEL_SELECT_H_INCLUDED

#include <stdint.h>

#ifdef __cplusplus
extern "C"
{
#endif

void level_select_init (void);
void level_select_update (void);
void level_select_draw (void);
void level_select (void);

extern uint16_t level_select_secret;

#ifdef __cplusplus
}
#endif

#endif /* LEVEL_SELECT_H_INCLUDED */

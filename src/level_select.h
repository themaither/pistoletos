/* level_select.h: level selector
Copyright (C) 2026 TheMaither <themaither@gmail.com> */

#ifndef LEVEL_SELECT_H_INCLUDED
#define LEVEL_SELECT_H_INCLUDED

#ifdef __cplusplus
extern "C"
{
#endif

void level_select_init (void);
void autodep_level_select_init (void);
int level_select_update (int);
void level_select_draw (int);

#ifdef __cplusplus
}
#endif

#endif /* LEVEL_SELECT_H_INCLUDED */

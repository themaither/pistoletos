/* title.h: title screen
Copyright (C) 2026 TheMaither <themaither@gmail.com> */

#ifndef TITLE_H_INCLUDED
#define TITLE_H_INCLUDED

#ifdef __cplusplus
extern "C"
{
#endif

void title_init (void);
void autodep_title_init (void);
void title_draw (int);
int title_update (int);

#ifdef __cplusplus
}
#endif

#endif /* TITLE_H_INCLUDED */

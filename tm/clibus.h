/* clibus.h:
Copyright (C) 2026 TheMaither <themaither@gmail.com> */

#ifndef TMLIB_DLF_GETLINE_H_INCLUDED
#define TMLIB_DLF_GETLINE_H_INCLUDED

#include <stdio.h>

#ifdef __cplusplus
extern "C"
{
#endif

void clibus_push (const char *name, void (*fn)(void));
int clibus_eval (const char *field);

void clibus_doc (const char *);
void clibus_usage (const char *);
void clibus_apropos (void);

#ifdef __cplusplus
}
#endif

#endif /* TMLIB_DLF_GETLINE_H_INCLUDED */

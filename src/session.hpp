/* session.hpp: game session
Copyright (C) 2026 TheMaither <themaither@gmail.com> */

#ifndef SESSION_HPP_INCLUDED
#define SESSION_HPP_INCLUDED

#include <ui8_II.hpp>

class session : public ui8::control
{
public:
  session ();
  void draw (int x, int y, int width, int height) override;
  void update (int x, int y, int width, int height) override;
  void min_request (int *req_width, int *req_height) override;
  void reset ();
  int done ();
};

void level_x (float);
void level_y (float);
void level_width  (float);
void level_height (float);
int level_tag (const char *);
void level_mkrectangle ();

#endif /* SESSION_HPP_INCLUDED */

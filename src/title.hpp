/* title.hpp: title screen
Copyright (C) 2026 TheMaither <themaither@gmail.com> */

#ifndef TITLE_HPP_INCLUDED
#define TITLE_HPP_INCLUDED

#include <ui8_II.hpp>

class title : public ui8::control
{
private:
  ui8::button M_play_button;
  ui8::button M_quit_button;
  ui8::text M_text;
  ui8::border M_border;
  ui8::stack M_stack;
  ui8::center M_center;

public:
  title ();

  void draw (int x, int y, int width, int height) override;
  void update (int x, int y, int width, int height) override;
  void min_request (int *req_width, int *req_height) override;

  int playing ();
  int quitting ();
};

#endif /* TITLE_HPP_INCLUDED */

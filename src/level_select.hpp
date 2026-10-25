/* level_select.hpp: level selector
Copyright (C) 2026 TheMaither <themaither@gmail.com> */

#ifndef LEVEL_SELECT_HPP_INCLUDED
#define LEVEL_SELECT_HPP_INCLUDED

#include <ui8_II.hpp>

class level_select : public ui8::control
{
private:
  void (*M_selected)(int);
  ui8::button M_level_1;

public:
  level_select (void (*selected)(int));
  void draw (int x, int y, int width, int height) override;
  void update (int x, int y, int width, int height) override;
  void min_request (int *req_width, int *req_height) override;
};

#endif /* LEVEL_SELECT_HPP_INCLUDED */

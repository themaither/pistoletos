/* ui8_II.hpp: ui8 the second
Copyright (C) 2026 TheMaither <themaither@gmail.com> */

#ifndef UI8_II_HPP_INCLUDED
#define UI8_II_HPP_INCLUDED

#include <raylib.h>
#include <vector>
#include <set>

namespace ui8
{

extern int selected;
extern int handled;

struct control
{
  virtual void draw (int x, int y, int width, int height);
  virtual void update (int x, int y, int width, int height);
  virtual void min_request (int *req_width, int *req_height);
  virtual int interactive ();
};

struct text : public ui8::control
{
  const char *M_text;
  int M_text_length;
  void set_text (const char *);
  void draw (int x, int y, int width, int height) override;
  void update (int x, int y, int width, int height) override;
  void min_request (int *req_width, int *req_height) override;
  int interactive () override;
};

struct button_container : public ui8::control
{
  ui8::control *M_control;
  int M_pressed = 0;
  int M_note = 0;
  Color M_neutral = GRAY;
  Color M_accent = BLUE;
  void (*M_action)(int) = NULL;

  void draw (int x, int y, int width, int height) override;
  void update (int x, int y, int width, int height) override;
  void min_request (int *req_width, int *req_height) override;
  int pressed ();
};

struct button : public ui8::control
{
  ui8::text M_text;
  ui8::button_container M_button_container;

  void set_text (const char *);
  void draw (int x, int y, int width, int height) override;
  void update (int x, int y, int width, int height) override;
  void min_request (int *req_width, int *req_height) override;
  int pressed ();
};

struct border : public ui8::control
{
  ui8::control *M_control;
  Color M_accent;
  Color M_light;
  Color M_dark;

  void accent_color (Color);
  void light_color (Color);
  void dark_color (Color);
  void draw (int x, int y, int width, int height) override;
  void update (int x, int y, int width, int height) override;
  void min_request (int *req_width, int *req_height) override;
};

struct center : public ui8::control
{
  ui8::control *M_control;

  void draw (int x, int y, int width, int height) override;
  void update (int x, int y, int width, int height) override;
  void min_request (int *req_width, int *req_height) override;
};

struct stack : public ui8::control
{
  std::vector<ui8::control *> M_controls;
  std::vector<int> M_selids;
  int M_whaton = 0;
  int M_whaton_cap = 0;

  void push (ui8::control &control);
  void draw (int x, int y, int width, int height) override;
  void update (int x, int y, int width, int height) override;
  void min_request (int *req_width, int *req_height) override;
};

struct hstack : public ui8::control
{
  std::vector<ui8::control *> M_controls;
  std::vector<int> M_selids;
  int M_whaton = 0;
  int M_whaton_cap = 0;

  void push (ui8::control &control);
  void draw (int x, int y, int width, int height) override;
  void update (int x, int y, int width, int height) override;
  void min_request (int *req_width, int *req_height) override;
};

struct custom : public ui8::control
{
  int M_descriptor;
  int M_interactive;
  void (*M_update)(int, int, int, int, int);
  void (*M_draw)(int, int, int, int, int);
  void (*M_min_request)(int, int *, int *);
  void draw (int x, int y, int width, int height) override;
  void update (int x, int y, int width, int height) override;
  void min_request (int *req_width, int *req_height) override;
  int interactive () override;
};

} /* namespace ui8 */

#endif /* UI8_II_HPP_INCLUDED */

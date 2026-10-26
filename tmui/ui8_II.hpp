/* ui8_II.hpp: ui8 the second
Copyright (C) 2026 TheMaither <themaither@gmail.com> */

#ifndef UI8_II_H_INCLUDED
#define UI8_II_H_INCLUDED

#include <raylib.h>
#include <vector>
#include <set>

namespace ui8
{

extern int selected;

class control
{
public:
  virtual void draw (int x, int y, int width, int height);
  virtual void update (int x, int y, int width, int height);
  virtual void min_request (int *req_width, int *req_height);
};

class text : public ui8::control
{
private:
  const char *M_text;
  int M_text_length;

public:
  text (const char *text);

  void draw (int x, int y, int width, int height) override;
  void update (int x, int y, int width, int height) override;
  void min_request (int *req_width, int *req_height) override;
};

class button_container : public ui8::control
{
private:
  ui8::control *M_control;
  void (*M_action)(void);

public:
  button_container (ui8::control &, void (*action)(void));

  void draw (int x, int y, int width, int height) override;
  void update (int x, int y, int width, int height) override;
  void min_request (int *req_width, int *req_height) override;
};

class button : public ui8::control
{
private:
  ui8::text M_text;
  ui8::button_container M_button_container;

public:
  button (const char *text, void (*action)(void));

  void draw (int x, int y, int width, int height) override;
  void update (int x, int y, int width, int height) override;
  void min_request (int *req_width, int *req_height) override;
};

class border : public ui8::control
{
private:
  ui8::control *M_control;
  Color M_accent;
  Color M_light;
  Color M_dark;

public:
  border (ui8::control &control);

  void accent_color (Color);
  void light_color (Color);
  void dark_color (Color);
  void draw (int x, int y, int width, int height) override;
  void update (int x, int y, int width, int height) override;
  void min_request (int *req_width, int *req_height) override;
};

class center : public ui8::control
{
private:
  ui8::control *M_control;

public:
  center (ui8::control &control);

  void draw (int x, int y, int width, int height) override;
  void update (int x, int y, int width, int height) override;
  void min_request (int *req_width, int *req_height) override;
};

class stack : public ui8::control
{
private:
  std::vector<ui8::control *> M_controls;
  std::vector<int> M_selids;
  int M_whaton = 0;
  int M_whaton_cap = 0;

public:
  void push (ui8::control &control);
  void push_nosel (ui8::control &control);
  void draw (int x, int y, int width, int height) override;
  void update (int x, int y, int width, int height) override;
  void min_request (int *req_width, int *req_height) override;
};

} /* namespace ui8 */

#endif /* UI8_II_H_INCLUDED */

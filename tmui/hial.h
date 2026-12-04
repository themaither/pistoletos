#ifndef TMUILIB_HIAL_H_INCLUDED
#define TMUILIB_HIAL_H_INCLUDED

#ifdef __cplusplus
extern "C"
{
#endif

void hial_press   (void);
void hial_release (void);

int  hial_pressed  (void);
int  hial_held     (void);
int  hial_released (void);

void hial_cancel (void);

enum {
  HIAL_DIR_LEFT,
  HIAL_DIR_DOWN,
  HIAL_DIR_UP,
  HIAL_DIR_RIGHT
};

void hial_dir_press   (int);
void hial_dir_release (void);

int  hial_dir_pressed  (int);

int hial_mouse (void);
int hial_mouse_x (void);
int hial_mouse_y (void);

#ifdef __cplusplus
}
#endif

#endif /* TMUILIB_HIAL_H_INCLUDED */


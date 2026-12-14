#include <config.h>
#include <session.h>
#include <tmlib.h>

void
levels (int note)
{
  session_switch_to_next = 0;
  level_reset ();
  session_levelno = note;
  switch (note)
    {
    case 0:
      break;
    case 1:
#include <levels/l1.lvl.h>
      session_switch_to_next = 1;
      session_next_level = 2;
      break;
    case 2:
#include <levels/l2.lvl.h>
      session_switch_to_next = 1;
      session_next_level = 3;
      break;
    case 3:
#include <levels/l3.lvl.h>
      session_switch_to_next = 1;
      session_next_level = 4;
      break;
    case 4:
#include <levels/l4.lvl.h>
      session_switch_to_next = 1;
      session_next_level = 5;
      break;
    case 5:
#include <levels/l5.lvl.h>
      session_switch_to_next = 1;
      session_next_level = 6;
      break;
    case 6:
      session_setnote (1);
#include <levels/l6.lvl.h>
      session_switch_to_next = 1;
      session_next_level = 7;
      break;
    case 7:
#include <levels/l7.lvl.h>
      session_switch_to_next = 1;
      session_next_level = 8;
      break;
    case 8:
#include <levels/l8.lvl.h>
      session_switch_to_next = 1;
      session_next_level = 9;
      break;
    case 9:
      session_setnote (2);
#include <levels/l9.lvl.h>
      session_switch_to_next = 1;
      session_next_level = 10;
      break;
    case 10:
#include <levels/l10.lvl.h>
      session_switch_to_next = 1;
      session_next_level = 11;
      break;
    case 11:
#include <levels/l11.lvl.h>
      session_switch_to_next = 1;
      session_next_level = 12;
      break;
    case 12:
#include <levels/l12.lvl.h>
      break;
    case 13:
#include <levels/l13.lvl.h>
      session_switch_to_next = 1;
      session_next_level = 14;
      break;
    case 14:
#include <levels/l14.lvl.h>
      session_switch_to_next = 1;
      session_next_level = 15;
      break;
    case 15:
#include <levels/l15.lvl.h>
      break;
    case 16:
#include <levels/l16.lvl.h>
      session_switch_to_next = 1;
      session_next_level = 17;
      break;
    case 17:
#include <levels/l17.lvl.h>
      session_switch_to_next = 1;
      session_next_level = 18;
      break;
    case 18:
#include <levels/l18.lvl.h>
      session_switch_to_next = 1;
      session_next_level = 19;
      break;
    case 19:
#include <levels/l19.lvl.h>
      session_switch_to_next = 1;
      session_next_level = 20;
      break;
    case 20:
#include <levels/l20.lvl.h>
      session_switch_to_next = 1;
      session_next_level = 21;
      break;
    case 21:
#include <levels/l21.lvl.h>
      session_switch_to_next = 1;
      session_next_level = 23;
      break;
    case 22:
#include <levels/l22.lvl.h>
      session_switch_to_next = 1;
      session_next_level = 24;
      break;
    case 23:
#include <levels/l23.lvl.h>
      session_switch_to_next = 1;
      session_next_level = 22;
      break;
    case 24:
#include <levels/l24.lvl.h>
      session_switch_to_next = 1;
      session_next_level = 25;
      break;
    case 25:
#include <levels/l25.lvl.h>
      break;
    }
}

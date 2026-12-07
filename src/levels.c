#include <config.h>

#include <tmlib.h>
#include <session.h>

void
levels (int note)
{
  level_reset ();
  switch (note)
    {
    case 0:
      break;
    case 1:
#include <levels/l1.lvl.h>
      break;
    case 2:
#include <levels/l2.lvl.h>
      break;
    case 3:
#include <levels/l3.lvl.h>
      break;
    case 4:
#include <levels/l4.lvl.h>
      break;
    case 5:
#include <levels/l5.lvl.h>
      break;
    case 6:
      session_setnote (1);
#include <levels/l6.lvl.h>
      break;
    case 7:
#include <levels/l7.lvl.h>
      break;
    case 8:
#include <levels/l8.lvl.h>
      break;
    case 9:
      session_setnote (2);
#include <levels/l9.lvl.h>
      break;
    case 10:
#include <levels/l10.lvl.h>
      break;
    case 11:
#include <levels/l11.lvl.h>
      break;
    case 12:
#include <levels/l12.lvl.h>
      break;
    case 13:
#include <levels/l13.lvl.h>
      break;
    case 14:
#include <levels/l14.lvl.h>
      break;
    case 15:
#include <levels/l15.lvl.h>
      break;
    }
}

#include <config.h>

#include <tmlib.h>
#include <tmuilib.h>
#include <ui8.h>

extern "C" void test_site (void);
void
test_site (void)
{
  static int S_c;
  if (sit == SITINIT)
    {
      ui8_text ("Hello");
      ui8_button (nodelegate ());
      S_c = ui8_hold ();
    }

  ui8_begin_host ();
  ui8 (S_c, 0, 0, 640, 400);
  ui8_host ();
}

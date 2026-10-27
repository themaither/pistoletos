noinst_LIBRARIES = libtmui.a
libtmui_a_SOURCES = btn.c btn.h \
                    ui8_II.cpp ui8_II.hpp \
                    ui8_II_c.cpp ui8_II.h \
                    screen_host.cpp screen_host.h

libtmui_a_DEPENDENCIES = ../lib/libgnu.a ../tm/libtm.a
libtmui_a_CPPFLAGS = -I$(srcdir)/../lib -I../lib \
                     -I${srcdir}/../tm

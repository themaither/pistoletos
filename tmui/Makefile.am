noinst_LIBRARIES = libtmui.a
libtmui_a_SOURCES = btn.c btn.h \
                    ui8_II.cpp ui8_II.hpp \
                    ui8_II_c.cpp ui8_II.h \
                    screen_host.cpp screen_host.h \
                    game.c game.h \
                    impl_tools.hpp \
                    ui8_II_text.hpp ui8_II_button.hpp ui8_II_center.hpp \
                    ui8_II_border.hpp ui8_II_stack.hpp

libtmui_a_DEPENDENCIES = ../lib/libgnu.a ../tm/libtm.a ${RAYLIB_DEPENDENCIES}
libtmui_a_CPPFLAGS = ${RAYLIB_CFLAGS} \
                     -I$(srcdir)/../lib -I../lib \
                     -I${srcdir}/../tm

../raylib/raylib/libraylib.a :
	emcmake cmake ${srcdir}/../raylib -B ../raylib
	cd ../raylib; make

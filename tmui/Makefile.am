noinst_LIBRARIES = libtmui.a
libtmui_a_SOURCES = btn.c btn.h \
                    ui8_II.cpp ui8_II.h \
                    screen_host.cpp screen_host.h \
                    game.c game.h \
                    impl_tools.hpp \
                    bits/ui8_II/text.hpp bits/ui8_II/button.hpp \
                    bits/ui8_II/center.hpp \
                    bits/ui8_II/border.hpp bits/ui8_II/stack.hpp \
                    bits/ui8_II/append_top.hpp \
                    bits/ui8_II/conditional.hpp

libtmui_a_DEPENDENCIES = ../lib/libgnu.a ../tm/libtm.a ${RAYLIB_DEPENDENCIES}
libtmui_a_CPPFLAGS = ${RAYLIB_CFLAGS} \
                     -I$(srcdir)/../lib -I../lib \
                     -I${srcdir}/../tm

../raylib/raylib/libraylib.a :
	emcmake cmake ${srcdir}/../raylib -B ../raylib
	cd ../raylib; make

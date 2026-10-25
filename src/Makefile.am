bin_PROGRAMS = pistoletos

pistoletos_SOURCES = main.cpp \
                     ui8_II.cpp ui8_II.hpp \
                     btn.c btn.h \
                     imath.c imath.h \
                     session.cpp session.hpp \
                     title.cpp title.hpp \
                     level_select.cpp level_select.hpp

pistoletos_CPPFLAGS = -g -I${srcdir} \
                ${RAYLIB_CFLAGS} \
                -I${srcdir}/../tm $(READLINE_CFLAGS) \
                -I${srcdir}/../lib -I../lib

pistoletos_LDADD = -lm $(HARD_LOCALE_LIB) $(LIBC32CONV) \
               ${EMSCRIPTEN_LDFLAGS} \
               $(LIBUNISTRING) $(MBRTOWC_LIB) $(SETLOCALE_NULL_LIB) ${LIBGNU} \
               -L../tm -ltm \
               -L../lib -lgnu \
               $(READLINE_LIBS) \
               ${RAYLIB_LIBS}

pistoletos_DEPENDENCIES = ${RAYLIB_DEPENDENCIES} ../tm/libtm.a

../raylib/raylib/libraylib.a :
	emcmake cmake ${srcdir}/../raylib -B ../raylib
	cd ../raylib; make

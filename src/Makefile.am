SUBDIRS = assets
EXTRA_DIST = levels

bin_PROGRAMS = pistoletos

pistoletos_SOURCES = main.cpp \
                     session.cpp session.h \
                     title.c title.h \
                     level_select.c level_select.h

BUILT_SOURCES = test.lvl.h hard_1.lvl.h
CLEANFILES = test.lvl.h hard_1.lvl.h

test.lvl.h : ${srcdir}/levels/convert.pl ${srcdir}/levels/test.lvl.dlf
	${srcdir}/levels/convert.pl <${srcdir}/levels/test.lvl.dlf >test.lvl.h

hard_1.lvl.h : ${srcdir}/levels/convert.pl ${srcdir}/levels/hard_1.lvl.dlf
	${srcdir}/levels/convert.pl <${srcdir}/levels/hard_1.lvl.dlf >hard_1.lvl.h

nodist_pistoletos_SOURCES = test.lvl.h hard_1.lvl.h

pistoletos_CPPFLAGS = -g -I${srcdir} \
                ${RAYLIB_CFLAGS} \
                -I${srcdir}/../tm \
                -I${srcdir}/../tmui \
                -I../levels \
                -Iassets \
                $(READLINE_CFLAGS) \
                -I${srcdir}/../lib -I../lib

pistoletos_LDADD = -lm $(HARD_LOCALE_LIB) $(LIBC32CONV) \
               ${EMSCRIPTEN_LDFLAGS} \
               $(LIBUNISTRING) $(MBRTOWC_LIB) $(SETLOCALE_NULL_LIB) ${LIBGNU} \
               -L../tmui -ltmui \
               -L../tm -ltm \
               -L../lib -lgnu \
               -Lassets -lassets \
               $(READLINE_LIBS) \
               ${RAYLIB_LIBS}

pistoletos_DEPENDENCIES = ${RAYLIB_DEPENDENCIES} \
                          ../tm/libtm.a \
                          ../tmui/libtmui.a \
                          assets/libassets.a

../raylib/raylib/libraylib.a :
	emcmake cmake ${srcdir}/../raylib -B ../raylib
	cd ../raylib; make

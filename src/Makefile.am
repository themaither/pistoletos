SUBDIRS = assets
EXTRA_DIST = levels

bin_PROGRAMS = pistoletos

pistoletos_SOURCES = main.cpp \
                     session.cpp session.h \
                     title.c title.h \
                     level_select.c level_select.h \
                     sounds.c sounds.h

BUILT_SOURCES = test.lvl.h hard_1.lvl.h \
                l1.lvl.h l2.lvl.h l3.lvl.h l4.lvl.h l5.lvl.h l6.lvl.h l7.lvl.h \
                l8.lvl.h l9.lvl.h l10.lvl.h l11.lvl.h \
                h1.lvl.h h2.lvl.h h3.lvl.h h4.lvl.h h5.lvl.h
CLEANFILES = test.lvl.h hard_1.lvl.h \
             l1.lvl.h l2.lvl.h l3.lvl.h l4.lvl.h l5.lvl.h l6.lvl.h l7.lvl.h \
             l8.lvl.h l9.lvl.h l10.lvl.h l11.lvl.h \
             h1.lvl.h h2.lvl.h h3.lvl.h h4.lvl.h h5.lvl.h

test.lvl.h : ${srcdir}/levels/convert.pl ${srcdir}/levels/test.lvl.dlf
	${srcdir}/levels/convert.pl <${srcdir}/levels/test.lvl.dlf >test.lvl.h

hard_1.lvl.h : ${srcdir}/levels/convert.pl ${srcdir}/levels/hard_1.lvl.dlf
	${srcdir}/levels/convert.pl <${srcdir}/levels/hard_1.lvl.dlf >hard_1.lvl.h

l1.lvl.h : ${srcdir}/levels/convert.pl ${srcdir}/levels/original/l1.lvl.dlf
	${srcdir}/levels/convert.pl <${srcdir}/levels/original/l1.lvl.dlf >l1.lvl.h
l2.lvl.h : ${srcdir}/levels/convert.pl ${srcdir}/levels/original/l2.lvl.dlf
	${srcdir}/levels/convert.pl <${srcdir}/levels/original/l2.lvl.dlf >l2.lvl.h
l3.lvl.h : ${srcdir}/levels/convert.pl ${srcdir}/levels/original/l3.lvl.dlf
	${srcdir}/levels/convert.pl <${srcdir}/levels/original/l3.lvl.dlf >l3.lvl.h
l4.lvl.h : ${srcdir}/levels/convert.pl ${srcdir}/levels/original/l4.lvl.dlf
	${srcdir}/levels/convert.pl <${srcdir}/levels/original/l4.lvl.dlf >l4.lvl.h
l5.lvl.h : ${srcdir}/levels/convert.pl ${srcdir}/levels/original/l5.lvl.dlf
	${srcdir}/levels/convert.pl <${srcdir}/levels/original/l5.lvl.dlf >l5.lvl.h
l6.lvl.h : ${srcdir}/levels/convert.pl ${srcdir}/levels/original/l6.lvl.dlf
	${srcdir}/levels/convert.pl <${srcdir}/levels/original/l6.lvl.dlf >l6.lvl.h
l7.lvl.h : ${srcdir}/levels/convert.pl ${srcdir}/levels/original/l7.lvl.dlf
	${srcdir}/levels/convert.pl <${srcdir}/levels/original/l7.lvl.dlf >l7.lvl.h
l8.lvl.h : ${srcdir}/levels/convert.pl ${srcdir}/levels/original/l8.lvl.dlf
	${srcdir}/levels/convert.pl <${srcdir}/levels/original/l8.lvl.dlf >l8.lvl.h
l9.lvl.h : ${srcdir}/levels/convert.pl ${srcdir}/levels/original/l9.lvl.dlf
	${srcdir}/levels/convert.pl <${srcdir}/levels/original/l9.lvl.dlf >l9.lvl.h
l10.lvl.h : ${srcdir}/levels/convert.pl ${srcdir}/levels/original/l10.lvl.dlf
	${srcdir}/levels/convert.pl <${srcdir}/levels/original/l10.lvl.dlf >l10.lvl.h
l11.lvl.h : ${srcdir}/levels/convert.pl ${srcdir}/levels/original/l11.lvl.dlf
	${srcdir}/levels/convert.pl <${srcdir}/levels/original/l11.lvl.dlf >l11.lvl.h

h1.lvl.h : ${srcdir}/levels/convert.pl ${srcdir}/levels/original/h1.lvl.dlf
	${srcdir}/levels/convert.pl <${srcdir}/levels/original/h1.lvl.dlf >h1.lvl.h
h2.lvl.h : ${srcdir}/levels/convert.pl ${srcdir}/levels/original/h2.lvl.dlf
	${srcdir}/levels/convert.pl <${srcdir}/levels/original/h2.lvl.dlf >h2.lvl.h
h3.lvl.h : ${srcdir}/levels/convert.pl ${srcdir}/levels/original/h3.lvl.dlf
	${srcdir}/levels/convert.pl <${srcdir}/levels/original/h3.lvl.dlf >h3.lvl.h
h4.lvl.h : ${srcdir}/levels/convert.pl ${srcdir}/levels/original/h4.lvl.dlf
	${srcdir}/levels/convert.pl <${srcdir}/levels/original/h4.lvl.dlf >h4.lvl.h
h5.lvl.h : ${srcdir}/levels/convert.pl ${srcdir}/levels/original/h5.lvl.dlf
	${srcdir}/levels/convert.pl <${srcdir}/levels/original/h5.lvl.dlf >h5.lvl.h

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

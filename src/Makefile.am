SUBDIRS = levels
bin_PROGRAMS = pistoletos
pistoletos_CFLAGS = $(RAYLIB_CFLAGS)
pistoletos_CXXFLAGS = $(RAYLIB_CFLAGS)

pistoletos_CPPFLAGS = -I$(top_srcdir)/ui8 \
                   -I$(top_srcdir)/tmui \
                   -I$(top_srcdir)/tm \
                   -I$(top_srcdir)/lib -I$(top_builddir)/lib

pistoletos_LDADD = -L$(top_builddir)/ui8 -lui8 \
                -L$(top_builddir)/tmui -ltmui \
                -L$(top_builddir)/tm -ltm \
                $(RAYLIB_LIBS) \
                -L$(top_builddir)/lib -lgnu \
                -lm \
                $(EMSCRIPTEN_LDFLAGS)

pistoletos_DEPENDENCIES = $(top_builddir)/ui8/libui8.a $(top_builddir)/tmui/libtmui.a $(top_builddir)/tm/libtm.a

pistoletos_SOURCES = main.cc \
                  session.cc session.h session_cli.c \
                  level.hh level.cc level_cli.c \
                  title.c title.h \
                  level_select.c level_select.h \
                  levels.c \
                  textures.c sounds.c \
                  l24l.cc l25l.cc

nodist_pistoletos_SOURCES = assets.c

ASSETS = $(srcdir)/assets/assignment.ogg \
         $(srcdir)/assets/bg.png \
         $(srcdir)/assets/bg0.png \
         $(srcdir)/assets/bg1.png \
         $(srcdir)/assets/bg2.png \
         $(srcdir)/assets/bg3.png \
         $(srcdir)/assets/bg4.png \
         $(srcdir)/assets/bg5.png \
         $(srcdir)/assets/tree.png \
         $(srcdir)/assets/contraption.png \
         $(srcdir)/assets/contraption2.png \
         $(srcdir)/assets/death_cue.wav \
         $(srcdir)/assets/player.png \
         $(srcdir)/assets/roll.ogg \
         $(srcdir)/assets/secret_cue.wav \
         $(srcdir)/assets/pickup.png \
         $(srcdir)/assets/tile1.png \
         $(srcdir)/assets/tile2.png \
         $(srcdir)/assets/tile3.png \
         $(srcdir)/assets/tile4.png \
         $(srcdir)/assets/tile5.png \
         $(srcdir)/assets/tile6.png \
         $(srcdir)/assets/tile7.png \
         $(srcdir)/assets/tile8.png \
         $(srcdir)/assets/tile9.png \
         $(srcdir)/assets/explosion1.png \
         $(srcdir)/assets/explosion2.png \
         $(srcdir)/assets/fire.png \
         $(srcdir)/assets/explosion.wav \
         $(srcdir)/assets/launch.ogg \
         $(srcdir)/assets/title.ogg \
         $(srcdir)/assets/suspense.ogg \
         $(srcdir)/assets/greennose.ogg \
         $(srcdir)/assets/win_cue.wav \
         $(srcdir)/assets/greennose.png \
         $(srcdir)/assets/greennose2.png \
         $(srcdir)/assets/lights1.png \
         $(srcdir)/assets/lights2.png

BUILT_SOURCES = assets.c

assets.c : Makefile $(top_srcdir)/bin2c $(ASSETS)
	$(top_srcdir)/bin2c $(ASSETS) >assets.c

www : Makefile pistoletos $(top_srcdir)/tmui/shell.html
	install -D pistoletos www/pistoletos.js
	install -D pistoletos.wasm www/pistoletos.wasm
	sed 's/{{{ SCRIPT }}}/<script src="pistoletos.js"><\/script>/' <$(top_srcdir)/tmui/shell.html >www/index.html

clean-local :
	rm -rf www


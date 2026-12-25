SUBDIRS = levels assets
bin_PROGRAMS = pistoletos
pistoletos_CFLAGS = $(RAYLIB_CFLAGS)
pistoletos_CXXFLAGS = $(RAYLIB_CFLAGS) $(ENTT_LIBS)

pistoletos_CPPFLAGS = -I$(top_srcdir)/ui8 \
                   -I$(top_srcdir)/tmui \
                   -I$(top_srcdir)/tm \
                   -I$(top_srcdir)/lib -I$(top_builddir)/lib

pistoletos_LDADD = -L$(top_builddir)/ui8 -lui8 \
                   -L$(top_builddir)/tmui -ltmui \
                   -L$(top_builddir)/tm -ltm \
                   -L$(builddir)/assets -lassets \
                   $(RAYLIB_LIBS) \
                   $(ENTT_LIBS) \
                   -L$(top_builddir)/lib -lgnu \
                   -lm \
                   $(EMSCRIPTEN_LDFLAGS)

pistoletos_DEPENDENCIES = $(top_builddir)/ui8/libui8.a $(top_builddir)/tmui/libtmui.a $(top_builddir)/tm/libtm.a $(builddir)/assets/libassets.a

pistoletos_SOURCES = main.cc \
                  session.cc session.h session_cli.c bits/session/level_interface.hh \
                  bits/session/bonus.hh \
                  bits/session/triggers.hh \
                  bits/session/camera.hh \
                  bits/session/pause_screen.hh \
                  bits/session/special_levels.hh \
                  bits/session/walls.hh \
                  bits/session/player.hh \
                  bits/session/bullets.hh \
                  bits/session/info_screens.hh \
                  level.hh level.cc level_cli.c \
                  title.c title.h \
                  level_select.c level_select.h \
                  levels.c \
                  bits/l25l/land.hh bits/l25l/snowball_attack.hh\
                  test_site.cc

www : Makefile pistoletos $(top_srcdir)/tmui/shell.html
	install -D pistoletos www/pistoletos.js
	install -D pistoletos.wasm www/pistoletos.wasm
	sed 's/{{{ SCRIPT }}}/<script src="pistoletos.js"><\/script>/' <$(top_srcdir)/tmui/shell.html >www/index.html

clean-local :
	rm -rf www


noinst_PROGRAMS = example
example_CFLAGS = $(RAYLIB_CFLAGS)
example_CXXFLAGS = $(RAYLIB_CFLAGS)

example_CPPFLAGS = -I$(top_srcdir)/ui8 \
                   -I$(top_srcdir)/tmui \
                   -I$(top_srcdir)/tm \
                   -I$(top_srcdir)/lib -I$(top_builddir)/lib

example_LDADD = -L$(top_builddir)/ui8 -lui8 \
                -L$(top_builddir)/tmui -ltmui \
                -L$(top_builddir)/tm -ltm \
                $(RAYLIB_LIBS) \
                -L$(top_builddir)/lib -lgnu \
                -lm \
                $(EMSCRIPTEN_LDFLAGS)

example_DEPENDENCIES = $(top_builddir)/ui8/libui8.a $(top_builddir)/tmui/libtmui.a $(top_builddir)/tm/libtm.a

example_SOURCES = main.cc
nodist_example_SOURCES = assets.c

ASSETS = $(srcdir)/ui8.png
BUILT_SOURCES = assets.c

assets.c : Makefile $(top_srcdir)/bin2c
	$(top_srcdir)/bin2c $(ASSETS) >assets.c

www : Makefile example $(top_srcdir)/tmui/shell.html
	install -D example www/example.js
	install -D example.wasm www/example.wasm
	sed 's/{{{ SCRIPT }}}/<script src="example.js"><\/script>/' <$(top_srcdir)/tmui/shell.html >www/index.html

clean-local :
	rm -rf www


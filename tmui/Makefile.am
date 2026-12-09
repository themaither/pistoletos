noinst_LIBRARIES = libtmui.a
libtmui_a_SOURCES = tmuilib.h tmui.c \
                    gal.h gal.c gal_png.cc \
                    hial.h hial.c hial_cli.c hial_raylib.c \
                    smix.h smix.cc smix_cli.c \
                    screen_host.cc

libtmui_a_CPPFLAGS = -I$(top_srcdir)/lib -I$(top_builddir)/lib \
                     -I$(top_srcdir)/tm

libtmui_a_CFLAGS = $(RAYLIB_CFLAGS)
libtmui_a_CXXFLAGS = $(RAYLIB_CFLAGS)

libtmui_a_DEPENDENCIES = $(top_builddir)/tm/libtm.a


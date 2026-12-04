noinst_LIBRARIES = libui8.a
libui8_a_SOURCES = ui8.cc ui8.h \
                   text.cc \
                   button.cc \
                   center.cc \
                   border.cc \
                   stack.cc \
                   append.cc \
                   replace_if.cc

libui8_a_CPPFLAGS = -I$(top_srcdir)/tmui \
                    -I$(top_srcdir)/tm \
                    -I$(top_srcdir)/lib -I$(top_builddir)/lib

libui8_a_CFLAGS = $(RAYLIB_CFLAGS)
libui8_a_CXXFLAGS = $(RAYLIB_CFLAGS)

libui8_a_DEPENDENCIES = $(top_builddir)/tmui/libtmui.a $(top_builddir)/tm/libtm.a


noinst_LIBRARIES = libtm.a
libtm_a_SOURCES = tmlib.h tmlib.hh tmlib.c \
                  progmsg.c \
                  math.c \
                  strdupf.c \
                  delegate.c \
                  strwstok.c \
                  strfields.c \
                  strpre.c \
                  com.cc \
                  screen_host.cc \
                  clibus.cc

if FOREIGN
libtm_a_SOURCES += optbus_foreign.c iosync_foreign.c
else
libtm_a_SOURCES += optbus.c iosync.c
endif

libtm_a_CPPFLAGS = -I$(top_srcdir)/lib -I$(top_builddir)/lib

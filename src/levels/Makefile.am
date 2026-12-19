LEVELS = \
l1.lvl.h l2.lvl.h l3.lvl.h l4.lvl.h l5.lvl.h l6.lvl.h l7.lvl.h l8.lvl.h \
l9.lvl.h l10.lvl.h l11.lvl.h l12.lvl.h l13.lvl.h l14.lvl.h l15.lvl.h l16.lvl.h \
l17.lvl.h l18.lvl.h l19.lvl.h l20.lvl.h l21.lvl.h l22.lvl.h l23.lvl.h \
l24.lvl.h l25.lvl.h

all : Makefile $(builddir)/levels.mk $(LEVELS)

$(builddir)/levels.mk : Makefile $(srcdir)/gendeps
	$(srcdir)/gendeps $(srcdir)/original >$(builddir)/levels.mk

BUILT_SOURCES = $(LEVELS)
CLEANFILES = $(LEVELS)
EXTRA_DIST = $(LEVELS) convert svg2rects.xslt rects2lvl convert gendeps

include $(builddir)/levels.mk

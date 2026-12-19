all : libassets.a

generated.mk : Makefile $(srcdir)/assetlist-mk assetlist
	$(srcdir)/assetlist-mk <assetlist >generated.mk

assetlist : Makefile $(srcdir)/autolist
	$(srcdir)/autolist $(srcdir)/assets >assetlist

include $(builddir)/generated.mk

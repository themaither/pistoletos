noinst_LIBRARIES = libassets.a

nodist_libassets_a_SOURCES = assets.c assets.h
BUILT_SOURCES = assets.c assets.h

assets.c : Makefile
	echo "" > assets.c
	xxd -n assets_bg -i ${srcdir}/bg.png >>assets.c

assets.h : Makefile
	echo "" > assets.h
	echo "extern unsigned char assets_bg[];" >> assets.h
	echo "extern unsigned int assets_bg_len;" >> assets.h

noinst_LIBRARIES = libassets.a

nodist_libassets_a_SOURCES = assets.c assets.h
BUILT_SOURCES = assets.c assets.h

assets.c : Makefile
	echo "" > assets.c
	xxd -n assets_bg -i ${srcdir}/bg.png >>assets.c
	xxd -n assets_que1 -i ${srcdir}/que1.wav >>assets.c
	xxd -n assets_que2 -i ${srcdir}/que2.wav >>assets.c
	xxd -n assets_mus1 -i ${srcdir}/mus1.wav >>assets.c

assets.h : Makefile
	echo "" > assets.h
	echo "extern unsigned char assets_bg[];" >> assets.h
	echo "extern unsigned int assets_bg_len;" >> assets.h
	echo "extern unsigned char assets_que1[];" >> assets.h
	echo "extern unsigned int assets_que1_len;" >> assets.h
	echo "extern unsigned char assets_que2[];" >> assets.h
	echo "extern unsigned int assets_que2_len;" >> assets.h
	echo "extern unsigned char assets_mus1[];" >> assets.h
	echo "extern unsigned int assets_mus1_len;" >> assets.h

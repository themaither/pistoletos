noinst_LIBRARIES = libassets.a

nodist_libassets_a_SOURCES = assets.c assets.h
BUILT_SOURCES = assets.c assets.h

assets.c : Makefile
	echo "" > assets.c
	xxd -n assets_bg -i ${srcdir}/bg.png >>assets.c
	xxd -n assets_win_que -i ${srcdir}/win_que.wav >>assets.c
	xxd -n assets_death_que -i ${srcdir}/death_que.wav >>assets.c
	xxd -n assets_title -i ${srcdir}/title.wav >>assets.c
	xxd -n assets_assignment -i ${srcdir}/assignment.wav >>assets.c
	xxd -n assets_roll -i ${srcdir}/roll.wav >>assets.c

assets.h : Makefile
	echo "" > assets.h
	echo "extern unsigned char assets_bg[];" >> assets.h
	echo "extern unsigned int assets_bg_len;" >> assets.h
	echo "extern unsigned char assets_win_que[];" >> assets.h
	echo "extern unsigned int assets_win_que_len;" >> assets.h
	echo "extern unsigned char assets_death_que[];" >> assets.h
	echo "extern unsigned int assets_death_que_len;" >> assets.h
	echo "extern unsigned char assets_title[];" >> assets.h
	echo "extern unsigned int assets_title_len;" >> assets.h
	echo "extern unsigned char assets_assignment[];" >> assets.h
	echo "extern unsigned int assets_assignment_len;" >> assets.h
	echo "extern unsigned char assets_roll[];" >> assets.h
	echo "extern unsigned int assets_roll_len;" >> assets.h

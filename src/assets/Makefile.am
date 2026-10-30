noinst_LIBRARIES = libassets.a

nodist_libassets_a_SOURCES = assets.c assets.h
BUILT_SOURCES = assets.c assets.h

assets.c : Makefile
	echo "" > assets.c
	xxd -n assets_bg -i ${srcdir}/bg.png >>assets.c
	xxd -n assets_win_cue -i ${srcdir}/win_cue.wav >>assets.c
	xxd -n assets_death_cue -i ${srcdir}/death_cue.wav >>assets.c
	xxd -n assets_title -i ${srcdir}/title.wav >>assets.c
	xxd -n assets_assignment -i ${srcdir}/assignment.wav >>assets.c
	xxd -n assets_roll -i ${srcdir}/roll.wav >>assets.c

assets.h : Makefile
	echo "" > assets.h
	echo "extern unsigned char assets_bg[];" >> assets.h
	echo "extern unsigned int assets_bg_len;" >> assets.h
	echo "extern unsigned char assets_win_cue[];" >> assets.h
	echo "extern unsigned int assets_win_cue_len;" >> assets.h
	echo "extern unsigned char assets_death_cue[];" >> assets.h
	echo "extern unsigned int assets_death_cue_len;" >> assets.h
	echo "extern unsigned char assets_title[];" >> assets.h
	echo "extern unsigned int assets_title_len;" >> assets.h
	echo "extern unsigned char assets_assignment[];" >> assets.h
	echo "extern unsigned int assets_assignment_len;" >> assets.h
	echo "extern unsigned char assets_roll[];" >> assets.h
	echo "extern unsigned int assets_roll_len;" >> assets.h

SUBDIRS = lib tm tmui ui8 src example
EXTRA_DIST = m4/gnulib-cache.m4 bin2c

www : Makefile src/Makefile
	cd src; make www
	cp -r src/www www
clean-local :
	rm -rf www

SUBDIRS = lib tm tmui src
ACLOCAL_AMFLAGS = -I m4
EXTRA_DIST = m4/gnulib-cache.m4 tm pistoletos_original.tar.gz

www :
	install -D src/pistoletos www/pistoletos.js
	install -D src/pistoletos.wasm www/pistoletos.wasm
	sed 's/{{{ SCRIPT }}}/<script src="pistoletos.js"><\/script>/' <${srcdir}/raylib/src/minshell.html >www/index.html

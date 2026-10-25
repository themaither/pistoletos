SUBDIRS = lib tm tmui src
ACLOCAL_AMFLAGS = -I m4
EXTRA_DIST = m4/gnulib-cache.m4 tm pistoletos_original.tar.gz

www :
	install -D src/program www/program.js
	install -D src/program.wasm www/program.wasm
	sed 's/{{{ SCRIPT }}}/<script src="program.js"><\/script>/' <${srcdir}/raylib/src/minshell.html >www/index.html

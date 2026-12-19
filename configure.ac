#                                               -*- Autoconf -*-
# Process this file with autoconf to produce a configure script.

AC_PREREQ([2.73])
AC_INIT([Pistoletos],
        m4_esyscmd_s([git describe --always --tags]),
        m4_esyscmd_s([git config get user.email]))
AC_CONFIG_MACRO_DIRS([m4])
AM_INIT_AUTOMAKE([foreign subdir-objects])

gl_EARLY
AC_PROG_RANLIB
AC_PROG_CC
AC_PROG_CXX
PKG_PROG_PKG_CONFIG

gl_INIT

PKG_CHECK_MODULES([RAYLIB], [raylib])

AC_ARG_VAR([PROFILE], [set to 'foreign' to disable useless features])
AM_CONDITIONAL([FOREIGN], [test x$PROFILE = xforeign])
AC_ARG_VAR([USE_EMSCRIPTEN], [set to 'yes' if you compile with emscripten])

AS_IF([test "x$USE_EMSCRIPTEN" = "xyes"],
  [
    [EMSCRIPTEN_LDFLAGS="-sUSE_GLFW=3 -sASSERTIONS=1 -sWASM=1 -sASYNCIFY -sGL_ENABLE_GET_PROC_ADDRESS=1 -sALLOW_MEMORY_GROWTH"]
  ],
  [
    [EMSCRIPTEN_LDFLAGS=""]
  ])

AC_SUBST([EMSCRIPTEN_LDFLAGS])

AC_CONFIG_FILES([
  Makefile
  lib/Makefile
  tm/Makefile
  tmui/Makefile
  ui8/Makefile
  src/Makefile
  src/levels/Makefile
  src/assets/Makefile
])

AC_CONFIG_HEADERS([config.h])
AC_OUTPUT

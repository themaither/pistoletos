#                                               -*- Autoconf -*-
# Process this file with autoconf to produce a configure script.

AC_PREREQ([2.72])
AC_INIT([pistoletos], [2.0], [themaither@gmail.com])
AM_INIT_AUTOMAKE([foreign subdir-objects])

gl_EARLY
AC_PROG_RANLIB
AC_PROG_CC
AC_PROG_CXX

gl_INIT

AC_ARG_VAR([PROFILE], [defines what libraries and tools should be used])

AS_IF([test "x$PROFILE" = "x"],
  [
    [PROFILE=posix]
  ])

AS_IF([test "x$PROFILE" = "xposix"],
  [
    AC_DEFINE([PROFILE_POSIX], [], [Defined if programs is compiled to run in POSIX compliant systems.])

    PKG_CHECK_MODULES([READLINE], [readline])
    AC_DEFINE([TMLIB_USE_READLINE], [1], [Whether or not tmlib should use GNU readline.])

    AC_DEFINE([TMLIB_OPTBUS], [1], [Disable or enable tmlib optbus library.])

    PKG_CHECK_MODULES([RAYLIB], [raylib])
    RAYLIB_DEPENDENCIES=""
    AC_SUBST([RAYLIB_DEPENDENCIES])
  ])

AS_IF([test "x$PROFILE" = "xwindows"],
  [
    AC_DEFINE([PROFILE_WINDOWS], [], [Defined if programs is compiled to run as native Windows program.])

    [READLINE_CFLAGS=""]
    [READLINE_LIBS=""]
    AC_SUBST([READLINE_CFLAGS])
    AC_SUBST([READLINE_LIBS])
    AC_DEFINE([TMLIB_USE_READLINE], [0], [Whether or not tmlib should use GNU readline.])

    AC_DEFINE([TMLIB_OPTBUS], [0], [Disable or enable tmlib optbus library.])

    PKG_CHECK_MODULES([RAYLIB], [raylib])
    RAYLIB_DEPENDENCIES=""
    AC_SUBST([RAYLIB_DEPENDENCIES])
  ])

AS_IF([test "x$PROFILE" = "xweb"],
  [
    AC_DEFINE([PROFILE_WEB], [], [Defined if programs is compiled to run in a browser.])

    [EMSCRIPTEN_LDFLAGS="-sUSE_GLFW=3 -sASSERTIONS=1 -sWASM=1 -sASYNCIFY -sGL_ENABLE_GET_PROC_ADDRESS=1 -sALLOW_MEMORY_GROWTH"]
    AC_SUBST([EMSCRIPTEN_LDFLAGS])

    [READLINE_CFLAGS=""]
    [READLINE_LIBS=""]
    AC_SUBST([READLINE_CFLAGS])
    AC_SUBST([READLINE_LIBS])
    AC_DEFINE([TMLIB_USE_READLINE], [0], [Whether or not tmlib should use GNU readline.])

    AC_DEFINE([TMLIB_OPTBUS], [0], [Disable or enable tmlib optbus library.])

    [RAYLIB_CFLAGS="-I../../raylib/src"]
    [RAYLIB_LIBS="-L../raylib/raylib -lraylib"]
    AC_SUBST([RAYLIB_CFLAGS])
    AC_SUBST([RAYLIB_LIBS])
    RAYLIB_DEPENDENCIES="../raylib/raylib/libraylib.a"
    AC_SUBST([RAYLIB_DEPENDENCIES])
  ])

AC_CONFIG_FILES([Makefile])
AC_CONFIG_FILES([src/Makefile])
AC_CONFIG_FILES([src/assets/Makefile])
AC_CONFIG_FILES([lib/Makefile])
AC_CONFIG_FILES([tm/Makefile])
AC_CONFIG_FILES([tmui/Makefile])
AC_CONFIG_HEADERS([config.h])
AC_OUTPUT

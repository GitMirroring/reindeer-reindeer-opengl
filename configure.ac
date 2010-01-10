AC_PREREQ(2.61)
AC_INIT([Reindeer OpenGL], [0.0.2], , [reindeer-opengl])
AC_CONFIG_AUX_DIR([build-aux])
AC_CONFIG_MACRO_DIR([m4])
AC_CONFIG_SRCDIR([config.h.in])
AC_CONFIG_HEADER([config.h])
AM_INIT_AUTOMAKE([subdir-objects])
LT_INIT

# Checks for programs.
AC_PROG_CC
GNULIB_EARLY

# Checks for libraries.
PKG_CHECK_MODULES(REN, reindeer-0.0)
PKG_CHECK_MODULES(GDKREN, gdkreindeer-0.0)

# Checks for header files.

# Checks for typedefs, structures, and compiler characteristics.
AC_C_CONST
AC_C_INLINE

# Checks for library functions.
GNULIB_INIT

# Output
AC_CONFIG_FILES([
    Makefile
    libgnu/Makefile
])
AC_OUTPUT

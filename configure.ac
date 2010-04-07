AC_PREREQ([2.64])
LT_PREREQ([2.2.6])

AC_INIT([Reindeer OpenGL], [0.0.2], [http://savannah.nongnu.org/bugs/?group=reindeer], [reindeer-opengl], [http://savannah.nongnu.org/projects/reindeer/])
AC_CONFIG_AUX_DIR([build-aux])
AC_CONFIG_MACRO_DIR([m4])
AC_CONFIG_SRCDIR([config.h.in])
AC_CONFIG_HEADER([config.h])
AM_INIT_AUTOMAKE([1.11.1 subdir-objects])
AM_SILENT_RULES([yes])
LT_INIT

# Checks for programs.
AC_PROG_CC
GNULIB_EARLY

# Checks for libraries.
PKG_CHECK_MODULES([GL], [gl])
PKG_CHECK_MODULES([REN], [reindeer-0.0])
AC_ARG_ENABLE([gdkren_x11_module],
    [AS_HELP_STRING([--enable-gdkren-x11-module], [build GDK-Reindeer X11 module @<:@default=auto@:>@])],
    [],
    [enable_gdkren_x11_module=auto])
AS_IF([test "x$enable_gdkren_x11_module" != xno],
    [PKG_CHECK_MODULES([GDKRENX], [gdkreindeer-x11-0.0],
        [build_gdkren_x11_opengl="yes"],
        [AS_IF([test "x$enable_gdkren_x11_module" != xauto],
            [AC_MSG_FAILURE([$GDKRENX_PKG_ERRORS])])])])
AM_CONDITIONAL([BUILD_GDKREN_X11_OPENGL], [test x$build_gdkren_x11_opengl == xyes])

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

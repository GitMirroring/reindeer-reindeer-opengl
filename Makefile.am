SUBDIRS = libgnu
ACLOCAL_AMFLAGS = -I m4

AM_CPPFLAGS = \
    -I$(top_builddir) -I$(top_srcdir) \
    $(REN_CFLAGS) $(GDKRENX_CFLAGS) $(GL_CFLAGS)
AM_LDFLAGS =

include_HEADERS =
noinst_LTLIBRARIES =

EXTRA_LTLIBRARIES =

renlibdir = $(libdir)/reindeer-0.0
renlib_LTLIBRARIES =

gdkrenlibdir = $(libdir)/gdkreindeer-0.0
gdkrenlib_LTLIBRARIES =

EXTRA_DIST = m4/gnulib-cache.m4

dist-hook: gen-ChangeLog

.PHONY: gen-ChangeLog
gen-ChangeLog:
	if test -d $(top_srcdir)/.git; then \
		(cd $(top_srcdir) && ./build-aux/gitlog-to-changelog) > $(distdir)/cl-t; \
		rm -f $(distdir)/ChangeLog; \
		mv $(distdir)/cl-t $(distdir)/ChangeLog; \
	fi

#
# libreindeer-opengl
#

renlib_LTLIBRARIES += opengl/libreindeer-opengl.0.0.2.la

opengl_libreindeer_opengl_0_0_2_la_SOURCES = \
    opengl/opengl.c opengl/opengl.h opengl/conversion.h \
    opengl/color.c opengl/color.h \
    opengl/matrix.c opengl/matrix.h \
    opengl/buffer.c opengl/transform.c \
    opengl/coordarray.c opengl/colorarray.c opengl/normalarray.c \
    opengl/indexarray.c opengl/primitive.c \
    opengl/object.c \
    opengl/material.c opengl/light.c

opengl_libreindeer_opengl_0_0_2_la_LIBADD = \
    $(LTLIBOBJS) $(REN_LIBS) $(GL_LIBS)

opengl_libreindeer_opengl_0_0_2_la_LDFLAGS = \
    -module -avoid-version

#
# libgdkreindeer-x11-opengl
#

if BUILD_GDKREN_X11_OPENGL
gdkrenlib_LTLIBRARIES += gdk/libgdkreindeer-x11-opengl.0.0.2.la
endif

gdk_libgdkreindeer_x11_opengl_0_0_2_la_SOURCES = \
    gdk/x11/gdkren-opengl-x11.c gdk/x11/gdkren-opengl-x11.h \
    gdk/x11/gdkrenconfig-opengl-x11.c gdk/x11/gdkrenconfig-opengl-x11.h \
    gdk/x11/gdkrencontext-opengl-x11.c gdk/x11/gdkrencontext-opengl-x11.h \
    gdk/x11/gdkrenwindow-opengl-x11.c gdk/x11/gdkrenwindow-opengl-x11.h

gdk_libgdkreindeer_x11_opengl_0_0_2_la_LIBADD = \
    $(LTLIBOBJS) $(GDKRENX_LIBS) $(GL_LIBS)

gdk_libgdkreindeer_x11_opengl_0_0_2_la_LDFLAGS = \
    -module -avoid-version

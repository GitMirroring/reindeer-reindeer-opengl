renlibdir = $(libdir)/reindeer
#renlib_LTLIBRARIES = libreindeer-opengl.la libreindeer-mesagl.la
renlib_LTLIBRARIES = libreindeer-opengl.la

libreindeer_opengl_la_SOURCES = \
    opengl.c opengl.h conversion.h \
    color.c color.h \
    matrix.c matrix.h \
    buffer.c transform.c \
    coordarray.c colorarray.c normalarray.c \
    indexarray.c primitive.c \
    object.c \
    light.c

libreindeer_opengl_la_CPPFLAGS = -I$(top_builddir) -I$(top_srcdir)

libreindeer_opengl_la_CFLAGS = $(REN_CFLAGS)

libreindeer_opengl_la_LIBADD = $(LTLIBOBJS) $(REN_LIBS)

libreindeer_opengl_la_LDFLAGS = -module -version-info 0:0:0

#libreindeer_mesagl_la_SOURCES = $(libreindeer_opengl_la_SOURCES)
#libreindeer_mesagl_la_CPPFLAGS = \
#    $(libreindeer_opengl_la_CPPFLAGS) \
#    -D REN_IMPL_NAME=mesagl -D USE_MGL_NAMESPACE
#libreindeer_mesagl_la_CFLAGS = $(libreindeer_opengl_la_CFLAGS)
#libreindeer_mesagl_la_LIBADD = $(libreindeer_opengl_la_LIBADD)
#libreindeer_mesagl_la_LDFLAGS = $(libreindeer_opengl_la_LDFLAGS)

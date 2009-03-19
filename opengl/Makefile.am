AM_CPPFLAGS     =   -I$(top_builddir) -I$(top_srcdir)

#lib_LTLIBRARIES                 = libreindeer-opengl.la libreindeer-mesagl.la
lib_LTLIBRARIES                 = libreindeer-opengl.la

libreindeer_opengl_la_SOURCES   =   opengl.c opengl.h conversion.h \
                                    buffer.c matrix.c draw.c \
                                    coordarray.c colorarray.c normalarray.c \
                                    indexarray.c primitive.c \
                                    light.c
libreindeer_opengl_la_LIBADD    =   @LTLIBOBJS@
libreindeer_opengl_la_LDFLAGS   =   -module -version-info 0:0:0

#libreindeer_mesagl_la_SOURCES   =   $(libreindeer_opengl_la_SOURCES)
#libreindeer_mesagl_la_CPPFLAGS  =   -D USE_MGL_NAMESPACE
#libreindeer_mesagl_la_LIBADD    =   @LTLIBOBJS@
#libreindeer_mesagl_la_LDFLAGS   =   -module -version-info 0:0:0

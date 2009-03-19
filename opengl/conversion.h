/*
    This file is part of Reindeer-OpenGL.

    Copyright (C) 2008, 2009 - Patrik Olsson

    This program is free software: you can redistribute it and/or modify
    it under the terms of the GNU General Public License as published by
    the Free Software Foundation, either version 3 of the License, or
    (at your option) any later version.

    This program is distributed in the hope that it will be useful,
    but WITHOUT ANY WARRANTY; without even the implied warranty of
    MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
    GNU General Public License for more details.

    You should have received a copy of the GNU General Public License
    along with this program.  If not, see <http://www.gnu.org/licenses/>.
*/

#ifndef REN__OPENGL__CONVERSION_H_
#define REN__OPENGL__CONVERSION_H_

#define convert_to_gl_clampf(T, a) convert_ren_##T##_to_gl_clampf(a)
#define convert_ren_ub_to_gl_clampf(a)\
    ( (GLclampf) ( ((GLfloat)(a)) / ((GLfloat)0xFF) ) )
#define convert_ren_us_to_gl_clampf(a)\
    ( (GLclampf) ( ((GLfloat)(a)) / ((GLfloat)0xFFFF) ) )
#define convert_ren_ui_to_gl_clampf(a)\
    ( (GLclampf) ( ((GLfloat)(a)) / ((GLfloat)0xFFFFFFFF) ) )
#define convert_ren_sf_to_gl_clampf(a)\
    ( (GLclampf) (a) )
#define convert_ren_df_to_gl_clampf(a)\
    ( (GLclampf) (a) )
#define convert_ren_sx_to_gl_clampf(a)\
    ( (GLclampf) (a) )

#define convert_to_gl_clampd(T, a) convert_ren_##T##_to_gl_clampd(a)
#define convert_ren_ub_to_gl_clampd(a)\
    ( (GLclampd) ( ((GLdouble)(a)) / ((GLdouble)0xFF) ) )
#define convert_ren_us_to_gl_clampd(a)\
    ( (GLclampd) ( ((GLdouble)(a)) / ((GLdouble)0xFFFF) ) )
#define convert_ren_ui_to_gl_clampd(a)\
    ( (GLclampd) ( ((GLdouble)(a)) / ((GLdouble)0xFFFFFFFF) ) )
#define convert_ren_sf_to_gl_clampd(a)\
    ( (GLclampd) (a) )
#define convert_ren_df_to_gl_clampd(a)\
    ( (GLclampd) (a) )
#define convert_ren_sx_to_gl_clampd(a)\
    ( (GLclampd) (a) )

#define convert_to_gl_color3(gl_color, T, components, color, conv)\
    do {\
    (gl_color)[0] = conv (T, (color)[0]);\
    (gl_color)[1] = conv (T, (color)[1]);\
    (gl_color)[2] = conv (T, (color)[2]);\
    } while (0)
#define convert_to_gl_color3f(gl_color, T, components, color)\
    convert_to_gl_color3(gl_color, T, components, color, convert_to_gl_clampf)

#define convert_to_gl_color4(gl_color, T, components, color, conv)\
    do {\
    convert_to_gl_color3 (gl_color, T, components, color, conv);\
    switch (components)\
    {\
        case 3:\
            (gl_color)[3] = 1.0;\
        break;\
        case 4:\
            (gl_color)[3] = conv (T, (color)[3]);\
        break;\
        case 6:\
            (gl_color)[3] = (\
                conv (T, (color)[3]) +\
                conv (T, (color)[4]) +\
                conv (T, (color)[5]) )\
                / 3.0;\
        break;\
    } } while (0)
#define convert_to_gl_color4f(gl_color, T, components, color)\
    convert_to_gl_color4(gl_color, T, components, color, convert_to_gl_clampf)

#define convert_ren_value_to_gl_color4(gl_color, ren_value, conv)\
    do {\
    switch (ren_value->type)\
    {\
        case REN_TYPE_UBYTE:\
            convert_to_gl_color4(gl_color, ub,\
                ren_value->num, ((const ren_ubyte *)ren_value->value), conv);\
        break;\
        case REN_TYPE_USHORT:\
            convert_to_gl_color4(gl_color, us,\
                ren_value->num, ((const ren_ushort *)ren_value->value), conv);\
        break;\
        case REN_TYPE_UINT:\
            convert_to_gl_color4(gl_color, ui,\
                ren_value->num, ((const ren_uint *)ren_value->value), conv);\
        break;\
        case REN_TYPE_SFLOAT:\
            convert_to_gl_color4(gl_color, sf,\
                ren_value->num, ((const ren_sfloat *)ren_value->value), conv);\
        break;\
        case REN_TYPE_DFLOAT:\
            convert_to_gl_color4(gl_color, df,\
                ren_value->num, ((const ren_dfloat *)ren_value->value), conv);\
        break;\
    } } while (0)
#define convert_ren_value_to_gl_color4f(gl_color, ren_value)\
    convert_ren_value_to_gl_color4(gl_color, ren_value, convert_to_gl_clampf)

static inline GLenum
convert_ren_type_to_gl_type (RenType ren_type)
{
    /* FIXME: For now these are hardcoded because they at least work on most
    GNU/Linux based systems using Mesa. Later, autoconf magic will need to
    define the correct gl types that each ren type suitably maps to.  */
    /* NOTE: -1 means no suitable type so conversion on the actual values are
    needed instead.  */
    static const GLenum gl_types[] =
    {
        -1,                 /*REN_TYPE_NONE*/
        GL_UNSIGNED_BYTE,   /*REN_TYPE_BOOL*/
        GL_BYTE,            /*REN_TYPE_SBYTE*/
        GL_UNSIGNED_BYTE,   /*REN_TYPE_UBYTE*/
        GL_SHORT,           /*REN_TYPE_SSHORT*/
        GL_UNSIGNED_SHORT,  /*REN_TYPE_USHORT*/
        GL_INT,             /*REN_TYPE_SINT*/
        GL_UNSIGNED_INT,    /*REN_TYPE_UINT*/
        -1,                 /*REN_TYPE_SLONG*/
        -1,                 /*REN_TYPE_ULONG*/
        -1,                 /*REN_TYPE_HFLOAT*/
        GL_FLOAT,           /*REN_TYPE_SFLOAT*/
        GL_DOUBLE,          /*REN_TYPE_DFLOAT*/
        -1,                 /*REN_TYPE_HFIXED*/
        -1,                 /*REN_TYPE_SFIXED*/
        -1,                 /*REN_TYPE_DFIXED*/
    };
    if (ren_type < (sizeof (gl_types)/sizeof (gl_types[0])))
        return gl_types[ren_type];
    else
        return -2;
}

#if 0
static inline GLenum
convert_ren_vxarray_type_to_gl_vxarray_type (RenVertexArrayType vxtype)
{
    switch (vxtype)
    {
        case REN_VERTEX_ARRAY_TYPE_COORD:
            return GL_VERTEX_ARRAY;
        case REN_VERTEX_ARRAY_TYPE_COLOR:
            return GL_COLOR_ARRAY;
        case REN_VERTEX_ARRAY_TYPE_INDEX:
            return GL_INDEX_ARRAY;
        case REN_VERTEX_ARRAY_TYPE_NORMAL:
            return GL_NORMAL_ARRAY;
        default:
            return -1;
    }
}
#endif

static inline GLenum
convert_ren_prim_to_gl_prim (RenPrimitive ren_prim)
{
    static const GLenum gl_prims[] =
    {
        GL_POINTS,          /*REN_PRIMITIVE_POINTS*/
        GL_LINES,           /*REN_PRIMITIVE_LINES*/
        GL_LINE_STRIP,      /*REN_PRIMITIVE_LINE_STRIP*/
        GL_LINE_LOOP,       /*REN_PRIMITIVE_LINE_LOOP*/
        GL_TRIANGLES,       /*REN_PRIMITIVE_TRIANGLES*/
        GL_TRIANGLE_FAN,    /*REN_PRIMITIVE_TRIANGLE_FAN*/
        GL_TRIANGLE_STRIP,  /*REN_PRIMITIVE_TRIANGLE_STRIP*/
        GL_QUADS,           /*REN_PRIMITIVE_QUADS*/
        GL_QUAD_STRIP,      /*REN_PRIMITIVE_QUAD_STRIP*/
        -1,                 /*REN_PRIMITIVE_CIRCLES*/
        -1,                 /*REN_PRIMITIVE_ELLIPSES*/
        GL_POLYGON,         /*REN_PRIMITIVE_POLYGON*/
        -1,                 /*REN_PRIMITIVE_SPHERES*/
        -1,                 /*REN_PRIMITIVE_CYLINDERS*/
    };
    if (ren_prim < (sizeof (gl_prims)/sizeof (gl_prims[0])))
        return gl_prims[ren_prim];
    else
        return -2;
}

static inline GLenum
convert_ren_test_to_gl_test (RenTest ren_test)
{
    static const GLenum gl_tests[] =
    {
        -1,                 /*REN_TEST_NONE*/
        GL_ALWAYS,          /*REN_TEST_ALWAYS*/
        GL_NEVER,           /*REN_TEST_NEVER*/
        GL_EQUAL,           /*REN_TEST_EQUAL*/
        GL_NOTEQUAL,        /*REN_TEST_NOT_EQUAL*/
        GL_LESS,            /*REN_TEST_LESS*/
        GL_LEQUAL,          /*REN_TEST_LESS_EQUAL*/
        GL_GREATER,         /*REN_TEST_GREATER*/
        GL_GEQUAL,          /*REN_TEST_GREATER_EQUAL*/
    };
    if (ren_test < (sizeof (gl_tests)/sizeof (gl_tests[0])))
        return gl_tests[ren_test];
    else
        return -2;
}

static inline ren_size
opengl_type_sizeof (GLenum type)
{
    switch (type)
    {
        case GL_BYTE: return sizeof (GLbyte);
        case GL_UNSIGNED_BYTE: return sizeof (GLubyte);
        case GL_SHORT: return sizeof (GLshort);
        case GL_UNSIGNED_SHORT: return sizeof (GLushort);
        case GL_INT: return sizeof (GLint);
        case GL_UNSIGNED_INT: return sizeof (GLuint);
        case GL_FLOAT: return sizeof (GLfloat);
        case GL_DOUBLE: return sizeof (GLdouble);
    }
    return 0;
}

#endif /* REN__OPENGL__CONVERSION_H_ */

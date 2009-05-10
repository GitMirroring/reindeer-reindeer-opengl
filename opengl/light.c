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

#include "opengl.h"
#include "conversion.h"

void
_REN_IMPL_MANGLE(lighting_enable) (RenReindeer *r)
{
    glEnable (GL_LIGHTING);
}

void
_REN_IMPL_MANGLE(lighting_disable) (RenReindeer *r)
{
    glDisable (GL_LIGHTING);
}

#define _REN_IMPL_CODE_T(F, T)\
    GLfloat gl_color[4];\
    convert_to_gl_color4f (gl_color,T,components,color);\
    glLightModelfv (GL_LIGHT_MODEL_AMBIENT, gl_color);
_REN_FUNC_CLAMP (lighting_ambient)
#undef _REN_IMPL_CODE_T

static inline const GLfloat*
get_color (const _RenValue *color, GLfloat *gl_vector)
{
    #if 0 /*FIXME: This will only work when ren_sfloat == GLfloat */
    if (color->type == REN_TYPE_SFLOAT && color->num == 4)
    {
        return ((const GLfloat *)color->value);
    }
    #endif
    convert_ren_value_to_gl_color4f (gl_vector,color);
    return gl_vector;
}

static inline const GLfloat *
apply_attenuation (GLenum light_id, const _RenValue *attenuation)
{
    #define conv convert_to_gl_clampf
    switch (attenuation->type)
    {
        case REN_TYPE_SFLOAT:
            glLightf (light_id, GL_CONSTANT_ATTENUATION,
                conv (sf, ((ren_sfloat *)attenuation->value)[0]));
            glLightf (light_id, GL_LINEAR_ATTENUATION,
                conv (sf, ((ren_sfloat *)attenuation->value)[1]));
            glLightf (light_id, GL_QUADRATIC_ATTENUATION,
                conv (sf, ((ren_sfloat *)attenuation->value)[2]));
        break;
        case REN_TYPE_DFLOAT:
            glLightf (light_id, GL_CONSTANT_ATTENUATION,
                conv (df, ((ren_dfloat *)attenuation->value)[0]));
            glLightf (light_id, GL_LINEAR_ATTENUATION,
                conv (df, ((ren_dfloat *)attenuation->value)[1]));
            glLightf (light_id, GL_QUADRATIC_ATTENUATION,
                conv (df, ((ren_dfloat *)attenuation->value)[2]));
        break;
    }
    #undef conv
}

void
_REN_IMPL_MANGLE(light_bind) (RenReindeer *r, RenLight *light, ren_uint32 index)
{
    GLenum light_id = GL_LIGHT0 + index;
    GLfloat gl_vector[4];
    const GLfloat *pointer;

    RenLightType type;
    const _RenValue *ambient;
    const _RenValue *diffuse;
    const _RenValue *specular;
    _ren_light_data (light, &type, &ambient, &diffuse, &specular);

    if (ambient->type != REN_TYPE_NONE)
        glLightfv (light_id, GL_AMBIENT, get_color(ambient, gl_vector));
    if (diffuse->type != REN_TYPE_NONE)
        glLightfv (light_id, GL_DIFFUSE, get_color(diffuse, gl_vector));
    if (specular->type != REN_TYPE_NONE)
        glLightfv (light_id, GL_SPECULAR, get_color(specular, gl_vector));

    switch (type)
    {
        case REN_LIGHT_TYPE_POINT_LIGHT:
        {
            const _RenValue *attenuation;
            _ren_light_data_point_light (light, &attenuation);
            if (attenuation->type != REN_TYPE_NONE)
                apply_attenuation (light_id, attenuation);
            glLightf (light_id, GL_SPOT_CUTOFF, 180.0);
            glLightfv (light_id, GL_POSITION, (GLfloat[4]){0.0, 0.0, 0.0, 1.0});
        }
        break;
    }
}

void
_REN_IMPL_MANGLE(light_enable) (RenReindeer *r, ren_uint32 index)
{
    glEnable (GL_LIGHT0 + index);
}

void
_REN_IMPL_MANGLE(light_disable) (RenReindeer *r, ren_uint32 index)
{
    glDisable (GL_LIGHT0 + index);
}

/*
    This file is part of Reindeer-OpenGL.

    Copyright (C) 2008, 2009, 2010 - Patrik Olsson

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
#include "color.h"

void
REN_IMPL_MANGLE(lighting_enable) (RenReindeer *r)
{
    glEnable (GL_LIGHTING);
}

void
REN_IMPL_MANGLE(lighting_disable) (RenReindeer *r)
{
    glDisable (GL_LIGHTING);
}

void
REN_IMPL_MANGLE(lighting_ambient) (RenReindeer *r, RenColor *color)
{
    glLightModelfv (GL_LIGHT_MODEL_AMBIENT, get_color (color, r));
}

#if 0
static inline const GLfloat *
apply_attenuation (GLenum light_id, const RenVector *attenuation)
{
    GLfloat *k = ren_vector_backend_data (attenuation, r)->float_data;
    glLightf (light_id, GL_CONSTANT_ATTENUATION, k[0]);
    glLightf (light_id, GL_LINEAR_ATTENUATION, k[1]);
    glLightf (light_id, GL_QUADRATIC_ATTENUATION, k[2]);
}
#endif

void
REN_IMPL_MANGLE(light_bind) (RenReindeer *r, RenLight *light, ren_uint32 index)
{
    GLenum light_id = GL_LIGHT0 + index;
    GLfloat gl_vector[4];
    const GLfloat *pointer;

    RenLightType type;
    RenColor *ambient;
    RenColor *diffuse;
    RenColor *specular;
    ren_light_data (light, &type, &ambient, &diffuse, &specular);

    glLightfv (light_id, GL_AMBIENT, get_color (ambient, r));
    glLightfv (light_id, GL_DIFFUSE, get_color (diffuse, r));
    glLightfv (light_id, GL_SPECULAR, get_color (specular, r));

    switch (type)
    {
        case REN_LIGHT_TYPE_POINT_LIGHT:
        {
            #if 0
            const RenVector *attenuation;
            _ren_light_data_point_light (light, &attenuation);
            apply_attenuation (light_id, attenuation);
            #endif
            glLightf (light_id, GL_SPOT_CUTOFF, 180.0);
            glLightfv (light_id, GL_POSITION,
                (GLfloat[4]) {0.0, 0.0, 0.0, 1.0});
        }
        break;
        case REN_LIGHT_TYPE_DIRECTIONAL:
        {
            glLightfv (light_id, GL_POSITION,
                (GLfloat[4]) {0.0, 0.0, 1.0, 0.0});
        }
        break;
    }
}

void
REN_IMPL_MANGLE(light_enable) (RenReindeer *r, ren_uint32 index)
{
    glEnable (GL_LIGHT0 + index);
}

void
REN_IMPL_MANGLE(light_disable) (RenReindeer *r, ren_uint32 index)
{
    glDisable (GL_LIGHT0 + index);
}

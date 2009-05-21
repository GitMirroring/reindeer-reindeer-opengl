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

struct _RenMatrixBackendData
{
    union
    {
        void (* set) (const void *m);
        void (* float_set) (const GLfloat *m);
        void (* double_set) (const GLdouble *m);
    };
    union
    {
        void (* mul) (const void *m);
        void (* float_mul) (const GLfloat *m);
        void (* double_mul) (const GLdouble *m);
    };
    union
    {
        const void *m;
        const GLfloat *float_m;
        const GLdouble *double_m;
    };
};

void
_REN_IMPL_MANGLE(matrix_mode) (RenReindeer *r, RenMatrixMode mode)
{
    switch (mode)
    {
        case REN_MATRIX_MODE_MODELVIEW:
            return glMatrixMode (GL_MODELVIEW);
        case REN_MATRIX_MODE_PROJECTION:
            return glMatrixMode (GL_PROJECTION);
        case REN_MATRIX_MODE_COLOR:
            return glMatrixMode (GL_COLOR);
        case REN_MATRIX_MODE_TEXTURE:
            return glMatrixMode (GL_TEXTURE);
    }
}

void
_REN_IMPL_MANGLE(matrix_set) (RenReindeer *r, RenMatrix *matrix)
{
    _RenMatrixBackendData *backend_data = _ren_matrix_backend_data (matrix, r);
    backend_data->set (backend_data->m);
}

void
_REN_IMPL_MANGLE(matrix_mul) (RenReindeer *r, RenMatrix *matrix)
{
    _RenMatrixBackendData *backend_data = _ren_matrix_backend_data (matrix, r);
    backend_data->mul (backend_data->m);
}

void
_REN_IMPL_MANGLE(matrix_identity) (RenReindeer *r)
{
    glLoadIdentity ();
}

void
_REN_IMPL_MANGLE(matrix_push) (RenReindeer *r)
{
    glPushMatrix ();
}

void
_REN_IMPL_MANGLE(matrix_pop) (RenReindeer *r)
{
    glPopMatrix ();
}

void
_REN_IMPL_MANGLE(viewport) (RenReindeer *r,
    ren_uint32 x,     ren_uint32 y,
    ren_uint32 width, ren_uint32 height)
{
    glViewport (x, y, width, height);
}

ren_size
_REN_IMPL_MANGLE(matrix_backend_data_size) = sizeof (_RenMatrixBackendData);

void
_REN_IMPL_MANGLE(matrix_backend_data_init) (RenMatrix *matrix,
    _RenMatrixBackendData *backend_data)
{
    const void* data;
    RenType type;
    ren_bool transposed;
    _ren_matrix_data (matrix, &data, NULL, NULL, &type, &transposed);
    backend_data->m = data;
    switch (type)
    {
        case REN_TYPE_SFLOAT:
            if (transposed)
            {
                backend_data->float_set = glLoadTransposeMatrixf;
                backend_data->float_mul = glMultTransposeMatrixf;
            }
            else
            {
                backend_data->float_set = glLoadMatrixf;
                backend_data->float_mul = glMultMatrixf;
            }
        return;
        case REN_TYPE_DFLOAT:
            if (transposed)
            {
                backend_data->double_set = glLoadTransposeMatrixd;
                backend_data->double_mul = glMultTransposeMatrixd;
            }
            else
            {
                backend_data->double_set = glLoadMatrixd;
                backend_data->double_mul = glMultMatrixd;
            }
        return;
    }
}

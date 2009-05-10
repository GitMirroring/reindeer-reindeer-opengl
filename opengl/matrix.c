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

#include <math.h>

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
_REN_IMPL_MANGLE(matrix_set_sf) (RenReindeer *r,
    const ren_sfloat m[16])
{
    glLoadMatrixf (m);
}
void
_REN_IMPL_MANGLE(matrix_set_df) (RenReindeer *r,
    const ren_dfloat m[16])
{
    glLoadMatrixd (m);
}

void
_REN_IMPL_MANGLE(matrix_set_transpose_sf) (RenReindeer *r,
    const ren_sfloat m[16])
{
    glLoadTransposeMatrixf (m);
}
void
_REN_IMPL_MANGLE(matrix_set_transpose_df) (RenReindeer *r,
    const ren_dfloat m[16])
{
    glLoadTransposeMatrixd (m);
}

void
_REN_IMPL_MANGLE(matrix_mul_sf) (RenReindeer *r,
    const ren_sfloat m[16])
{
    glMultMatrixf (m);
}
void
_REN_IMPL_MANGLE(matrix_mul_df) (RenReindeer *r,
    const ren_dfloat m[16])
{
    glMultMatrixd (m);
}

void
_REN_IMPL_MANGLE(matrix_mul_transpose_sf) (RenReindeer *r,
    const ren_sfloat m[16])
{
    glMultTransposeMatrixf (m);
}
void
_REN_IMPL_MANGLE(matrix_mul_transpose_df) (RenReindeer *r,
    const ren_dfloat m[16])
{
    glMultTransposeMatrixd (m);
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

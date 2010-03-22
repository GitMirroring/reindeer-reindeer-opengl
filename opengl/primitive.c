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
#include "conversion.h"

ren_bool
REN_IMPL_MANGLE(primitive) (RenReindeer *r,
    RenPrimitive prim, ren_size offset, ren_size count)
{
    RenReindeerBackData *back_data = ren_reindeer_back_data (r);
    const GLvoid *start = back_data->ixarrayp;
    GLenum type = back_data->ixarray_type;
    ren_size elemsize = opengl_type_sizeof (type);
    GLenum glprim = convert_ren_prim_to_gl_prim (prim);
    if (glprim == -1)
        return;
    else
        glDrawElements (glprim, count, type, start + (offset * elemsize));
}


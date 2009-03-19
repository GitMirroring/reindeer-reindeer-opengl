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

#define _REN_IMPL_CODE_T(F, T)\
    GET_BACKEND_DATA\
    const GLvoid *start = backend_data->ixarrayp;\
    GLenum type = backend_data->ixarray_type;\
    ren_size elem_size = opengl_type_sizeof (type);\
    GLenum glprim = convert_ren_prim_to_gl_prim (prim);\
    if (glprim == -1)\
        return;\
    else\
        glDrawElements (glprim, count, type, start + (offset * elem_size));
_REN_FUNC_INDEX (primitive)
#undef _REN_IMPL_CODE_T

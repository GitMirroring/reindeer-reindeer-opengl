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

static ren_bool
coord_array_unbind (RenReindeer *r, RenCoordArray *vxarray);

ren_bool
_REN_IMPL_MANGLE(coord_array_bind) (RenReindeer *r, RenCoordArray *vxarray)
{
    if (vxarray == NULL)
    {
        GET_BACKEND_DATA
        ren_coord_array_disable (r);
        return coord_array_unbind (r, backend_data->bound_coord);
    }

    RenType type;
    ren_uint num;
    _ren_coord_array_type (vxarray, &type, &num);
    GLenum gl_type = convert_ren_type_to_gl_type (type);
    if (gl_type == -1)
        return REN_FALSE;

    RenDataBlock *datablock;
    ren_offset start;
    ren_size count;
    ren_size stride;
    _ren_vertex_array_data ((RenVertexArray *)vxarray,
        &datablock, &start, &count, &stride);

    const void *data;
    ren_size size;
    RenUsage usage;
    _ren_data_block_data (datablock, &data, &size, &usage);

    if (num > 4)
        num = 4;
    if (type == REN_TYPE_SBYTE)
        return REN_FALSE;
    /* FIXME: The signed byte type is not actually valid for
    VertexPointer, in that case we might need to convert. That could
    however be done by the main library since it's common enough that
    many backends will want to use such converted data. Unsigned types
    are not either supported, but I think that will apply for Reindeer
    as well. */
    glVertexPointer (num, gl_type, stride, data + start);
    return REN_TRUE;
}

void
_REN_IMPL_MANGLE(coord_array_enable) (RenReindeer *r)
{
    glEnableClientState (GL_VERTEX_ARRAY);
}

void
_REN_IMPL_MANGLE(coord_array_disable) (RenReindeer *r)
{
    glDisableClientState (GL_VERTEX_ARRAY);
}

void
_REN_IMPL_MANGLE(coord_array_unload) (RenReindeer *r, RenCoordArray *vxarray)
{
    /* TODO: After this function, sharedata for vxarray needs to be set to
    NULL.  */
}

static ren_bool
coord_array_unbind (RenReindeer *r, RenCoordArray *vxarray)
{

}

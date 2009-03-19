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

#ifndef REN__OPENGL__OPENGL_H_
#define REN__OPENGL__OPENGL_H_

#define _REN_IMPL_NAME opengl

#include <ren/ren.h>
#include <ren/impl.h>

#include <GL/gl.h>

extern RenBackend *_ren__opengl__backend;

struct _RenBackendDataImplOpengl
{
    RenCoordArray* bound_coord;
    RenColorArray* bound_color;
    RenNormalArray* bound_normal;

    const GLvoid *ixarrayp; /* NULL if server element array is bound. */
    GLenum ixarray_type;
};

#define GET_BACKEND_DATA\
    struct _RenBackendDataImplOpengl *backend_data =\
        (struct _RenBackendDataImplOpengl *)\
            _ren_get_backend_data (r/*, _ren__opengl__backend*/);

#endif /* REN__OPENGL__OPENGL_H_ */

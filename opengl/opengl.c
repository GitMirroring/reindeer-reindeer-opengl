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

#include <stdlib.h>

RenBackend *_ren__opengl__backend = NULL;

ren_bool
_REN_IMPL_MANGLE(backend_init) (RenBackend *backend)
{
    _ren__opengl__backend = backend;
    return REN_TRUE;
}

ren_bool
_REN_IMPL_MANGLE(backend_fini) (void)
{
    return REN_TRUE;
}

ren_bool
_REN_IMPL_MANGLE(init) (RenReindeer *r)
{
    struct _RenBackendDataImplOpengl *backend_data =
        (struct _RenBackendDataImplOpengl *)
            calloc (1, sizeof (struct _RenBackendDataImplOpengl));
    if (!backend_data)
        return REN_FALSE;

    _ren_set_backend_data (r/*, _ren__opengl__backend*/, backend_data);

    glFrontFace (GL_CW);
    glEnable (GL_CULL_FACE);
    glLightModeli (GL_LIGHT_MODEL_LOCAL_VIEWER, GL_TRUE);

    return REN_TRUE;
}

ren_bool
_REN_IMPL_MANGLE(fini) (RenReindeer *r)
{
    GET_BACKEND_DATA
    free (backend_data);

    return REN_TRUE;
}

void
_REN_IMPL_MANGLE(flush) (RenReindeer *r)
{
    glFlush ();
}

void
_REN_IMPL_MANGLE(finish) (RenReindeer *r)
{
    glFinish ();
}

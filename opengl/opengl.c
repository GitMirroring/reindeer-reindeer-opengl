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

ren_bool
REN_IMPL_MANGLE(backend_init) (RenBackend *backend)
{
    return TRUE;
}

ren_bool
REN_IMPL_MANGLE(backend_fini) (void)
{
    return TRUE;
}

ren_size REN_IMPL_MANGLE(context_data_size) = sizeof (RenContextData);

void
REN_IMPL_MANGLE(context_data_init) (RenContextData *cdata)
{
    cdata->prev_object = NULL;
    cdata->prev_template = NULL;
    cdata->prev_mode = 0;
    cdata->curr_coord_array = NULL;
    cdata->prev_coord_array = NULL;
    cdata->curr_color_array = NULL;
    cdata->prev_color_array = NULL;
    cdata->curr_normal_array = NULL;
    cdata->prev_normal_array = NULL;
}

#if 0
void
REN_IMPL_MANGLE(context_data_fini) (RenContextData *cdata)
{

}
#endif

ren_bool
REN_IMPL_MANGLE(init) (RenReindeer *r)
{
    glFrontFace (GL_CW);
    glEnable (GL_CULL_FACE);
    glHint (GL_PERSPECTIVE_CORRECTION_HINT, GL_NICEST);
    glLightModeli (GL_LIGHT_MODEL_LOCAL_VIEWER, GL_TRUE);

    return TRUE;
}

void
REN_IMPL_MANGLE(flush) (RenReindeer *r)
{
    glFlush ();
}

void
REN_IMPL_MANGLE(finish) (RenReindeer *r)
{
    glFinish ();
}

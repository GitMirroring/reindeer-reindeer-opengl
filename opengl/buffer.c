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
_REN_IMPL_MANGLE(clear) (RenReindeer *r, RenBuffer buffers)
{
    GLbitfield arg = 0;

    if (buffers & REN_BUFFER_COLOR)   arg |= GL_COLOR_BUFFER_BIT;
    if (buffers & REN_BUFFER_DEPTH)   arg |= GL_DEPTH_BUFFER_BIT;
    if (buffers & REN_BUFFER_STENCIL) arg |= GL_STENCIL_BUFFER_BIT;
    if (buffers & REN_BUFFER_ACCUM)   arg |= GL_ACCUM_BUFFER_BIT;

    glClear (arg);
}

#define conv convert_to_gl_clampf
#define _REN_IMPL_CODE_T(F, T)\
    if (components == 3)\
        glClearColor (conv(T, color[0]), conv(T, color[1]),\
            conv(T, color[2]), 1.0);\
    else if (components == 4)\
        glClearColor (conv(T, color[0]), conv(T, color[1]),\
            conv(T, color[2]), conv(T, color[3]));
_REN_FUNC_CLAMP (clear_color)
#undef _REN_IMPL_CODE_T
#undef conv

#define conv convert_to_gl_clampd
#define _REN_IMPL_CODE_T(F, T)\
    glClearDepth (conv (T, depth));
_REN_FUNC_CLAMP (clear_depth)
#undef _REN_IMPL_CODE_T
#undef conv

void
_REN_IMPL_MANGLE(depth_test) (RenReindeer *r, RenTest test)
{
    if (test == REN_TEST_NONE)
        glDisable (GL_DEPTH_TEST);
    else
    {
        glEnable (GL_DEPTH_TEST);
        glDepthFunc (convert_ren_test_to_gl_test (test));
    }
}

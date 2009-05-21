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

#include "color.h"

ren_size
_REN_IMPL_MANGLE(color_backend_data_size) = sizeof (_RenColorBackendData);

#if 0
void
_REN_IMPL_MANGLE(color_backend_data_init) (RenColor *color,
    _RenColorBackendData *backend_data)
{

}
#endif

void
_REN_IMPL_MANGLE(color_backend_data_fini) (RenColor *color,
    _RenColorBackendData *backend_data)
{
    #if 0
    if (backend_data->converted != NULL)
    {
        _ren_color_convert_unref (color,
            REN_COLOR_FORMAT_RGBA, REN_TYPE_SFLOAT);
    }
    #endif
}

void
_REN_IMPL_MANGLE(color_backend_data_update) (RenColor *color,
    _RenColorBackendData *backend_data)
{
    const void *data;
    RenColorFormat format;
    RenType type;
    _ren_color_data (color, &data, &format, &type);
    #if 0 /* TODO */
    if (format != REN_COLOR_FORMAT_RGBA || type != REN_TYPE_SFLOAT)
    {
        backend_data->converted = _ren_color_convert_ref (color,
            REN_COLOR_FORMAT_RGBA, REN_TYPE_SFLOAT);
        backend_data->color_data = backend_data->converted;
    }
    else
    #endif
    {
        backend_data->converted = NULL;
        backend_data->color_data = data;
    }
}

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
#include "color.h"

static void
object_coord_array_bind (RenReindeer *r,
    RenReindeerBackData *back_data, RenVectorArray *coord_array);
static void
object_normal_array_bind (RenReindeer *r,
    RenReindeerBackData *back_data, RenVectorArray *normal_array);

#define BIND_ARRAY(ARRAY,GL_ARRAY)\
    G_STMT_START {\
    if (back_data->curr_##ARRAY != ARRAY)\
    {\
        if (ARRAY == NULL)\
        {\
            back_data->prev_##ARRAY = back_data->curr_##ARRAY;\
            glDisableClientState (GL_ARRAY);\
        }\
        else\
        {\
            if (back_data->curr_##ARRAY != NULL ||\
                ARRAY != back_data->prev_##ARRAY)\
            {\
                object_##ARRAY##_bind (r, back_data, ARRAY);\
                if (back_data->curr_##ARRAY == NULL)\
                    glEnableClientState (GL_ARRAY);\
            }\
            else\
            {\
                glEnableClientState (GL_ARRAY);\
            }\
        }\
        back_data->curr_##ARRAY = ARRAY;\
    } } G_STMT_END

REN_IMPL_MANGLE(object_render) (RenReindeer *r, RenObject *object)
{
    RenTemplate *template;
    RenVectorArray *coord_array;
    RenColorArray *color_array;
    RenVectorArray *normal_array;
    ren_object_data (object, &template,
        &coord_array, &color_array, &normal_array);

    RenReindeerBackData *back_data = ren_reindeer_back_data (r);
    ren_uint32 prev_mode = back_data->prev_mode;
    ren_uint32 mode;

    RenIndexArray *ix_array;
    ren_size num_primitives;
    const RenTemplatePrimitive *primitives;
    ren_template_data_primitives (template,
        &ix_array, &num_primitives, &primitives);

    if (back_data->prev_object != object)
    {
        back_data->prev_object = object;

        BIND_ARRAY (coord_array, GL_VERTEX_ARRAY);
        //BIND_ARRAY (color_array, GL_COLOR_ARRAY);
        BIND_ARRAY (normal_array, GL_NORMAL_ARRAY);
        /* FIXME:
            Actually the code for coord_array could be a bit more
            simple since it can never be set to NULL.  */

        RenTemplate *prev_template = back_data->prev_template;
        if (prev_template != template)
        {
            mode = primitives[0].mode;
            ren_object_begin_mode (r, prev_template, prev_mode, object, mode, NULL/*TODO: user_data*/);
            prev_mode = mode;
            back_data->prev_template = template;
        }
    }

    gint i;
    for (i = 0; i < num_primitives; ++i)
    {
        const RenTemplatePrimitive *primitive = &primitives[i];
        mode = primitive->mode;
        if (mode != prev_mode)
        {
            ren_object_change_mode (r, object, prev_mode, mode, NULL/*TODO: user_data*/);
            prev_mode = mode;
        }
        ren_size vxcount = ren_primitive_vertex_count (primitive->prim, primitive->count);
        GLenum glprim = convert_ren_prim_to_gl_prim (primitive->prim);
        if (ix_array != NULL)
        {
            RenType type;
            RenDataBlock* datablock;
            ren_size start;
            const void *data;
            ren_index_array_data (ix_array, &type, &datablock, &start, NULL);
            ren_data_block_data (datablock, &data, NULL, NULL);
            GLenum ixtype = convert_ren_type_to_gl_type (type);
            const void *ixdata = data + (primitive->offset + start) * opengl_type_sizeof (ixtype);
            glDrawElements (glprim, vxcount, ixtype, ixdata);
        }
        else
            glDrawArrays (glprim, primitive->offset, vxcount);
    }
    back_data->prev_mode = mode;
}

static void
object_coord_array_bind (RenReindeer *r,
    RenReindeerBackData *back_data, RenVectorArray *coord_array)
{
    RenType type;
    ren_uint08 num;
    ren_vector_array_type (coord_array, &type, &num);
    GLenum gl_type = convert_ren_type_to_gl_type (type);
    if (gl_type == -1)
        return;

    RenDataBlock *datablock;
    ren_size start;
    ren_size count;
    ren_size stride;
    ren_vector_array_data (coord_array, &datablock, &start, &count, &stride);

    const void *data;
    ren_size size;
    RenUsage usage;
    ren_data_block_data (datablock, &data, &size, &usage);

    if (num > 4)
        num = 4;
    if (type == REN_TYPE_SINT08)
        return;
    glVertexPointer (num, gl_type, stride, data + start);
}

static void
object_normal_array_bind (RenReindeer *r,
    RenReindeerBackData *back_data, RenVectorArray *normal_array)
{
    RenType type;
    ren_uint08 num;
    ren_vector_array_type (normal_array, &type, &num);
    GLenum gl_type = convert_ren_type_to_gl_type (type);
    if (gl_type == -1)
        return;

    RenDataBlock *datablock;
    ren_size start;
    ren_size count;
    ren_size stride;
    ren_vector_array_data (normal_array, &datablock, &start, &count, &stride);

    const void *data;
    ren_size size;
    RenUsage usage;
    ren_data_block_data (datablock, &data, &size, &usage);

    if (num > 4)
        num = 4;
    glNormalPointer (gl_type, stride, data + start);
}

static inline material_bind (RenReindeer *r,
    GLenum face, RenMaterial *material)
{
    if (material == NULL)
    {
        static const GLfloat black[4] = {0.0, 0.0, 0.0, 1.0};
        static const GLfloat weak[4] = {0.2, 0.2, 0.2, 1.0};
        static const GLfloat strong[4] = {0.8, 0.8, 0.8, 1.0};
        glMaterialfv (face, GL_AMBIENT, weak);
        glMaterialfv (face, GL_DIFFUSE, strong);
        glMaterialfv (face, GL_SPECULAR, black);
        glMaterialfv (face, GL_EMISSION, black);
        glMaterialf (face, GL_SHININESS, 0.0);
        return;
    }

    RenColor *ambient;
    RenColor *diffuse;
    RenColor *specular;
    RenColor *emission;
    ren_dfloat shininess;
    ren_material_data_light (material,
        &ambient, &diffuse, &specular, &emission, &shininess);
    if (ambient == diffuse)
    {
        glMaterialfv (face, GL_AMBIENT_AND_DIFFUSE, get_color (ambient, r));
    }
    else
    {
        glMaterialfv (face, GL_AMBIENT, get_color (ambient, r));
        glMaterialfv (face, GL_DIFFUSE, get_color (diffuse, r));
    }
    glMaterialfv (face, GL_SPECULAR, get_color (specular, r));
    glMaterialfv (face, GL_EMISSION, get_color (emission, r));
    glMaterialf (face, GL_SHININESS, (GLfloat) shininess);
}

REN_IMPL_MANGLE(object_change_material) (RenReindeer *r,
    RenMaterial *front, RenMaterial *back, void *user_data)
{
    if (front == back)
    {
        material_bind (r, GL_FRONT_AND_BACK, front);
    }
    else
    {
        material_bind (r, GL_FRONT, front);
        material_bind (r, GL_BACK, back);
    }
}

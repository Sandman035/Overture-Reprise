#include "core/ecs.h"
#include "core/serialize_deserialize.h"
#include "core/systems.h"
#include "graphics/render_obj.h"
#include "math/matrix.h"
#include "math/quaternion.h"
#include "math/types.h"
#include "math/vector.h"
#include "platform/window.h"
#include "world/camera.h"
#include <stdlib.h>
#include <string.h>
#include "world/transform.h"

REGISTER_COMPONENT(transform_t);

void* deserialize_transform_t(serial_component_t comp) {
    transform_t* transform = malloc(sizeof(transform_t));

    transform->scale = vec3(0, 0, 0);
    transform->pos = vec3(0, 0, 0);
    transform->rot = quat_from_axis_angle(vec3(0, 0, 0), 0);

    for (size_t i = 0; i < comp.data_count; i++) {
        if (strcmp(comp.data[i].name, "pos") == 0) {
            memcpy(transform->pos.raw, comp.data[i].data, sizeof(float[3]));
        }
        if (strcmp(comp.data[i].name, "rot") == 0) {
            memcpy(transform->rot.raw, comp.data[i].data, sizeof(float[4]));
        }
        if (strcmp(comp.data[i].name, "scale") == 0) {
            memcpy(transform->scale.raw, comp.data[i].data, sizeof(float[3]));
        }
    }

    return transform;
}

void update_render_obj_transform() {
    entity_t*list = FILTER_ENTITIES(transform_t, render_object_t);

    for (uint64_t i = 0; list[i] != ENTITY_INVALID; i++) {
        render_object_t* obj = get_comp(list[i], GET_ID(render_object_t));
        transform_t* transform = get_comp(list[i], GET_ID(transform_t));

        mat4_t world = mat4_identity();
        world = scale_mat4(world, transform->scale);
        world = rotate_mat4(world, transform->rot);
        world = translate_mat4(world, transform->pos);
        obj->world_transform = world;
    }

    free(list);
}

REGISTER_SYSTEM(update_render_obj_transform, PRE_RENDER);

void update_camera_transform() {
    entity_t* list = FILTER_ENTITIES(transform_t, camera_t);

    for (uint64_t i = 0; list[i] != ENTITY_INVALID; i++) {
        camera_t* camera = get_comp(list[i], GET_ID(camera_t));
        transform_t* transform = get_comp(list[i], GET_ID(transform_t));

        mat4_t view = mat4_identity();
        //view = scale_mat4(view, vec3_scale(transform->scale, -1.0)); // this isn't scaled but inverted
        view = translate_mat4(view, vec3_scale(transform->pos, -1.0));
        view = rotate_mat4(view, quat_inverse(transform->rot));
        get_window(camera->window_id)->context.view = view;
        get_window(camera->window_id)->context.view_pos = transform->pos;
    }

    free(list);
}

REGISTER_SYSTEM(update_camera_transform, PRE_RENDER);

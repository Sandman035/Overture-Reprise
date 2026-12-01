#include "graphics/lights.h"
#include "core/ecs.h"
#include "core/log.h"
#include "core/serialize_deserialize.h"
#include "core/systems.h"
#include "graphics/render_obj.h"
#include "math/matrix.h"
#include "math/vector.h"
#include "platform/window.h"
#include "world/transform.h"

REGISTER_COMPONENT(point_light_t);
REGISTER_COMPONENT(directional_light_t);

void* deserialize_point_light_t(serial_component_t comp) {
    point_light_t* light = malloc(sizeof(point_light_t));

    for (size_t i = 0; i < comp.data_count; i++) {
        if (strcmp(comp.data[i].name, "colour") == 0) {
            memcpy(light->colour.raw, comp.data[i].data, sizeof(float[3]));
        }
        if (strcmp(comp.data[i].name, "intensity") == 0) {
            light->intensity = *(float*)comp.data[i].data;
        }
    }

    light->window_id = get_last_window();

    return light;
}

void* deserialize_directional_light_t(serial_component_t comp) {
    directional_light_t* light = malloc(sizeof(directional_light_t));

    for (size_t i = 0; i < comp.data_count; i++) {
        if (strcmp(comp.data[i].name, "colour") == 0) {
            memcpy(light->colour.raw, comp.data[i].data, sizeof(float[3]));
        }
        if (strcmp(comp.data[i].name, "intensity") == 0) {
            light->intensity = *(float*)comp.data[i].data;
        }
    }

    light->window_id = get_last_window();

    return light;
}

void sort_lights() {
    TRACE("Sorting lights to windows");

    entity_t* list = FILTER_ENTITIES(point_light_t);

    for (uint64_t i = 0; list[i] != ENTITY_INVALID; i++) {
        point_light_t* light = get_comp(list[i], GET_ID(point_light_t));
        window_data_t* window = get_window(light->window_id);

        if (window == NULL) {
            WARN("Window %ld doesn't exist skipping light %p.", light->window_id, light);
            continue;
        }

        window->context.point_lights.n++;
    }

    for (uint64_t i = 0; list[i] != ENTITY_INVALID; i++) {
        point_light_t* light = get_comp(list[i], GET_ID(point_light_t));
        window_data_t* window = get_window(light->window_id);
        transform_t* transform = get_comp(list[i], GET_ID(transform_t));

        if (window == NULL) {
            WARN("Window %ld doesn't exist skipping light %p.", light->window_id, light);
            continue;
        }

        vec3_t pos = vec3(0.0, 0.0, 0.0);

        if (transform != NULL) {
            pos = transform->pos;
        }

        point_light_list_t* lights = &window->context.point_lights;

        if (!lights->allocated) {
            lights->lights = malloc(lights->n * sizeof(point_light_info_t));
            lights->allocated = 1;

            lights->n = 0; // this is so we can use this as the idx
        }

        lights->lights[lights->n].pos = pos;
        lights->lights[lights->n].intensity = light->intensity;
        lights->lights[lights->n].colour = light->colour;
        lights->n++;
    }

    free(list);

    list = FILTER_ENTITIES(directional_light_t);

    for (uint64_t i = 0; list[i] != ENTITY_INVALID; i++) {
        directional_light_t* light = get_comp(list[i], GET_ID(directional_light_t));
        window_data_t* window = get_window(light->window_id);

        if (window == NULL) {
            WARN("Window %ld doesn't exist skipping light %p.", light->window_id, light);
            continue;
        }

        window->context.directional_lights.n++;
    }

    for (uint64_t i = 0; list[i] != ENTITY_INVALID; i++) {
        directional_light_t* light = get_comp(list[i], GET_ID(directional_light_t));
        window_data_t* window = get_window(light->window_id);
        transform_t* transform = get_comp(list[i], GET_ID(transform_t));

        if (window == NULL) {
            WARN("Window %ld doesn't exist skipping light %p.", light->window_id, light);
            continue;
        }

        // NOTE: having this be the default from which this get rotated is kinda weird but idk how else to do it using transform
        // maybe add a forward vector the directional lights?
        vec3_t dir = vec3(1.0, 0.0, 0.0);

        if (transform != NULL) {
            mat4_t rotation = mat4_rotation(transform->rot);
            dir = transform_vec3_mat4(dir, rotation);
        }

        directional_light_list_t* lights = &window->context.directional_lights;

        if (!lights->allocated) {
            lights->lights = malloc(lights->n * sizeof(directional_light_info_t));
            lights->allocated = 1;

            lights->n = 0; // this is so we can use this as the idx
        }

        lights->lights[lights->n].direction = dir;
        lights->lights[lights->n].intensity = light->intensity;
        lights->lights[lights->n].colour = light->colour;
        lights->n++;
    }

    free(list);
}

REGISTER_SYSTEM(sort_lights, PRE_RENDER);

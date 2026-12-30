#include "world/time.h"
#include "core/log.h"
#include "core/systems.h"
#include <GLFW/glfw3.h>

double previous_time;
double accumulator;
double delta_time;
double interp_alpha;

void init_time() {
    previous_time = glfwGetTime();
    accumulator = 0.0;
}

void update_time() {
    double current_time = glfwGetTime();
    delta_time = current_time - previous_time;
    previous_time = current_time;

    TRACE("DELTA T: %f", delta_time);

    // TODO: clamp frametime to reduce stuttering from big frame drops
    
    accumulator += delta_time;

    interp_alpha = accumulator * FIXED_UPDATE_FREQUENCY;
}

void run_fixed_update() {
    while (accumulator >= 1.0 / FIXED_UPDATE_FREQUENCY) {
        run_systems_sequential(PRE_FIXED);
        run_systems_sequential(FIXED);
        run_systems_sequential(POST_FIXED);

        accumulator -= 1.0 / FIXED_UPDATE_FREQUENCY;
    }
}

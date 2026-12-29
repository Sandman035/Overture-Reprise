#include "core/ecs.h"
#include "core/systems.h"
#include "graphics/opengl.h"
#include "platform/window.h"
#include "world/time.h"

//temp
int should_exit = 0;

int main() {
    init_windowing();

    run_systems_sequential(STARTUP);

    run_systems_sequential(SETUP);
    
    init_time();

    while (!should_exit) {
        update_time();

        run_systems_sequential(INPUT);

        run_fixed_update();

        // TODO: wait until proper parrallelization implementation
        //run_systems_parrallel(PRE_UPDATE);
        //run_systems_parrallel(UPDATE);
        //run_systems_parrallel(POST_UPDATE);
        run_systems_sequential(PRE_UPDATE);
        run_systems_sequential(UPDATE);
        run_systems_sequential(POST_UPDATE);

        run_systems_sequential(PRE_RENDER);
        run_systems_sequential(RENDER);
        run_systems_sequential(POST_RENDER);
    }

    run_systems_sequential(CLEANUP);

    cleanup_opengl();
    cleanup_windowing();

    cleanup_ecs();
}

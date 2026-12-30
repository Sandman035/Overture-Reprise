#ifndef OVERTURE_TIME
#define OVERTURE_TIME

#define FIXED_UPDATE_FREQUENCY 60

extern double delta_time;
extern double interp_alpha;

void init_time();
void update_time();

void run_fixed_update();

#endif

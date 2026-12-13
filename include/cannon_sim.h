#ifndef CANNON_SIM_H
#define CANNON_SIM_H

#include <stddef.h>

typedef struct {
    double init_speed_mps;
    double launch_angle_rad;
    double init_x_m;
    double init_y_m;
    double gravity_mps2;
    double dt_s;
} CannonConfig;

typedef struct {
    double time_s;
    double x_m;
    double y_m;
    double vx_mps;
    double vy_mps;
} CannonState;

typedef struct {
    double impact_time_s;
    double range_m;
    double max_height_m;
    size_t steps;
} CannonImpactSummary;

CannonConfig cannon_default_config(void);
CannonState cannon_state_at(const CannonConfig *cfg, double t);
CannonImpactSummary cannon_analytic_impact(const CannonConfig *cfg);

#endif /* CANNON_SIM_H */

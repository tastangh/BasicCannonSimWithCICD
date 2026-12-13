#include "cannon_sim.h"

#include <math.h>

#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif

CannonConfig cannon_default_config(void) {
    CannonConfig cfg;
    cfg.init_speed_mps = 50.0;
    cfg.launch_angle_rad = M_PI / 6.0; /* 30 degrees */
    cfg.init_x_m = 0.0;
    cfg.init_y_m = 0.0;
    cfg.gravity_mps2 = 9.81;
    cfg.dt_s = 0.01;
    return cfg;
}

CannonState cannon_state_at(const CannonConfig *cfg, double t) {
    CannonState st;
    double vx0 = cfg->init_speed_mps * cos(cfg->launch_angle_rad);
    double vy0 = cfg->init_speed_mps * sin(cfg->launch_angle_rad);
    st.time_s = t;
    st.vx_mps = vx0;
    st.vy_mps = vy0 - cfg->gravity_mps2 * t;
    st.x_m = cfg->init_x_m + vx0 * t;
    st.y_m = cfg->init_y_m + vy0 * t - 0.5 * cfg->gravity_mps2 * t * t;
    return st;
}

CannonImpactSummary cannon_analytic_impact(const CannonConfig *cfg) {
    CannonImpactSummary res;
    double vx0 = cfg->init_speed_mps * cos(cfg->launch_angle_rad);
    double vy0 = cfg->init_speed_mps * sin(cfg->launch_angle_rad);
    double disc = vy0 * vy0 + 2.0 * cfg->gravity_mps2 * cfg->init_y_m;
    double t_impact = (vy0 + sqrt(disc > 0.0 ? disc : 0.0)) / cfg->gravity_mps2;
    double t_apex = vy0 > 0.0 ? (vy0 / cfg->gravity_mps2) : 0.0;

    res.impact_time_s = t_impact;
    res.range_m = cfg->init_x_m + vx0 * t_impact;
    res.max_height_m = cfg->init_y_m + vy0 * t_apex - 0.5 * cfg->gravity_mps2 * t_apex * t_apex;
    res.steps = (size_t)(t_impact / cfg->dt_s) + 1;
    return res;
}

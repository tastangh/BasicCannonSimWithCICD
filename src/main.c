#include "cannon_sim.h"

#include <math.h>
#include <stdio.h>
#include <stdlib.h>

#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif

int main(int argc, char *argv[]) {
    CannonConfig cfg = cannon_default_config();
    if (argc >= 2) {
        cfg.launch_angle_rad = atof(argv[1]) * (M_PI / 180.0);
    }
    if (argc >= 3) {
        cfg.init_speed_mps = atof(argv[2]);
    }

    CannonImpactSummary summary = cannon_analytic_impact(&cfg);
    printf("time_s,x_m,y_m,vx_mps,vy_mps\n");
    for (double t = 0.0; t < summary.impact_time_s; t += cfg.dt_s) {
        CannonState st = cannon_state_at(&cfg, t);
        if (st.y_m < 0.0) {
            break;
        }
        printf("%.4f,%.6f,%.6f,%.6f,%.6f\n", st.time_s, st.x_m, st.y_m, st.vx_mps, st.vy_mps);
    }
    CannonState end = cannon_state_at(&cfg, summary.impact_time_s);
    printf("%.4f,%.6f,%.6f,%.6f,%.6f\n",
           summary.impact_time_s, summary.range_m, 0.0, end.vx_mps, end.vy_mps);
    fprintf(stderr, "Impact time=%.6f s, range=%.6f m, max_height=%.6f m\n",
            summary.impact_time_s, summary.range_m, summary.max_height_m);
    return 0;
}

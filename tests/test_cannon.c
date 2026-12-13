#include "cannon_sim.h"

#include <math.h>
#include <stdio.h>

#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif

static int pass_count = 0;
static int fail_count = 0;

static void check_near(double expected, double actual, double tol, const char *name) {
    if (fabs(expected - actual) <= tol) {
        printf("[PASS] %s (expected=%.6f, actual=%.6f)\n", name, expected, actual);
        pass_count++;
    } else {
        printf("[FAIL] %s (expected=%.6f, actual=%.6f, diff=%.6f)\n",
               name, expected, actual, fabs(expected - actual));
        fail_count++;
    }
}

int main(void) {
    CannonConfig cfg = cannon_default_config(); /* 30 deg, 50 m/s, g=9.81 */
    CannonImpactSummary sum = cannon_analytic_impact(&cfg);

    check_near(5.096840, sum.impact_time_s, 1e-5, "30deg_impact_time");
    check_near(220.699644, sum.range_m, 1e-4, "30deg_impact_range");
    check_near(31.855250, sum.max_height_m, 1e-4, "30deg_max_height");

    CannonConfig cfg45 = cfg;
    cfg45.launch_angle_rad = M_PI / 4.0;
    CannonImpactSummary sum45 = cannon_analytic_impact(&cfg45);
    check_near(254.841998, sum45.range_m, 1e-4, "45deg_max_range");

    CannonState impact_state = cannon_state_at(&cfg, sum.impact_time_s);
    check_near(0.0, impact_state.y_m, 1e-9, "impact_altitude_zero");

    printf("Summary: %d passed, %d failed\n", pass_count, fail_count);
    return fail_count == 0 ? 0 : 1;
}

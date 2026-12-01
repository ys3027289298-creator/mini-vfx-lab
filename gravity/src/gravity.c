
/* gravity: force field with a capture radius and energy check. */
#include <stdio.h>
#include <math.h>

static double force(double g, double m, double r) {
    if (r <= 0.0) return -1.0;
    return g * m / (r*r);
}

/* potential energy, zero at infinity */
static double potential(double g, double m, double r) {
    if (r <= 0.0) return -1.0;
    return -g * m / r;
}

/* bound when kinetic plus potential is negative */
static int bound(double v, double g, double m, double r) {
    if (r <= 0.0) return -1;
    double e = 0.5*v*v + potential(g, m, r);
    return e < 0.0 ? 1 : 0;
}

static int failures = 0;
static void check(const char* n,int ok){printf("%s=%d\n",n,ok?1:0);if(!ok)failures++;}

int main(void) {
    check("force", fabs(force(1.0, 1.0, 1.0) - 1.0) < 1e-9);
    check("falls_off", force(1.0, 1.0, 2.0) < force(1.0, 1.0, 1.0));
    check("force_bad", force(1.0, 1.0, 0.0) < 0.0);

    check("pot_neg", potential(1.0, 1.0, 1.0) < 0.0);
    check("pot_bad", potential(1.0, 1.0, 0.0) < 0.0);

    check("bound", bound(0.1, 1.0, 1.0, 1.0) == 1);
    check("escape", bound(100.0, 1.0, 1.0, 1.0) == 0);
    check("bound_bad", bound(1.0, 1.0, 1.0, 0.0) == -1);

    printf("all_ok=%d\n", failures==0);
    return failures==0?0:1;
}

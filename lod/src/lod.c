
/* lod: particle budget by screen size. */
#include <stdio.h>

/* projected radius in pixels */
static double screen_radius(double world_r, double dist, double focal) {
    if (world_r <= 0.0 || dist <= 0.0 || focal <= 0.0) return -1.0;
    return world_r * focal / dist;
}

/* skip particles smaller than a pixel at the lowest level */
static int visible(double px_radius) { return px_radius >= 0.5 ? 1 : 0; }

/* how many of n survive at a distance, given a uniform density */
static int kept(int n, double dist, double ref) {
    if (n <= 0 || dist <= 0.0 || ref <= 0.0) return -1;
    double f = ref / dist;
    if (f >= 1.0) return n;
    int k = (int)(n * f * f);
    return k < 1 ? 1 : k;
}

static int failures = 0;
static void check(const char* n,int ok){printf("%s=%d\n",n,ok?1:0);if(!ok)failures++;}

int main(void) {
    check("near_big", screen_radius(1.0, 1.0, 500.0) > 400.0);
    check("far_small", screen_radius(1.0, 100.0, 500.0) < 10.0);
    check("sr_bad", screen_radius(0.0, 1.0, 500.0) < 0.0);

    check("vis", visible(1.0) == 1);
    check("invis", visible(0.1) == 0);
    check("edge", visible(0.5) == 1);

    check("all", kept(100, 1.0, 1.0) == 100);
    check("half", kept(100, 2.0, 1.0) < 100);
    check("falloff", kept(100, 2.0, 1.0) < kept(100, 1.5, 1.0));
    check("min1", kept(1, 1000.0, 1.0) == 1);
    check("bad", kept(0, 1.0, 1.0) == -1);

    printf("all_ok=%d\n", failures==0);
    return failures==0?0:1;
}

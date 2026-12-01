
/* ribbon: expand a polyline into a strip with a width and a miter limit. */
#include <stdio.h>
#include <math.h>

/* perpendicular offset for a segment */
static int normal2(double x0,double y0,double x1,double y1,double* nx,double* ny) {
    if (!nx || !ny) return -1;
    double dx = x1-x0, dy = y1-y0;
    double len = sqrt(dx*dx + dy*dy);
    if (len < 1e-9) return -2;
    *nx = -dy/len; *ny = dx/len;
    return 0;
}

/* the miter length grows as 1/sin(theta/2); cap it */
static double miter_len(double half_angle_deg, double limit) {
    if (half_angle_deg <= 0.0 || half_angle_deg >= 90.0 || limit <= 0.0) return -1.0;
    double s = sin(half_angle_deg * 3.14159265358979323846 / 180.0);
    double m = 1.0 / s;
    return m > limit ? limit : m;
}

/* segment count needed to keep the chord error under a tolerance */
static int segments_for(double radius, double tolerance) {
    if (radius <= 0.0 || tolerance <= 0.0) return -1;
    if (tolerance >= radius) return 4;
    double a = 2.0 * acos(1.0 - tolerance/radius);
    int n = (int)(2.0 * 3.14159265358979323846 / a);
    return n < 4 ? 4 : n;
}

static int failures = 0;
static void check(const char* n,int ok){printf("%s=%d\n",n,ok?1:0);if(!ok)failures++;}

int main(void) {
    double nx=0, ny=0;
    check("nrm", normal2(0,0,1,0,&nx,&ny) == 0);
    check("nrm_up", fabs(ny - 1.0) < 1e-9);
    check("degenerate", normal2(0,0,0,0,&nx,&ny) == -2);
    check("bad", normal2(0,0,1,0,NULL,&ny) == -1);

    check("miter", miter_len(45.0, 10.0) > 1.3);
    check("capped", miter_len(1.0, 2.0) == 2.0);
    check("miter_bad", miter_len(0.0, 2.0) < 0.0);

    int n1 = segments_for(10.0, 0.1);
    int n2 = segments_for(10.0, 1.0);
    check("tighter_more", n1 > n2);
    check("min4", segments_for(1.0, 100.0) == 4);
    check("seg_bad", segments_for(0.0, 0.1) == -1);

    printf("all_ok=%d\n", failures==0);
    return failures==0?0:1;
}

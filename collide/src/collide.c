
/* collide: particle vs plane with restitution and friction. */
#include <stdio.h>

typedef struct { double x,y,z; } V3;

static int plane_hit(V3 p, V3 n, double d) {
    double s = p.x*n.x + p.y*n.y + p.z*n.z - d;
    return s < 0.0 ? 1 : 0;
}

/* reflect the normal component, damp the tangential one */
static int bounce(V3* v, V3 n, double rest, double fric) {
    if (!v || rest < 0.0 || rest > 1.0 || fric < 0.0 || fric > 1.0) return -1;
    double vn = v->x*n.x + v->y*n.y + v->z*n.z;
    V3 tang = { v->x - vn*n.x, v->y - vn*n.y, v->z - vn*n.z };
    V3 norm = { vn*n.x, vn*n.y, vn*n.z };
    v->x = tang.x*(1.0-fric) - norm.x*rest;
    v->y = tang.y*(1.0-fric) - norm.y*rest;
    v->z = tang.z*(1.0-fric) - norm.z*rest;
    return 0;
}

/* a particle is at rest when its speed drops under a threshold */
static int at_rest(V3 v, double eps) {
    if (eps <= 0.0) return -1;
    return (v.x*v.x + v.y*v.y + v.z*v.z) < eps*eps;
}

static int failures = 0;
static void check(const char* n,int ok){printf("%s=%d\n",n,ok?1:0);if(!ok)failures++;}

int main(void) {
    V3 n = {0,1,0};
    check("hit", plane_hit((V3){0,-1,0}, n, 0.0) == 1);
    check("miss", plane_hit((V3){0,1,0}, n, 0.0) == 0);

    V3 v = {1,-1,0};
    check("bounce", bounce(&v, n, 1.0, 0.0) == 0);
    check("vy_flipped", v.y > 0.0);
    check("vx_kept", v.x > 0.99);

    V3 t = {1,0,0};
    bounce(&t, n, 1.0, 1.0);
    check("friction_kills_tangent", t.x < 1e-9);

    check("rest", at_rest((V3){0.01,0,0}, 0.1) == 1);
    check("moving", at_rest((V3){1,0,0}, 0.1) == 0);
    check("rest_bad", at_rest(v, 0.0) == -1);

    printf("all_ok=%d\n", failures==0);
    return failures==0?0:1;
}

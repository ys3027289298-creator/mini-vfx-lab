
/* pool: fixed-capacity particle array with reuse. */
#include <stdio.h>

#define CAP 4

typedef struct { double life; int alive; } P;
typedef struct { P p[CAP]; int n; } Pool;

static void pool_init(Pool* pl) { pl->n = 0; }

static int acquire(Pool* pl) {
    if (!pl) return -1;
    for (int i = 0; i < pl->n; i++) if (!pl->p[i].alive) return i;
    if (pl->n >= CAP) return -2;
    pl->p[pl->n].alive = 1; pl->p[pl->n].life = 1.0;
    return pl->n++;
}

static int release(Pool* pl, int idx) {
    if (!pl || idx < 0 || idx >= pl->n) return -1;
    pl->p[idx].alive = 0;
    return 0;
}

static int alive_count(const Pool* pl) {
    if (!pl) return -1;
    int c = 0;
    for (int i = 0; i < pl->n; i++) if (pl->p[i].alive) c++;
    return c;
}

static int failures = 0;
static void check(const char* n,int ok){printf("%s=%d\n",n,ok?1:0);if(!ok)failures++;}

int main(void) {
    Pool pl; pool_init(&pl);
    int a = acquire(&pl), b = acquire(&pl);
    check("acq", a == 0 && b == 1);
    check("alive2", alive_count(&pl) == 2);
    check("rel", release(&pl, a) == 0);
    check("alive1", alive_count(&pl) == 1);
    int c = acquire(&pl);
    check("reuse", c == 0);
    check("rel_bad", release(&pl, 99) == -1);

    Pool q; pool_init(&q);
    for (int i = 0; i < CAP; i++) acquire(&q);
    check("full", acquire(&q) == -2);
    check("count", alive_count(&q) == CAP);
    check("null", alive_count(NULL) == -1);

    printf("all_ok=%d\n", failures==0);
    return failures==0?0:1;
}


/* sort: depth ordering cost and when to skip it. */
#include <stdio.h>

/* comparison sort cost */
static long sort_cost(int n) {
    if (n <= 0) return -1;
    long c = 0;
    for (int i = 2; i <= n; i++) c += i;   /* ~n^2/2 comparisons */
    return c;
}

/* bucket sort is linear in particles plus buckets */
static long bucket_cost(int n, int buckets) {
    if (n <= 0 || buckets <= 0) return -1;
    return n + buckets;
}

/* additive blending makes order irrelevant */
static int needs_sort(int blend_mode) {
    return blend_mode == 0 ? 0 : (blend_mode == 1 ? 1 : -1);
}

static int failures = 0;
static void check(const char* n,int ok){printf("%s=%d\n",n,ok?1:0);if(!ok)failures++;}

int main(void) {
    check("small", sort_cost(2) == 2);
    check("grows", sort_cost(100) > sort_cost(10));
    check("bad", sort_cost(0) == -1);

    check("bucket", bucket_cost(100, 10) == 110);
    check("cheaper", bucket_cost(1000, 50) < sort_cost(1000));
    check("b_bad", bucket_cost(1, 0) == -1);

    check("additive_skip", needs_sort(0) == 0);
    check("alpha_sort", needs_sort(1) == 1);
    check("unknown", needs_sort(9) == -1);

    printf("all_ok=%d\n", failures==0);
    return failures==0?0:1;
}

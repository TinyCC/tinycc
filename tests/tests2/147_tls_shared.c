#include <stdio.h>

#ifdef DEFS
__thread int tls_int = 1234;
__thread int tls_array[4] = { 10, 11, 12, 13 };
static __thread int tls_static = 11;
static __thread double tls_double_a = 1.5;
static __thread double tls_double_b = 2.5;

int tls_sum(void)
{
    return tls_int + tls_array[2];
}

int tls_static_sum(void)
{
    return tls_static + tls_array[2];
}

double tls_double_sum(void)
{
    return tls_double_a + tls_double_b;
}
#else
extern __thread int tls_int;
extern __thread int tls_array[4];
int tls_sum(void);
int tls_static_sum(void);
double tls_double_sum(void);

static __thread int local_tls = 7;

int main(void)
{
    int errors = 0;
    int *p = &tls_int;
    int *q = &tls_array[2];
    int *l = &local_tls;

    if (tls_int != 1234 || tls_array[2] != 12 || tls_sum() != 1246)
        errors = 1;
    if (tls_static_sum() != 23 || tls_double_sum() != 4.0)
        errors = 1;
    tls_int = 5678;
    tls_array[2] = 22;
    if (*p != 5678 || *q != 22 || tls_sum() != 5700)
        errors = 1;
    if (tls_static_sum() != 33 || tls_double_sum() != 4.0)
        errors = 1;
    if (local_tls != 7 || *l != 7)
        errors = 1;
    printf("tls shared errors: %d\n", errors);
    return errors;
}
#endif

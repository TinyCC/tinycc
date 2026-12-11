#include <stdio.h>

#ifdef DEFS
__thread int tls_int = 1234;
__thread int tls_array[4] = { 10, 11, 12, 13 };

int tls_sum(void)
{
    return tls_int + tls_array[2];
}
#else
extern __thread int tls_int;
extern __thread int tls_array[4];
int tls_sum(void);

static __thread int local_tls = 7;

int main(void)
{
    int errors = 0;
    int *p = &tls_int;
    int *q = &tls_array[2];
    int *l = &local_tls;

    if (tls_int != 1234 || tls_array[2] != 12 || tls_sum() != 1246)
        errors = 1;
    tls_int = 5678;
    tls_array[2] = 22;
    if (*p != 5678 || *q != 22 || tls_sum() != 5700)
        errors = 1;
    if (local_tls != 7 || *l != 7)
        errors = 1;
    printf("tls shared errors: %d\n", errors);
    return errors;
}
#endif

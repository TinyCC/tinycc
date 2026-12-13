#include <stdio.h>

int f(int x);

int main(void)
{
    if (f(1) != 2)
        return 1;
    printf("OK\n");
    return 0;
}

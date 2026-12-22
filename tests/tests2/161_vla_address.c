#include <assert.h>

static void set_first(int n, unsigned char (*row)[n])
{
    (*row)[0] = 42;
}

static void test(int n)
{
    unsigned char row[n];

    row[0] = 0;
    set_first(n, &row);
    assert(row[0] == 42);
}

int main(void)
{
    test(7);
    return 0;
}

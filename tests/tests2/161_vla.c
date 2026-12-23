#include <stddef.h>
#include <stdio.h>

static void set_first(int n, unsigned char (*row)[n])
{
    (*row)[0] = 42;
}

static void test_address(int n)
{
    unsigned char row[n];

    row[0] = 0;
    set_first(n, &row);
    printf("row[0] = %d\n", row[0]);
}

static size_t row_size(int n, int (*row)[n])
{
    return sizeof *row;
}

static size_t indirect_row_size(int n, int (**row)[n])
{
    return sizeof **row;
}

static size_t plane_size(int n, int m, int (*plane)[n][m])
{
    return sizeof *plane;
}

static void test_parameter_sizes(void)
{
    int row[7];
    int (*p)[7] = &row;
    int plane[3][5];

    printf("row_size(7, &row) == sizeof row: %d\n",
           row_size(7, &row) == sizeof row);
    printf("indirect_row_size(7, &p) == sizeof row: %d\n",
           indirect_row_size(7, &p) == sizeof row);
    printf("plane_size(3, 5, &plane) == sizeof plane: %d\n",
           plane_size(3, 5, &plane) == sizeof plane);
}

int main(void)
{
    test_address(7);
    test_parameter_sizes();
    return 0;
}

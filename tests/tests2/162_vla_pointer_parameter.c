#include <assert.h>
#include <stddef.h>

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

int main(void)
{
    int row[7];
    int (*p)[7] = &row;
    int plane[3][5];

    assert(row_size(7, &row) == sizeof row);
    assert(indirect_row_size(7, &p) == sizeof row);
    assert(plane_size(3, 5, &plane) == sizeof plane);
    return 0;
}

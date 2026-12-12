int f(int x) { return x + 1; }
int g(int x) { return x * 2; }

int main(void)
{
    return f(1) == 2 && g(2) == 4 ? 0 : 1;
}

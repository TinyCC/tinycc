extern int printf(const char*, ...);

struct Entry {
    const int key;
    int val;
};

struct Stuff {
    int data;
    struct Entry ent;
};

void inc(struct Entry *entry) {
    entry->val++;    // was: warning: assignment of read-only location
}

void three(int *p) {
    *p = 3;
}

int main(void) {
    struct Stuff t = { .data = 0, .ent = { .key = 4, .val = 1 } };
    struct Entry *e = &t.ent;
    e->val ^= 5;     // was: warning: assignment of read-only location
    inc(e);
    three(&t.data);  // was: warning: assignment discards qualifiers from pointer target type
    printf("%d %d %d\n", t.data, e->key, e->val);
    return 0;
}

// https://lists.nongnu.org/archive/html/tinycc-devel/2026-12/msg00059.html

typedef struct test_t {
  const int n;
} test;

extern test a;
extern test b;

test a = { .n = 0 };
struct test_t b = { .n = 1  }; // was: error: incompatible types for redefinition of 'b'

/* an array initialized by a single expression that is not a brace-enclosed list */
typedef int tri[3];

int fromptr(int *p) {
    tri t = p;
    return t[0];
}

int fromint(int v) {
    int t[3] = v;
    return t[0];
}

int fromarray(void) {
    int u[3] = { 1, 2, 3 };
    int t[3] = u;
    return t[0];
}

int unsized(int v) {
    int t[] = v;
    return t[0];
}

/* these are fine */
struct S { int a[3]; int n; };

int fine(int v) {
    int t[3] = { v };
    char s[] = "abc";
    struct S x = { 0 };
    struct S y = { { 1, 2, 3 }, 4 };
    return t[0] + s[0] + x.n + y.a[2] + y.n;
}

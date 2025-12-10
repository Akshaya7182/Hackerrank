
double area(triangle t) {
    double p = (t.a + t.b + t.c) / 2.0;
    return sqrt(p * (p - t.a) * (p - t.b) * (p - t.c));
}

int cmp(const void *x, const void *y) {
    triangle *t1 = (triangle*)x;
    triangle *t2 = (triangle*)y;
    double a1 = area(*t1);
    double a2 = area(*t2);
    if (a1 < a2) return -1;
    return 1;
}

void sort_by_area(triangle* tr, int n) {
    qsort(tr, n, sizeof(triangle), cmp);
}




int  sum (int count,...) {
    va_list ap;
    va_start(ap, count);
    int s = 0;
    for (int i = 0; i < count; i++) {
        s += va_arg(ap, int);
    }
    va_end(ap);
    return s;
}

int min(int count,...) {
    va_list ap;
    va_start(ap, count);
    int m = va_arg(ap, int);
    for (int i = 1; i < count; i++) {
        int val = va_arg(ap, int);
        if (val < m) m = val;
    }
    va_end(ap);
    return m;
}

int max(int count,...) {
    va_list ap;
    va_start(ap, count);
    int M = va_arg(ap, int);
    for (int i = 1; i < count; i++) {
        int val = va_arg(ap, int);
        if (val > M) M = val;
    }
    va_end(ap);
    return M;
}


